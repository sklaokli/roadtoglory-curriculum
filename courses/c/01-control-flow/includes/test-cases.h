#ifndef TEST_CASES_H
#define TEST_CASES_H

#include <stddef.h>

struct test_case {
    const char *project;
    const char *name;
    const char *input;
    const char *expected;
};

extern const struct test_case test_cases[];
extern const size_t test_case_count;

#endif
