/* Lesson 1: variables, input, and output in C. */
#include <stdio.h>

int main(void)
{
    char name[40];
    int age;

    printf("What is your first name? ");
    if (scanf("%39s", name) != 1) {
        printf("Could not read the name.\n");
        return 1;
    }

    printf("How old are you? ");
    if (scanf("%d", &age) != 1) {
        printf("Please enter a whole number for age.\n");
        return 1;
    }

    printf("Hello, %s! You are %d years old.\n", name, age);
    printf("Next year you will be %d.\n", age + 1);
    return 0;
}
