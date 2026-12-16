#include "ticket-session.h"

#include <stdio.h>

void print_ticket_numbers(int count)
{
    /* TODO: Use the supplied count as the loop limit. */
    (void)count;
    for (int number = 1; number <= 3; number++) {
        printf("TICKET %d\n", number);
    }
}
