/* Lesson 5: grouping related values in a struct. */
#include <stdio.h>

struct Student {
    char name[40];
    int score;
};

int main(void)
{
    const struct Student student = {"Avery", 94};
    printf("Student: %s\n", student.name);
    printf("Score: %d\n", student.score);

    if (student.score >= 90) {
        printf("Result: excellent\n");
    }
    return 0;
}
