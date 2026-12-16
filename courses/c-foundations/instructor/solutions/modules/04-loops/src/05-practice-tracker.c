#include <stdio.h>

int main(void)
{
    int sessions = 0;
    int total = 0;
    int minutes;

    while (scanf("%d", &minutes) == 1) {
        if (minutes == 0) {
            printf("SESSIONS %d\n", sessions);
            printf("MINUTES %d\n", total);
            return 0;
        }
        if (minutes < 1 || minutes > 120 || sessions == 10) {
            fputs("Expected up to ten practice times from 1 to 120 minutes.\n", stderr);
            return 1;
        }
        sessions++;
        total += minutes;
    }

    fputs("Expected practice times followed by 0.\n", stderr);
    return 1;
}
