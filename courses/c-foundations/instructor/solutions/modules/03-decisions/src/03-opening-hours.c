#include "booking-decision.h"

int is_open(int hour)
{
    return hour >= 9 && hour < 17;
}
