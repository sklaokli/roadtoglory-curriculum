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

/*
Instructor solution: replace the TODO with this code.

    if (!is_open(hour)) {
        printf("CLOSED\n");
    } else if (!seats_available(requested, available)) {
        printf("SOLD OUT\n");
    } else {
        printf("FARE %d\n", fare_for_age(age));
    }
*/
