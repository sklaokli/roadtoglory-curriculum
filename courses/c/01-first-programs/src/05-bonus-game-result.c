#include <stdio.h>

int main(void)
{
    printf("Game Result\n");
    printf("Player: %s\n", "Ada");
    printf("Grade: %c\n", 'B');
    printf("Score: %d\n", 24);
    printf("Accuracy: 100%%\n");
    printf("Match ID: %x\n", 42u);
    if (fflush(stdout) == EOF || ferror(stdout)) {
        fputs("Could not write the game result card.\n", stderr);
        return 1;
    }
    return 0;
}
