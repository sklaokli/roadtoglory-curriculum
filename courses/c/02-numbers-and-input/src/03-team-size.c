#include "club-check-in.h"

#include <stdio.h>

void print_team_size(int students)
{
    int teams = students / 4;
    int remaining = students % 4;

    printf("TEAMS %d\n", teams);
    printf("LEFT %d\n", remaining);
}
