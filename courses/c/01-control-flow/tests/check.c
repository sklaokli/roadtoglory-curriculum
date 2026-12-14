#define _POSIX_C_SOURCE 200809L

#include "test-cases.h"

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

/* The test cases live in cases.c. This file runs the real executables. */
static int run_program(const char *path, FILE *input, FILE *output)
{
    pid_t child = fork();
    if (child == -1) {
        perror("fork");
        return -1;
    }

    if (child == 0) {
        if (dup2(fileno(input), STDIN_FILENO) == -1 ||
            dup2(fileno(output), STDOUT_FILENO) == -1) {
            perror("dup2");
            _exit(125);
        }
        alarm(5);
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

static void print_actual(FILE *output)
{
    fprintf(stderr, "  Actual stdout: ");
    for (size_t index = 0; index < 200; index++) {
        int byte = fgetc(output);
        switch (byte) {
        case EOF:
            fputc('\n', stderr);
            return;
        case '\n':
            fputs("\\n", stderr);
            break;
        case '\t':
            fputs("\\t", stderr);
            break;
        default:
            fputc(byte, stderr);
        }
    }
    fputs("...\n", stderr);
}

static bool check_case(const struct test_case *test)
{
    FILE *input = tmpfile();
    FILE *output = tmpfile();
    bool passed = false;
    char path[64];

    if (input == NULL || output == NULL ||
        fputs(test->input, input) == EOF || fseek(input, 0, SEEK_SET) != 0) {
        perror("Prepare test files");
    } else {
        snprintf(path, sizeof path, "./bin/%s", test->project);
        int status = run_program(path, input, output);
        if (fseek(output, 0, SEEK_SET) != 0) {
            perror("Read captured output");
        } else {
            passed = status == 0 && matches_output(output, test->expected);
            if (passed) {
                printf("PASS: %s / %s\n", test->project, test->name);
            } else {
                fprintf(stderr, "FAIL: %s / %s\n", test->project, test->name);
                if (status != -1 && WIFSIGNALED(status)) {
                    fprintf(stderr, "  Program stopped with signal %d.\n", WTERMSIG(status));
                } else if (status != -1 && WIFEXITED(status) && WEXITSTATUS(status) != 0) {
                    fprintf(stderr, "  Expected exit status 0; got %d.\n", WEXITSTATUS(status));
                }
                fprintf(stderr, "  Expected stdout:\n%s", test->expected);
                rewind(output);
                print_actual(output);
            }
        }
    }

    if (input != NULL) {
        fclose(input);
    }
    if (output != NULL) {
        fclose(output);
    }
    return passed;
}

int main(int argc, char **argv)
{
    size_t passed = 0;
    size_t failed = 0;

    if (argc > 2) {
        fprintf(stderr, "Usage: %s [project]\n", argv[0]);
        return 2;
    }

    for (size_t index = 0; index < test_case_count; index++) {
        const struct test_case *test = &test_cases[index];
        if (argc == 2 && strcmp(argv[1], test->project) != 0) {
            continue;
        }
        if (check_case(test)) {
            passed++;
        } else {
            failed++;
        }
    }

    if (passed + failed == 0) {
        fprintf(stderr, "Unknown project: %s\n", argv[1]);
        return 2;
    }
    printf("%zu passed, %zu failed.\n", passed, failed);
    return failed != 0;
}
