#include "ticket-session.h"
#include "tests.h"

#include <stdio.h>
#include <string.h>

static const struct test_case cases[] = {
    {"number-the-tickets", "no tickets", "0\n", ""},
    {"number-the-tickets", "one ticket", "1\n", "TICKET 1\n"},
    {"number-the-tickets", "three tickets", "3\n", "TICKET 1\nTICKET 2\nTICKET 3\n"},
    {"add-sales", "no advance sales", "0\n", "0\n"},
    {"add-sales", "three prices", "3 15 0 40\n", "55\n"},
    {"add-sales", "stop after the announced count", "2 15 20 40\n", "35\n"},
    {"add-sales", "missing second price", "2 15\n", "-1\n"},
    {"stop-at-closing", "close immediately", "0\n", "0\n"},
    {"stop-at-closing", "two admissions", "11 12 0\n", "2\n"},
    {"stop-at-closing", "stop at the first zero", "11 0 12\n", "1\n"},
    {"stop-at-closing", "missing closing code", "11 12\n", "-1\n"},
    {"ticket-session", "advance and walk-up tickets", "2 20 40 71 0\n", "TICKET 1\nTICKET 2\nTICKET 3\nADVANCE SALES 60\nWALK-UPS 1\n"},
    {"ticket-session", "no tickets", "0 0\n", "ADVANCE SALES 0\nWALK-UPS 0\n"},
    {"ticket-session", "walk-ups only", "0 51 52 0\n", "TICKET 1\nTICKET 2\nADVANCE SALES 0\nWALK-UPS 2\n"},
};

static struct project_score scores[] = {
    {.project = "number-the-tickets", .points = 15},
    {.project = "add-sales", .points = 15},
    {.project = "stop-at-closing", .points = 20},
    {.project = "ticket-session", .points = 50},
};

static int run_exercise(const struct test_case *test)
{
    if (strcmp(test->project, "stop-at-closing") == 0) {
        printf("%d\n", count_walkups());
        return 0;
    }

    int count;
    if (scanf("%d", &count) != 1) {
        return 1;
    }
    if (strcmp(test->project, "number-the-tickets") == 0) {
        print_ticket_numbers(count);
    } else {
        printf("%d\n", add_sales(count));
    }
    return 0;
}

static const struct test_suite mandatory = {
    .label = "Required",
    .standalone_project = "ticket-session",
    .run_exercise = run_exercise,
    .cases = cases,
    .case_count = sizeof cases / sizeof cases[0],
    .scores = scores,
    .score_count = sizeof scores / sizeof scores[0],
};

int main(int argc, char **argv)
{
    return run_module_tests("Module 4 | Loops", argc > 1 ? argv[1] : NULL,
                         &mandatory, &bonus_output, &bonus_protection);
}
