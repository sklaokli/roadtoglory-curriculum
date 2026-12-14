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
    const char *program;
    const struct test_case *cases;
    size_t case_count;
    struct project_score *scores;
    size_t score_count;
    bool output_failure;
};

void print_test_header(const char *arc);
void print_test_skip(const char *stage, const char *reason);
void print_test_total(int points, int available);
int run_tests(const struct test_suite *suite);

#endif
