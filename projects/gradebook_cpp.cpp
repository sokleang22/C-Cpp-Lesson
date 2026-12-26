// Gradebook: a larger beginner project using classes, vectors, functions,
// input validation, searching, and file I/O.
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

struct Student {
    std::string name;
    std::string subject;
    int score;
};

class Gradebook {
public:
    explicit Gradebook(std::string filename) : filename_(std::move(filename))
    {
        load();
    }

    void run()
    {
        std::cout << "Welcome to the C++ Gradebook (" << students_.size()
                  << " record(s) loaded).\n";
        for (;;) {
            std::cout << "\n1. Add record\n2. List records\n3. Search names\n"
                         "4. Delete record\n5. Show statistics\n0. Save and exit\n";
            int choice = read_integer("Choose: ", 0, 5);
            switch (choice) {
                case 1: add_student(); break;
                case 2: list_students(); break;
                case 3: search_students(); break;
                case 4: delete_student(); break;
                case 5: show_statistics(); break;
                case 0:
                    save();
                    std::cout << "Saved. Goodbye!\n";
                    return;
            }
        }
    }

private:
    static std::string read_line(const std::string& prompt)
    {
        std::cout << prompt;
        std::string line;
        std::getline(std::cin, line);
        return line;
    }

    static int read_integer(const std::string& prompt, int minimum, int maximum)
    {
        for (;;) {
            const std::string line = read_line(prompt);
            if (!std::cin) return 0;
            std::istringstream input(line);
            int value;
            char extra;
            if ((input >> value) && !(input >> extra) && value >= minimum && value <= maximum) {
                return value;
            }
            std::cout << "Enter a whole number from " << minimum << " to " << maximum << ".\n";
        }
    }

    void load()
    {
        std::ifstream file(filename_);
        std::string line;
        while (std::getline(file, line)) {
            std::istringstream row(line);
            Student student;
            std::string score_text;
            if (std::getline(row, student.name, '|') &&
                std::getline(row, student.subject, '|') &&
                std::getline(row, score_text)) {
                std::istringstream score_input(score_text);
                char extra;
                if ((score_input >> student.score) && !(score_input >> extra) &&
                    student.score >= 0 && student.score <= 100) {
                    students_.push_back(student);
                }
            }
        }
    }

    void save() const
    {
        std::ofstream file(filename_);
        if (!file) {
            std::cout << "Could not save " << filename_ << ".\n";
            return;
        }
        for (const Student& student : students_) {
            file << student.name << '|' << student.subject << '|' << student.score << '\n';
        }
    }

    void list_students() const
    {
        if (students_.empty()) {
            std::cout << "No records yet. Add a student to get started.\n";
            return;
        }
        std::cout << '\n' << std::left << std::setw(5) << "No." << std::setw(24) << "Student"
                  << std::setw(24) << "Subject" << "Score\n";
        std::cout << "---------------------------------------------------------------\n";
        for (std::size_t i = 0; i < students_.size(); ++i) {
            std::cout << std::left << std::setw(5) << i + 1 << std::setw(24) << students_[i].name
                      << std::setw(24) << students_[i].subject << students_[i].score << '\n';
        }
    }

    void add_student()
    {
        Student student;
        student.name = read_line("Student name: ");
        student.subject = read_line("Subject: ");
        if (student.name.empty() || student.subject.empty() ||
            student.name.find('|') != std::string::npos ||
            student.subject.find('|') != std::string::npos) {
            std::cout << "Name and subject must be nonempty and cannot contain '|'.\n";
            return;
        }
        student.score = read_integer("Score (0-100): ", 0, 100);
        students_.push_back(student);
        save();
        std::cout << "Record added.\n";
    }

    void search_students() const
    {
        const std::string query = read_line("Search name contains: ");
        if (query.empty()) {
            std::cout << "Enter a name to search for.\n";
            return;
        }
        bool found = false;
        for (std::size_t i = 0; i < students_.size(); ++i) {
            if (students_[i].name.find(query) != std::string::npos) {
                std::cout << i + 1 << ". " << students_[i].name << " — "
                          << students_[i].subject << ": " << students_[i].score << '\n';
                found = true;
            }
        }
        if (!found) std::cout << "No matching students found.\n";
    }

    void delete_student()
    {
        list_students();
        if (students_.empty()) return;
        const int selection = read_integer("Record number to delete (0 cancels): ",
                                           0, static_cast<int>(students_.size()));
        if (selection == 0) return;
        students_.erase(students_.begin() + selection - 1);
        save();
        std::cout << "Record deleted.\n";
    }

    void show_statistics() const
    {
        if (students_.empty()) {
            std::cout << "There are no scores to summarize yet.\n";
            return;
        }
        int total = 0;
        int highest = students_.front().score;
        int lowest = students_.front().score;
        for (const Student& student : students_) {
            total += student.score;
            highest = std::max(highest, student.score);
            lowest = std::min(lowest, student.score);
        }
        std::cout << "Records: " << students_.size() << "\nAverage: " << std::fixed
                  << std::setprecision(1) << static_cast<double>(total) / students_.size()
                  << "\nHighest: " << highest << "\nLowest: " << lowest << '\n';
    }

    std::string filename_;
    std::vector<Student> students_;
};

int main()
{
    Gradebook gradebook{"gradebook_cpp.txt"};
    gradebook.run();
    return 0;
}
