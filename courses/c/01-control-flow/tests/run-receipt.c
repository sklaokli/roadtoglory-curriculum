#include "ticket-booth.h"

#include <stdio.h>

int main(void)
{
    int unit_price;
    int quantity;
    if (scanf("%d %d", &unit_price, &quantity) != 2) {
        fputs("Expected a unit price and a ticket quantity.\n", stderr);
        return 1;
    }

    print_receipt(unit_price, quantity);
    return 0;
}
