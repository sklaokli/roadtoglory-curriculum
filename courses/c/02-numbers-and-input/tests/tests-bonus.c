#include "tests.h"

static const struct test_case output_cases[] = {
    {"bonus-study-clock", "95 minutes", "45 50\n", "TOTAL 95\nHOURS 1\nMINUTES 35\n"},
    {"bonus-study-clock", "exact hour", "25 35\n", "TOTAL 60\nHOURS 1\nMINUTES 0\n"},
    {"bonus-study-clock", "no study time", "0 0\n", "TOTAL 0\nHOURS 0\nMINUTES 0\n"},
    {"bonus-study-clock", "maximum study time", "120 120\n", "TOTAL 240\nHOURS 4\nMINUTES 0\n"},
};

static struct project_score output_scores[] = {
    {.project = "bonus-study-clock", .points = 25},
};

const struct test_suite bonus_output = {
    .label = "Bonus 1 (from scratch)",
    .cases = output_cases,
    .case_count = sizeof output_cases / sizeof output_cases[0],
    .scores = output_scores,
    .score_count = sizeof output_scores / sizeof output_scores[0],
};

static const struct test_case protection_cases[] = {
    {"bonus-study-clock", "missing second time", "45\n", ""},
    {"bonus-study-clock", "non-numeric time", "45 morning\n", ""},
    {"bonus-study-clock", "negative time", "-1 50\n", ""},
    {"bonus-study-clock", "time above 120", "45 121\n", ""},
    {"bonus-study-clock", "third value", "45 50 60\n", ""},
    {"bonus-study-clock", "number too large to store", "999999999999999999999999999 50\n", ""},
};

static struct project_score protection_scores[] = {
    {.project = "bonus-study-clock", .points = 25},
};

const struct test_suite bonus_protection = {
    .label = "Bonus 2 (protection)",
    .cases = protection_cases,
    .case_count = sizeof protection_cases / sizeof protection_cases[0],
    .scores = protection_scores,
    .score_count = sizeof protection_scores / sizeof protection_scores[0],
    .expected_status = 1,
};
