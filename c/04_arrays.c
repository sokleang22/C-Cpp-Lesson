/* Lesson 4: arrays and counting with a loop. */
#include <stdio.h>

int main(void)
{
    const int scores[] = {80, 95, 72, 88, 91};
    const int count = (int)(sizeof scores / sizeof scores[0]);
    int total = 0;

    for (int index = 0; index < count; index++) {
        printf("Score %d: %d\n", index + 1, scores[index]);
        total += scores[index];
    }

    printf("Total: %d\n", total);
    printf("Average: %.1f\n", total / (double)count);
    return 0;
}
