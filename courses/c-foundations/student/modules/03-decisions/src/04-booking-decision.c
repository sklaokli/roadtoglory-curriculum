#include "booking-decision.h"

#include <stdio.h>

int main(void)
{
    int age;
    int requested;
    int available;
    int hour;

    if (scanf("%d %d %d %d", &age, &requested, &available, &hour) != 4) {
        fputs("Expected an age, a seat request, available seats, and an hour.\n", stderr);
        return 1;
    }

    /* TODO: Call the three exercise functions and print the first applicable result. */
    return 0;
}
