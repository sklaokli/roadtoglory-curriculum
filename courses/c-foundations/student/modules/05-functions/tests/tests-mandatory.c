#include "ticket-booth.h"
#include "tests.h"

#include <stdio.h>
#include <string.h>

static const struct test_case cases[] = {
    {"fare-function", "student type", "1\n", "20\n"},
    {"fare-function", "adult type", "2\n", "40\n"},
    {"ticket-printer", "first student ticket", "1 20\n", "TICKET 1: 20\n"},
    {"ticket-printer", "third adult ticket", "3 40\n", "TICKET 3: 40\n"},
    {"receipt-function", "two student tickets", "2 20\n", "COUNT 2\nTOTAL 40\n"},
    {"receipt-function", "no tickets", "0 40\n", "COUNT 0\nTOTAL 0\n"},
    {"receipt-function", "maximum adult order", "10 40\n", "COUNT 10\nTOTAL 400\n"},
    {"ticket-booth", "two student tickets", "1 2\n", "TICKET 1: 20\nTICKET 2: 20\nCOUNT 2\nTOTAL 40\n"},
    {"ticket-booth", "one adult ticket", "2 1\n", "TICKET 1: 40\nCOUNT 1\nTOTAL 40\n"},
    {"ticket-booth", "zero tickets", "2 0\n", "COUNT 0\nTOTAL 0\n"},
};

static struct project_score scores[] = {
    {.project = "fare-function", .points = 15},
    {.project = "ticket-printer", .points = 15},
    {.project = "receipt-function", .points = 20},
    {.project = "ticket-booth", .points = 50},
};

static int run_exercise(const struct test_case *test)
{
    int first;
    int second;
    if (strcmp(test->project, "fare-function") == 0) {
        if (sscanf(test->input, "%d", &first) != 1) {
            return 1;
        }
        printf("%d\n", fare_for_type(first));
        return 0;
    }

    if (sscanf(test->input, "%d %d", &first, &second) != 2) {
        return 1;
    }
    if (strcmp(test->project, "ticket-printer") == 0) {
        print_ticket(first, second);
    } else {
        print_receipt(first, second);
    }
    return 0;
}

static const struct test_suite mandatory = {
    .label = "Required",
    .standalone_project = "ticket-booth",
    .run_exercise = run_exercise,
    .cases = cases,
    .case_count = sizeof cases / sizeof cases[0],
    .scores = scores,
    .score_count = sizeof scores / sizeof scores[0],
};

int main(int argc, char **argv)
{
    return run_module_tests("Module 5 | Designing Functions", argc > 1 ? argv[1] : NULL,
                         &mandatory, &bonus_output, &bonus_protection);
}
