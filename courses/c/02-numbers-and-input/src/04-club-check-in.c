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

/*
Instructor solution: replace the TODO with this code.

    int students = activity_total(morning, afternoon);

    print_head_count(students);
    print_team_size(students);
*/
