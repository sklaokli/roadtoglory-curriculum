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

    if (!is_open(hour)) {
        printf("CLOSED\n");
    } else if (!seats_available(requested, available)) {
        printf("SOLD OUT\n");
    } else {
        printf("FARE %d\n", fare_for_age(age));
    }
    return 0;
}
