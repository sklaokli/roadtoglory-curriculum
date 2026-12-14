#define _POSIX_C_SOURCE 200809L

#include "test-runner.h"

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static bool color_enabled;

static const char *style(const char *sequence)
{
    return color_enabled ? sequence : "";
}

void print_test_header(const char *arc)
{
    const char *force = getenv("CLICOLOR_FORCE");
    const char *term = getenv("TERM");
    bool force_color = force != NULL && *force != '\0' && strcmp(force, "0") != 0;
    bool terminal_color = isatty(STDOUT_FILENO) && term != NULL && strcmp(term, "dumb") != 0;
    color_enabled = getenv("NO_COLOR") == NULL && (force_color || terminal_color);
    printf("\n%s== %s ==%s\n", style("\033[1;36m"), arc, style("\033[0m"));
}

void print_test_skip(const char *stage, const char *reason)
{
    printf("  %s[SKIP]%s %s: 0/25 (%s)\n",
           style("\033[33m"), style("\033[0m"), stage, reason);
}

void print_test_total(int points, int available)
{
    printf("\n  %sArc total: %d/%d%s\n", style("\033[1;36m"), points, available, style("\033[0m"));
}

/* The arc's tests define the cases. This file runs the real executables. */
static int run_program(const char *path, const char *argument, FILE *input, FILE *output, FILE *diagnostics)
{
    pid_t child = fork();
    if (child == -1) {
        perror("fork");
        return -1;
    }

    if (child == 0) {
        if (dup2(fileno(input), STDIN_FILENO) == -1 ||
            dup2(fileno(output), STDOUT_FILENO) == -1 ||
            dup2(fileno(diagnostics), STDERR_FILENO) == -1) {
            perror("dup2");
            _exit(125);
        }
        alarm(5);
        execl(path, path, argument, (char *)NULL);
        perror(path);
        _exit(127);
    }

    int status;
    while (waitpid(child, &status, 0) == -1) {
        if (errno != EINTR) {
            perror("waitpid");
            return -1;
        }
    }
    return status;
}

static bool matches_output(FILE *output, const char *expected)
{
    /* Compare bytes directly, including spaces and the final newline. */
    for (; *expected != '\0'; expected++) {
        if (fgetc(output) != (unsigned char)*expected) {
            return false;
        }
    }
    return fgetc(output) == EOF && !ferror(output);
}

static void print_escaped_byte(int byte)
{
    if (byte == '\n') {
        printf("\\n");
    } else if (byte == '\t') {
        printf("\\t");
    } else if (byte == '\\' || byte == '"') {
        printf("\\%c", byte);
    } else if (byte >= 32 && byte <= 126) {
        printf("%c", byte);
    } else {
        printf("\\x%02x", (unsigned int)byte);
    }
}

static void print_capture(const char *label, FILE *stream)
{
    rewind(stream);
    printf("         %s: \"", label);
    int byte;
    size_t count = 0;
    while ((byte = fgetc(stream)) != EOF && count < 200) {
        print_escaped_byte(byte);
        count++;
    }
    printf("\"%s\n", byte == EOF ? "" : " ...");
}

static void print_failure(int status, int expected_status, const char *expected,
                          FILE *output, FILE *diagnostics)
{
    if (status != -1 && WIFSIGNALED(status)) {
        printf("         Program stopped with signal %d.\n", WTERMSIG(status));
    } else if (status != -1 && WIFEXITED(status) && WEXITSTATUS(status) != expected_status) {
        printf("         Expected exit status %d; got %d.\n", expected_status, WEXITSTATUS(status));
    }
    if (expected != NULL) {
        printf("         Expected stdout: \"");
        for (const unsigned char *byte = (const unsigned char *)expected; *byte != '\0'; byte++) {
            print_escaped_byte(*byte);
        }
        printf("\"\n");
        print_capture("Actual stdout", output);
    }
    rewind(diagnostics);
    if (fgetc(diagnostics) != EOF) {
        print_capture("Program stderr", diagnostics);
    }
}

static bool check_case(const struct test_suite *suite, const struct test_case *test)
{
    FILE *input = tmpfile();
    FILE *output = suite->output_failure ? fopen("/dev/full", "w") : tmpfile();
    FILE *diagnostics = tmpfile();
    bool passed = false;
    char path[64];

    if (input == NULL || output == NULL || diagnostics == NULL ||
        fputs(test->input, input) == EOF || fseek(input, 0, SEEK_SET) != 0) {
        perror("Prepare test files");
    } else {
        const char *program = suite->program == NULL ? test->project : suite->program;
        const char *argument = suite->program == NULL ? NULL : test->project;
        snprintf(path, sizeof path, "./bin/%s", program);
        int status = run_program(path, argument, input, output, diagnostics);
        if (!suite->output_failure && fseek(output, 0, SEEK_SET) != 0) {
            perror("Read captured output");
        } else {
            int expected_status = suite->output_failure ? 1 : 0;
            passed = status != -1 && WIFEXITED(status) && WEXITSTATUS(status) == expected_status;
            passed = passed && (suite->output_failure || matches_output(output, test->expected));
            printf("  %s[%s]%s %s / %s\n", style(passed ? "\033[32m" : "\033[31m"),
                   passed ? "PASS" : "FAIL", style("\033[0m"), test->project, test->name);
            if (!passed) {
                print_failure(status, expected_status, test->expected, output, diagnostics);
            }
        }
    }

    if (input != NULL) {
        fclose(input);
    }
    if (output != NULL) {
        fclose(output);
    }
    if (diagnostics != NULL) {
        fclose(diagnostics);
    }
    return passed;
}

static void record_score(const struct test_suite *suite, const char *project, bool passed)
{
    for (size_t index = 0; index < suite->score_count; index++) {
        struct project_score *score = &suite->scores[index];
        if (strcmp(project, score->project) == 0) {
            score->ran = true;
            score->failed = score->failed || !passed;
            return;
        }
    }
}

static int print_scores(const struct test_suite *suite)
{
    int earned = 0;
    int available = 0;

    if (suite->score_count > 1) {
        printf("  Points by exercise\n");
    }
    for (size_t index = 0; index < suite->score_count; index++) {
        const struct project_score *score = &suite->scores[index];
        if (!score->ran) {
            continue;
        }
        int points = score->failed ? 0 : score->points;
        if (suite->score_count > 1) {
            printf("    %-18s %2d/%d\n", score->project, points, score->points);
        }
        earned += points;
        available += score->points;
    }

    printf("  %s%s score: %d/%d%s\n", style(earned == available ? "\033[1;32m" : "\033[1;33m"),
           suite->label, earned, available, style("\033[0m"));
    return earned;
}

int run_tests(const struct test_suite *suite)
{
    size_t passed = 0;
    size_t failed = 0;

    printf("\n%s-- %s --%s\n", style("\033[1m"), suite->label, style("\033[0m"));
    for (size_t index = 0; index < suite->case_count; index++) {
        const struct test_case *test = &suite->cases[index];
        bool case_passed = check_case(suite, test);
        record_score(suite, test->project, case_passed);
        if (case_passed) {
            passed++;
        } else {
            failed++;
        }
    }

    printf("  Cases: %zu passed, %zu failed\n", passed, failed);
    return print_scores(suite);
}
