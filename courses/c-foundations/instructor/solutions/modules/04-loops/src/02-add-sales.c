#include "ticket-session.h"

#include <stdio.h>

int add_sales(int count)
{
    int total = 0;

    for (int sale = 0; sale < count; sale++) {
        int price;
        if (scanf("%d", &price) != 1) {
            return -1;
        }
        total += price;
    }
    return total;
}
