#include "ticket-booth.h"

#include <stdio.h>

int main(void)
{
    int quantity;
    if (scanf("%d", &quantity) != 1) {
        fputs("Expected a ticket quantity.\n", stderr);
        return 1;
    }

    print_tickets(quantity);
    return 0;
}
