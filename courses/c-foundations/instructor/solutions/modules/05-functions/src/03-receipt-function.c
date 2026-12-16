#include "ticket-booth.h"

#include <stdio.h>

static int booking_total(int quantity, int unit_price)
{
    return quantity * unit_price;
}

void print_receipt(int quantity, int unit_price)
{
    printf("COUNT %d\n", quantity);
    printf("TOTAL %d\n", booking_total(quantity, unit_price));
}
