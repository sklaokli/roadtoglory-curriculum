#include "ticket-booth.h"

#include <stdio.h>

int main(void)
{
    int age;
    if (scanf("%d", &age) != 1) {
        fputs("Expected an age.\n", stderr);
        return 1;
    }

    printf("%d\n", fare_for_age(age));
    return 0;
}
