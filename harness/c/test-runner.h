#ifndef TEST_RUNNER_H
#define TEST_RUNNER_H

#include <stdbool.h>
#include <stddef.h>

struct test_case {
    const char *project;
    const char *name;
    const char *input;
    const char *expected;
};

struct project_score {
    const char *project;
    int points;
    bool ran;
    bool failed;
};

struct test_suite {
    const char *label;
    const char *standalone_project;
    int (*run_exercise)(const struct test_case *test);
    const struct test_case *cases;
    size_t case_count;
    struct project_score *scores;
    size_t score_count;
    int expected_status;
    bool output_failure;
    bool require_stderr;
};

int run_module_tests(const char *module, const char *stage, const struct test_suite *mandatory,
                     const struct test_suite *bonus_output, const struct test_suite *bonus_protection);

#endif
