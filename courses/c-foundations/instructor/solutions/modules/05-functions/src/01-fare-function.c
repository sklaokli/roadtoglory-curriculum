#include "ticket-booth.h"

int fare_for_type(int type)
{
    if (type == 1) {
        return 20;
    }
    return 40;
}
