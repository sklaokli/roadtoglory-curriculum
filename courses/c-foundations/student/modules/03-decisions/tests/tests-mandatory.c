#include "booking-decision.h"
#include "tests.h"

#include <stdio.h>
#include <string.h>

static const struct test_case cases[] = {
    {"fare-band", "last free age", "5\n", "0\n"},
    {"fare-band", "first child fare", "6\n", "20\n"},
    {"fare-band", "first adult fare", "13\n", "40\n"},
    {"fare-band", "first senior fare", "60\n", "20\n"},
    {"seat-check", "request fits exactly", "3 3\n", "1\n"},
    {"seat-check", "one seat short", "3 2\n", "0\n"},
    {"opening-hours", "before opening", "8\n", "0\n"},
    {"opening-hours", "at opening", "9\n", "1\n"},
    {"opening-hours", "last open hour", "16\n", "1\n"},
    {"opening-hours", "at closing", "17\n", "0\n"},
    {"booking-decision", "open with seats", "12 2 3 10\n", "FARE 20\n"},
    {"booking-decision", "closed takes priority", "25 2 0 17\n", "CLOSED\n"},
    {"booking-decision", "open but sold out", "25 2 1 10\n", "SOLD OUT\n"},
    {"booking-decision", "free fare and exact capacity", "5 2 2 9\n", "FARE 0\n"},
};

static struct project_score scores[] = {
    {.project = "fare-band", .points = 15},
    {.project = "seat-check", .points = 15},
    {.project = "opening-hours", .points = 20},
    {.project = "booking-decision", .points = 50},
};

static int run_exercise(const struct test_case *test)
{
    int first;
    int second;

    if (strcmp(test->project, "seat-check") == 0) {
        if (sscanf(test->input, "%d %d", &first, &second) != 2) {
            return 1;
        }
        printf("%d\n", seats_available(first, second));
        return 0;
    }

    if (sscanf(test->input, "%d", &first) != 1) {
        return 1;
    }
    if (strcmp(test->project, "fare-band") == 0) {
        printf("%d\n", fare_for_age(first));
    } else {
        printf("%d\n", is_open(first));
    }
    return 0;
}

static const struct test_suite mandatory = {
    .label = "Required",
    .standalone_project = "booking-decision",
    .run_exercise = run_exercise,
    .cases = cases,
    .case_count = sizeof cases / sizeof cases[0],
    .scores = scores,
    .score_count = sizeof scores / sizeof scores[0],
};

int main(int argc, char **argv)
{
    return run_module_tests("Module 3 | Decisions", argc > 1 ? argv[1] : NULL,
                         &mandatory, &bonus_output, &bonus_protection);
}
