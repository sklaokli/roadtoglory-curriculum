#include "tests.h"

static const struct test_case output_cases[] = {
    {"library-visit", "junior pass", "17 10 2\n", "JUNIOR PASS\n"},
    {"library-visit", "adult pass at the boundary", "18 15 1\n", "ADULT PASS\n"},
    {"library-visit", "no seats", "18 10 0\n", "FULL\n"},
    {"library-visit", "closing takes priority", "18 16 0\n", "CLOSED\n"},
};

static struct project_score output_scores[] = {
    {.project = "library-visit", .points = 25},
};

const struct test_suite bonus_output = {
    .label = "Bonus 1 (from scratch)",
    .cases = output_cases,
    .case_count = sizeof output_cases / sizeof output_cases[0],
    .scores = output_scores,
    .score_count = sizeof output_scores / sizeof output_scores[0],
};

static const struct test_case protection_cases[] = {
    {"library-visit", "missing seat count", "18 10\n", ""},
    {"library-visit", "non-numeric hour", "18 morning 2\n", ""},
    {"library-visit", "hour outside the day", "18 24 2\n", ""},
    {"library-visit", "negative seat count", "18 10 -1\n", ""},
};

static struct project_score protection_scores[] = {
    {.project = "library-visit", .points = 25},
};

const struct test_suite bonus_protection = {
    .label = "Bonus 2 (protection)",
    .cases = protection_cases,
    .case_count = sizeof protection_cases / sizeof protection_cases[0],
    .scores = protection_scores,
    .score_count = sizeof protection_scores / sizeof protection_scores[0],
    .expected_status = 1,
    .require_stderr = true,
};
