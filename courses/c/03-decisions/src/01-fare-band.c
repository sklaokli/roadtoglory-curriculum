#include "booking-decision.h"

int fare_for_age(int age)
{
    if (age <= 5) {
        return 0;
    }
    if (age <= 12) {
        return 20;
    }
    if (age <= 59) {
        return 40;
    }
    return 20;
}
