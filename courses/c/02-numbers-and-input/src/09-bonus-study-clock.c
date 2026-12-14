#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool read_minutes(const char **cursor, int *minutes)
{
    char *end;
    long value = strtol(*cursor, &end, 10);
    if (end == *cursor || value < 0 || value > 120) {
        return false;
    }

    *cursor = end;
    *minutes = (int)value;
    return true;
}

int main(void)
{
    char line[64];
    int first;
    int second;
    if (fgets(line, sizeof line, stdin) == NULL ||
        (strchr(line, '\n') == NULL && !feof(stdin))) {
        fputs("Expected one line with two study times.\n", stderr);
        return 1;
    }

    const char *cursor = line;
    if (!read_minutes(&cursor, &first) || !isspace((unsigned char)*cursor) ||
        !read_minutes(&cursor, &second)) {
        fputs("Expected two whole numbers from 0 to 120.\n", stderr);
        return 1;
    }
    while (isspace((unsigned char)*cursor)) {
        cursor++;
    }
    if (*cursor != '\0') {
        fputs("Expected exactly two study times.\n", stderr);
        return 1;
    }

    int total = first + second;
    printf("TOTAL %d\n", total);
    printf("HOURS %d\n", total / 60);
    printf("MINUTES %d\n", total % 60);
    return 0;
}
