#include <stdio.h>

int main(void)
{
    /* TODO: Read the visit details and print the result. Add input checks for Bonus 2. */
    return 0;
}

/*
Instructor solution: replace the TODO with this code.

    int age;
    int hour;
    int seats;

    if (scanf("%d %d %d", &age, &hour, &seats) != 3) {
        fputs("Expected an age, an hour, and a seat count.\n", stderr);
        return 1;
    }
    if (age < 0 || age > 120 || hour < 0 || hour > 23 || seats < 0 || seats > 10) {
        fputs("A value is outside its allowed range.\n", stderr);
        return 1;
    }

    if (hour < 10 || hour >= 16) {
        printf("CLOSED\n");
    } else if (seats == 0) {
        printf("FULL\n");
    } else if (age < 18) {
        printf("JUNIOR PASS\n");
    } else {
        printf("ADULT PASS\n");
    }
*/
