// Lesson 5: a class keeps data and related behavior together.
#include <iostream>
#include <string>
#include <utility>

class Student {
public:
    Student(std::string student_name, int student_score)
        : name(std::move(student_name)), score(student_score)
    {
    }

    void print_summary() const
    {
        std::cout << "Student: " << name << '\n';
        std::cout << "Score: " << score << '\n';
        std::cout << "Result: " << (score >= 90 ? "excellent" : "keep practicing") << '\n';
    }

private:
    std::string name;
    int score;
};

int main()
{
    const Student student{"Avery", 94};
    student.print_summary();
    return 0;
}
