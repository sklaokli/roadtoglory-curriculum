#include "ticket-booth.h"

int fare_for_age(int age)
{
    /* TODO: Return the price for this age using the fare table. */

    if (age <= 5)
        return (0);
    else if (age > 5 && age <= 12)
        return 20;
    else if (age > 12 && age <= 59)
        return 40;
    else if (age > 59 && age <= 120)
        return 20;
    return -1;
}
