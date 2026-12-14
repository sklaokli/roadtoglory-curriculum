#include "test-cases.h"

/* Each row gives the program, case name, input, and expected output. */
const struct test_case test_cases[] = {
    {"ticket-fare", "youngest age", "0\n", "0\n"},
    {"ticket-fare", "last free age", "5\n", "0\n"},
    {"ticket-fare", "first child age", "6\n", "20\n"},
    {"ticket-fare", "last child age", "12\n", "20\n"},
    {"ticket-fare", "first adult age", "13\n", "40\n"},
    {"ticket-fare", "last adult age", "59\n", "40\n"},
    {"ticket-fare", "first senior age", "60\n", "20\n"},
    {"ticket-fare", "oldest age", "120\n", "20\n"},

    {"number-tickets", "no tickets", "0\n", ""},
    {"number-tickets", "one ticket", "1\n", "TICKET 1\n"},
    {"number-tickets", "three tickets", "3\n", "TICKET 1\nTICKET 2\nTICKET 3\n"},
    {"number-tickets", "maximum quantity", "10\n",
     "TICKET 1\nTICKET 2\nTICKET 3\nTICKET 4\nTICKET 5\n"
     "TICKET 6\nTICKET 7\nTICKET 8\nTICKET 9\nTICKET 10\n"},

    {"receipt", "three paid tickets", "20 3\n", "TICKETS 3\nTOTAL 60\n"},
    {"receipt", "zero quantity", "40 0\n", "TICKETS 0\nTOTAL 0\n"},
    {"receipt", "free tickets", "0 2\n", "TICKETS 2\nTOTAL 0\n"},
    {"receipt", "maximum total", "40 10\n", "TICKETS 10\nTOTAL 400\n"},

    {"group-booking", "three child tickets", "12 3\n",
     "TICKET 1\nTICKET 2\nTICKET 3\nTICKETS 3\nTOTAL 60\n"},
    {"group-booking", "adult fare boundary", "13 1\n",
     "TICKET 1\nTICKETS 1\nTOTAL 40\n"},
    {"group-booking", "senior fare", "60 1\n",
     "TICKET 1\nTICKETS 1\nTOTAL 20\n"},
    {"group-booking", "free tickets", "5 2\n",
     "TICKET 1\nTICKET 2\nTICKETS 2\nTOTAL 0\n"},
    {"group-booking", "zero quantity", "42 0\n", "TICKETS 0\nTOTAL 0\n"},
};

const size_t test_case_count = sizeof test_cases / sizeof test_cases[0];
