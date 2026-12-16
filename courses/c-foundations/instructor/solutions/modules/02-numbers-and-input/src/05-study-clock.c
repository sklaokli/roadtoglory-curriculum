#include <stdio.h>

int main(void)
{
    int first;
    int second;
    int numbers_read = scanf("%d %d", &first, &second);
    if (numbers_read != 2) {
        fputs("Expected two whole numbers.\n", stderr);
        return 1;
    }

    int total = first + second;
    printf("TOTAL %d\n", total);
    printf("HOURS %d\n", total / 60);
    printf("MINUTES %d\n", total % 60);
    return 0;
}
