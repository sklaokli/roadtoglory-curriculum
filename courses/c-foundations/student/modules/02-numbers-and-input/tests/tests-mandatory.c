#include "club-check-in.h"
#include "tests.h"

#include <stdio.h>
#include <string.h>

static const struct test_case cases[] = {
    {"head-count", "seven students", "7\n", "STUDENTS 7\n"},
    {"head-count", "empty room", "0\n", "STUDENTS 0\n"},
    {"head-count", "full room", "50\n", "STUDENTS 50\n"},
    {"activity-total", "two sessions", "5 6\n", "11\n"},
    {"activity-total", "two full sessions", "25 25\n", "50\n"},
    {"team-size", "two teams and one remaining", "9\n", "TEAMS 2\nLEFT 1\n"},
    {"team-size", "exact teams", "8\n", "TEAMS 2\nLEFT 0\n"},
    {"team-size", "fewer than four students", "3\n", "TEAMS 0\nLEFT 3\n"},
    {"club-check-in", "two sessions", "5 6\n", "STUDENTS 11\nTEAMS 2\nLEFT 3\n"},
    {"club-check-in", "empty sessions", "0 0\n", "STUDENTS 0\nTEAMS 0\nLEFT 0\n"},
    {"club-check-in", "two full sessions", "25 25\n", "STUDENTS 50\nTEAMS 12\nLEFT 2\n"},
};

static struct project_score scores[] = {
    {.project = "head-count", .points = 15},
    {.project = "activity-total", .points = 15},
    {.project = "team-size", .points = 20},
    {.project = "club-check-in", .points = 50},
};

static int run_exercise(const struct test_case *test)
{
    int first;
    int second;
    if (strcmp(test->project, "activity-total") == 0) {
        if (sscanf(test->input, "%d %d", &first, &second) != 2) {
            return 1;
        }
        printf("%d\n", activity_total(first, second));
        return 0;
    }

    if (sscanf(test->input, "%d", &first) != 1) {
        return 1;
    }
    if (strcmp(test->project, "head-count") == 0) {
        print_head_count(first);
    } else if (strcmp(test->project, "team-size") == 0) {
        print_team_size(first);
    } else {
        return 1;
    }
    return 0;
}

static const struct test_suite mandatory = {
    .label = "Required",
    .standalone_project = "club-check-in",
    .run_exercise = run_exercise,
    .cases = cases,
    .case_count = sizeof cases / sizeof cases[0],
    .scores = scores,
    .score_count = sizeof scores / sizeof scores[0],
};

int main(int argc, char **argv)
{
    return run_module_tests("Module 2 | Numbers and Input", argc > 1 ? argv[1] : NULL,
                         &mandatory, &bonus_output, &bonus_protection);
}
