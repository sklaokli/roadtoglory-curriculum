#include "ticket-session.h"

#include <stdio.h>

int main(void)
{
    int advance_count;
    if (scanf("%d", &advance_count) != 1) {
        fputs("Expected an advance ticket count.\n", stderr);
        return 1;
    }

    /* TODO: Read the sales and walk-ups using the exercise functions, then print the session. */
    return 0;
}
