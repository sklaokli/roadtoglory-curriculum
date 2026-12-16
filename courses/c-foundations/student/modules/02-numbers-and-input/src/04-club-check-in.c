#include "club-check-in.h"

#include <stdio.h>

int main(void)
{
    int morning;
    int afternoon;
    if (scanf("%d %d", &morning, &afternoon) != 2) {
        fputs("Expected morning and afternoon counts.\n", stderr);
        return 1;
    }

    /* TODO: Calculate the total and pass it to both printing functions. */
    return 0;
}
