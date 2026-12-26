// Lesson 3: declaring and calling a function.
#include <iostream>

double average(int first, int second, int third)
{
    return (first + second + third) / 3.0;
}

int main()
{
    const int math_score = 86;
    const int science_score = 92;
    const int art_score = 78;

    std::cout << "Average score: " << average(math_score, science_score, art_score) << '\n';
    return 0;
}
