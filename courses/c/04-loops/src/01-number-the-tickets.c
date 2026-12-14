#include "ticket-session.h"

#include <stdio.h>

void print_ticket_numbers(int count)
{
    for (int number = 1; number <= count; number++) {
        printf("TICKET %d\n", number);
    }
}
