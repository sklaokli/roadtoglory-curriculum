#include "tests.h"

/* Each row gives the program, case name, input, and expected output. */
static const struct test_case cases[] = {
    {"club-title", "title without a trailing newline", "", "Code Club"},
    {"room-sign", "room letter and time on separate lines", "", "Room A\nTime: 10:00\n"},
    {"seat-count", "decimal count and literal percent sign", "", "Seats: 24\nFull: 100%\n"},
    {"club-poster", "complete poster in order", "",
     "Code Club\nRoom A\nTime: 10:00\nSeats: 24\nFull: 100%\nRoom code: 26\n"},
};

static struct project_score scores[] = {
    {.project = "club-title", .points = 15},
    {.project = "room-sign", .points = 15},
    {.project = "seat-count", .points = 20},
    {.project = "club-poster", .points = 50},
};

static const struct test_suite mandatory = {
    .label = "Required",
    .cases = cases,
    .case_count = sizeof cases / sizeof cases[0],
    .scores = scores,
    .score_count = sizeof scores / sizeof scores[0],
};

int main(int argc, char **argv)
{
    return run_module_tests("Module 1 | First Programs", argc > 1 ? argv[1] : NULL,
                         &mandatory, &bonus_output, &bonus_protection);
}
