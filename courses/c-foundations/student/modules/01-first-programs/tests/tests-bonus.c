#include "tests.h"

static const struct test_case output_cases[] = {
    {"game-result", "complete game result card", "",
     "Game Result\nPlayer: Ada\nGrade: B\nScore: 24\nAccuracy: 100%\nMatch ID: 2a\n"},
};

static struct project_score output_scores[] = {
    {.project = "game-result", .points = 25},
};

const struct test_suite bonus_output = {
    .label = "Bonus 1 (from scratch)",
    .cases = output_cases,
    .case_count = sizeof output_cases / sizeof output_cases[0],
    .scores = output_scores,
    .score_count = sizeof output_scores / sizeof output_scores[0],
};

/* /dev/full simulates a write failure while printing the card. */
static const struct test_case protection_cases[] = {
    {"game-result", "stdout rejects the game result card", "", NULL},
};

static struct project_score protection_scores[] = {
    {.project = "game-result", .points = 25},
};

const struct test_suite bonus_protection = {
    .label = "Bonus 2 (protection)",
    .cases = protection_cases,
    .case_count = sizeof protection_cases / sizeof protection_cases[0],
    .scores = protection_scores,
    .score_count = sizeof protection_scores / sizeof protection_scores[0],
    .expected_status = 1,
    .output_failure = true,
    .require_stderr = true,
};
