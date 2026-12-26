/* Lesson 3: declaring and calling functions. */
#include <stdio.h>

double average(int first, int second, int third);

int main(void)
{
    int math_score = 86;
    int science_score = 92;
    int art_score = 78;

    printf("Average score: %.1f\n", average(math_score, science_score, art_score));
    return 0;
}

double average(int first, int second, int third)
{
    return (first + second + third) / 3.0;
}
