#include "ticket-booth.h"

#include <stdio.h>

int main(void)
{
    int type;
    int quantity;
    if (scanf("%d %d", &type, &quantity) != 2) {
        fputs("Expected a ticket type and a quantity.\n", stderr);
        return 1;
    }

    /* TODO: Look up the fare, print each ticket, and print the receipt. */
    return 0;
}
