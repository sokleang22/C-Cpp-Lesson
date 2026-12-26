// Lesson 4: a vector stores a flexible collection of values.
#include <iomanip>
#include <iostream>
#include <vector>

int main()
{
    const std::vector<int> scores{80, 95, 72, 88, 91};
    int total = 0;

    for (std::size_t index = 0; index < scores.size(); ++index) {
        std::cout << "Score " << index + 1 << ": " << scores[index] << '\n';
        total += scores[index];
    }

    const double average = static_cast<double>(total) / scores.size();
    std::cout << "Total: " << total << '\n';
    std::cout << "Average: " << std::fixed << std::setprecision(1) << average << '\n';
    return 0;
}
