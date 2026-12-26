// Lesson 2: if statements, loops, and a small guessing game.
#include <iostream>

int main()
{
    constexpr int secret_number = 7;
    int guess = 0;
    int attempts = 0;

    std::cout << "Guess the secret number (1 to 10).\n";
    while (guess != secret_number) {
        std::cout << "Your guess: ";
        if (!(std::cin >> guess)) {
            std::cerr << "That was not a whole number.\n";
            return 1;
        }
        ++attempts;

        if (guess < secret_number) {
            std::cout << "Too low. Try again.\n";
        } else if (guess > secret_number) {
            std::cout << "Too high. Try again.\n";
        } else {
            std::cout << "Correct! You got it in " << attempts << " attempt(s).\n";
        }
    }

    return 0;
}
