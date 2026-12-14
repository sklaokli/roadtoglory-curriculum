#include "tests.h"

static const struct test_case output_cases[] = {
    {"bonus-game-result", "complete game result card", "",
     "Game Result\nPlayer: Ada\nGrade: B\nScore: 24\nAccuracy: 100%\nMatch ID: 2a\n"},
};

static struct project_score output_scores[] = {
    {.project = "bonus-game-result", .points = 25},
};

static const struct test_suite output = {
    .label = "Bonus 1 (from scratch)",
    .cases = output_cases,
    .case_count = sizeof output_cases / sizeof output_cases[0],
    .scores = output_scores,
    .score_count = sizeof output_scores / sizeof output_scores[0],
};

/* /dev/full simulates a write failure while printing the card. */
static const struct test_case protection_cases[] = {
    {"bonus-game-result", "stdout rejects the game result card", "", NULL},
};

static struct project_score protection_scores[] = {
    {.project = "bonus-game-result", .points = 25},
};

static const struct test_suite protection = {
    .label = "Bonus 2 (protection)",
    .cases = protection_cases,
    .case_count = sizeof protection_cases / sizeof protection_cases[0],
    .scores = protection_scores,
    .score_count = sizeof protection_scores / sizeof protection_scores[0],
    .output_failure = true,
};

int run_bonus(bool available)
{
    int points = 0;
    if (available) {
        points = run_tests(&output);
    } else {
        print_test_skip(output.label, "no bonus executable");
    }

    if (points == 25) {
        return points + run_tests(&protection);
    }
    print_test_skip(protection.label, "pass Bonus 1 first");
    return points;
}
