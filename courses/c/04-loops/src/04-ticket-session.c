#include "ticket-session.h"

#include <stdio.h>

int main(void)
{
    int advance_count;
    if (scanf("%d", &advance_count) != 1) {
        fputs("Expected an advance ticket count.\n", stderr);
        return 1;
    }

    /* TODO: Read the sales and walk-ups using the exercise functions, then print the session. */
    return 0;
}

/*
Instructor solution: replace the TODO with this code.

    int advance_sales = add_sales(advance_count);
    if (advance_sales == -1) {
        fputs("Expected the advance ticket prices.\n", stderr);
        return 1;
    }

    int walkups = count_walkups();
    if (walkups == -1) {
        fputs("Expected a closing code of 0.\n", stderr);
        return 1;
    }

    print_ticket_numbers(advance_count + walkups);
    printf("ADVANCE SALES %d\n", advance_sales);
    printf("WALK-UPS %d\n", walkups);
*/
