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

    int unit_price = fare_for_type(type);
    for (int number = 1; number <= quantity; number++) {
        print_ticket(number, unit_price);
    }
    print_receipt(quantity, unit_price);
    return 0;
}
