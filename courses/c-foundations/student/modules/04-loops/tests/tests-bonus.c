#include "tests.h"

static const struct test_case output_cases[] = {
    {"practice-tracker", "two sessions", "15 25 0\n", "SESSIONS 2\nMINUTES 40\n"},
    {"practice-tracker", "stop immediately", "0\n", "SESSIONS 0\nMINUTES 0\n"},
    {"practice-tracker", "one full session", "120 0\n", "SESSIONS 1\nMINUTES 120\n"},
    {"practice-tracker", "stop at the first zero", "15 0 25\n", "SESSIONS 1\nMINUTES 15\n"},
};

static struct project_score output_scores[] = {
    {.project = "practice-tracker", .points = 25},
};

const struct test_suite bonus_output = {
    .label = "Bonus 1 (from scratch)",
    .cases = output_cases,
    .case_count = sizeof output_cases / sizeof output_cases[0],
    .scores = output_scores,
    .score_count = sizeof output_scores / sizeof output_scores[0],
};

static const struct test_case protection_cases[] = {
    {"practice-tracker", "missing stop value", "15 25\n", ""},
    {"practice-tracker", "non-numeric time", "15 word 0\n", ""},
    {"practice-tracker", "time above 120", "121 0\n", ""},
    {"practice-tracker", "more than ten sessions", "1 1 1 1 1 1 1 1 1 1 1 0\n", ""},
};

static struct project_score protection_scores[] = {
    {.project = "practice-tracker", .points = 25},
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
