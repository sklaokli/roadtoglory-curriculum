#include "booking-decision.h"

int seats_available(int requested, int available)
{
    return requested <= available;
}
