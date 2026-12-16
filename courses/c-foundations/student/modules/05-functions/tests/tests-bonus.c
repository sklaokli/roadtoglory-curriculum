#include "tests.h"

static const struct test_case output_cases[] = {
    {"workshop-packs", "two full packs and one left", "9 4\n", "PACK 1\nPACK 2\nPACKS 2\nLEFT 1\n"},
    {"workshop-packs", "exact packs", "10 5\n", "PACK 1\nPACK 2\nPACKS 2\nLEFT 0\n"},
    {"workshop-packs", "empty workshop", "0 4\n", "PACKS 0\nLEFT 0\n"},
    {"workshop-packs", "no full pack", "2 4\n", "PACKS 0\nLEFT 2\n"},
};

static struct project_score output_scores[] = {
    {.project = "workshop-packs", .points = 25},
};

const struct test_suite bonus_output = {
    .label = "Bonus 1 (from scratch)",
    .cases = output_cases,
    .case_count = sizeof output_cases / sizeof output_cases[0],
    .scores = output_scores,
    .score_count = sizeof output_scores / sizeof output_scores[0],
};

static const struct test_case protection_cases[] = {
    {"workshop-packs", "missing pack size", "9\n", ""},
    {"workshop-packs", "zero pack size", "9 0\n", ""},
    {"workshop-packs", "negative attendee count", "-1 4\n", ""},
    {"workshop-packs", "pack size above five", "9 6\n", ""},
};

static struct project_score protection_scores[] = {
    {.project = "workshop-packs", .points = 25},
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
