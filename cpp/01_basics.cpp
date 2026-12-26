// Lesson 1: variables, input, and output in C++.
#include <iostream>
#include <string>

int main()
{
    std::string name;
    int age = 0;

    std::cout << "What is your first name? ";
    if (!(std::cin >> name)) {
        std::cerr << "Could not read the name.\n";
        return 1;
    }

    std::cout << "How old are you? ";
    if (!(std::cin >> age)) {
        std::cerr << "Please enter a whole number for age.\n";
        return 1;
    }

    std::cout << "Hello, " << name << "! You are " << age << " years old.\n";
    std::cout << "Next year you will be " << age + 1 << ".\n";
    return 0;
}
