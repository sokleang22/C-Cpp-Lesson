/* Lesson 2: if statements, loops, and a small guessing game. */
#include <stdio.h>

int main(void)
{
    const int secret_number = 7;
    int guess = 0;
    int attempts = 0;

    printf("Guess the secret number (1 to 10).\n");
    while (guess != secret_number) {
        printf("Your guess: ");
        if (scanf("%d", &guess) != 1) {
            printf("That was not a whole number.\n");
            return 1;
        }
        attempts++;

        if (guess < secret_number) {
            printf("Too low. Try again.\n");
        } else if (guess > secret_number) {
            printf("Too high. Try again.\n");
        } else {
            printf("Correct! You got it in %d attempt(s).\n", attempts);
        }
    }

    return 0;
}
