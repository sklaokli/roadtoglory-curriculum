#include "ticket-booth.h"

#include <stdio.h>

int main(void)
{
    int age;
    int quantity;
    if (scanf("%d %d", &age, &quantity) != 2) {
        fputs("Expected an age and a ticket quantity.\n", stderr);
        return 1;
    }

    /* TODO: Use the three exercise functions to complete the booking. */
    return 0;
}
