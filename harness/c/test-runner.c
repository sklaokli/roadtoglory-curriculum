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

static void configure_color(void)
{
    const char *force = getenv("CLICOLOR_FORCE");
    const char *term = getenv("TERM");
    bool force_color = force != NULL && *force != '\0' && strcmp(force, "0") != 0;
    bool terminal_color = isatty(STDOUT_FILENO) && term != NULL && strcmp(term, "dumb") != 0;
    color_enabled = getenv("NO_COLOR") == NULL && (force_color || terminal_color);
}

static void print_test_skip(const char *stage, const char *reason)
{
    printf("  %s[SKIP]%s %s: 0/25 (%s)\n",
           style("\033[33m"), style("\033[0m"), stage, reason);
}

/* Run each case in its own process, whether it calls a function or an executable. */
static int run_case(const struct test_suite *suite, const struct test_case *test,
                    FILE *input, FILE *output, FILE *diagnostics)
{
    bool call_function = suite->run_exercise != NULL &&
        (suite->standalone_project == NULL || strcmp(test->project, suite->standalone_project) != 0);
    if (call_function && fflush(stdout) == EOF) {
        perror("Flush test output");
        return -1;
    }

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
        if (call_function) {
            int status = suite->run_exercise(test);
            _exit(fflush(stdout) == EOF ? 1 : status);
        }

        char path[256];
        int written = snprintf(path, sizeof path, "./bin/%s", test->project);
        if (written < 0 || (size_t)written >= sizeof path) {
            fputs("Executable path is too long.\n", stderr);
            _exit(126);
        }
        execl(path, path, (char *)NULL);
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

static void print_text(const char *value)
{
    putchar('"');
    for (const unsigned char *byte = (const unsigned char *)value; *byte != '\0'; byte++) {
        print_escaped_byte(*byte);
    }
    printf("\"\n");
}

static void print_actual_output(const char *label, FILE *stream)
{
    rewind(stream);
    printf("    %-16s ", label);
    int byte = fgetc(stream);
    if (byte == EOF) {
        puts("none");
        return;
    }

    putchar('"');
    size_t count = 0;
    while (byte != EOF && count < 200) {
        print_escaped_byte(byte);
        count++;
        byte = fgetc(stream);
    }
    printf("\"%s\n", byte == EOF ? "" : " ...");
}

static void print_exit_status(int status, int expected_status)
{
    if (status != -1 && WIFSIGNALED(status)) {
        printf("    Program stopped with signal %d.\n", WTERMSIG(status));
    } else if (status != -1 && WIFEXITED(status) && WEXITSTATUS(status) != expected_status) {
        printf("    Exit status:     expected %d, got %d\n", expected_status, WEXITSTATUS(status));
    }
}

static bool check_case(const struct test_suite *suite, const struct test_case *test)
{
    FILE *input = tmpfile();
    FILE *output = suite->output_failure ? fopen("/dev/full", "w") : tmpfile();
    FILE *diagnostics = tmpfile();
    bool passed = false;

    if (input == NULL || output == NULL || diagnostics == NULL ||
        fputs(test->input, input) == EOF || fseek(input, 0, SEEK_SET) != 0) {
        perror("Prepare test files");
    } else {
        int status = run_case(suite, test, input, output, diagnostics);
        if (!suite->output_failure && fseek(output, 0, SEEK_SET) != 0) {
            perror("Read captured output");
        } else {
            bool stdout_ok = suite->output_failure || matches_output(output, test->expected);
            bool has_stderr = fseek(diagnostics, 0, SEEK_SET) == 0 && fgetc(diagnostics) != EOF;
            bool stderr_ok = !suite->require_stderr || has_stderr;
            bool status_ok = status != -1 && WIFEXITED(status) && WEXITSTATUS(status) == suite->expected_status;
            passed = stdout_ok && stderr_ok && status_ok;
            printf("  %s[%s]%s %s / %s\n", style(passed ? "\033[32m" : "\033[31m"),
                   passed ? "PASS" : "FAIL", style("\033[0m"), test->project, test->name);
            if (!passed) {
                printf("    Input:           ");
                print_text(test->input);
                if (!stdout_ok) {
                    printf("    Expected stdout: ");
                    if (*test->expected == '\0') {
                        puts("none");
                    } else {
                        print_text(test->expected);
                    }
                    print_actual_output("Actual stdout:", output);
                }
                if (!stderr_ok || (!suite->require_stderr && has_stderr)) {
                    printf("    Expected stderr: %s\n",
                           suite->require_stderr ? "an error message" : "any");
                    print_actual_output("Actual stderr:", diagnostics);
                }
                print_exit_status(status, suite->expected_status);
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
        printf("  Points by assignment\n");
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

static int run_tests(const struct test_suite *suite)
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

static int run_bonus(bool available, const struct test_suite *output, const struct test_suite *protection)
{
    int points = 0;
    if (available) {
        points = run_tests(output);
    } else {
        print_test_skip(output->label, "no bonus executable");
    }

    if (points == 25) {
        return points + run_tests(protection);
    }
    print_test_skip(protection->label, "pass Bonus 1 first");
    return points;
}

int run_module_tests(const char *module, const char *stage, const struct test_suite *mandatory,
                     const struct test_suite *bonus_output, const struct test_suite *bonus_protection)
{
    configure_color();
    if (stage != NULL) {
        bool strict = strcmp(stage, "--bonus-strict") == 0;
        bool available = strict || strcmp(stage, "--bonus") == 0;
        if (!available && strcmp(stage, "--no-bonus") != 0) {
            fputs("Unknown test stage.\n", stderr);
            return 2;
        }
        int bonus = run_bonus(available, bonus_output, bonus_protection);
        printf("\n  Bonus score: %d/50 (optional)\n", bonus);
        return strict && bonus < 50 ? 1 : 0;
    }

    printf("\n%s== %s ==%s\n", style("\033[1;36m"), module, style("\033[0m"));
    int required = run_tests(mandatory);
    if (required == 100) {
        printf("  %sModule complete. Bonuses are optional.%s\n",
               style("\033[1;32m"), style("\033[0m"));
        return 0;
    }

    printf("  Bonus checks run after the required checks pass.\n");
    return 1;
}
