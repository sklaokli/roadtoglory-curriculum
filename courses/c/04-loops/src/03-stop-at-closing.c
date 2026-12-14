#include "ticket-session.h"

#include <stdio.h>

int count_walkups(void)
{
    int count = 0;
    int code;

    while (scanf("%d", &code) == 1) {
        if (code == 0) {
            return count;
        }
        count++;
    }
    return -1;
}
