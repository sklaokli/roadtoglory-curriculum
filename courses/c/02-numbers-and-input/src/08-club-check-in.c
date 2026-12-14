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

    int students = activity_total(morning, afternoon);

    print_head_count(students);
    print_team_size(students);
    return 0;
}
