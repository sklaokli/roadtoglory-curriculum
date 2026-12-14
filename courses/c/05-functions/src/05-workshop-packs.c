#include <stdio.h>

/* TODO: Add helpers for pack labels and the report. */

int main(void)
{
    /* TODO: Read inputs and print the report. Check the values for Bonus 2. */
    return 0;
}

/*
Instructor solution: replace each TODO and any placeholder code below it.

Helpers

static void print_pack_labels(int packs)
{
    for (int number = 1; number <= packs; number++) {
        printf("PACK %d\n", number);
    }
}

static void print_report(int attendees, int pack_size)
{
    int packs = attendees / pack_size;
    int remaining = attendees % pack_size;
    print_pack_labels(packs);
    printf("PACKS %d\n", packs);
    printf("LEFT %d\n", remaining);
}

Input and validation

    int attendees;
    int pack_size;

    if (scanf("%d %d", &attendees, &pack_size) != 2) {
        fputs("Expected an attendee count and a pack size.\n", stderr);
        return 1;
    }
    if (attendees < 0 || attendees > 20 || pack_size < 1 || pack_size > 5) {
        fputs("Expected 0 to 20 attendees and a pack size from 1 to 5.\n", stderr);
        return 1;
    }

    print_report(attendees, pack_size);
*/
