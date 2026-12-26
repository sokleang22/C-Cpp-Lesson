/*
 * Gradebook: a larger beginner project using structs, arrays, functions,
 * input validation, searching, and file I/O.
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 200
#define TEXT_SIZE 60
#define SAVE_FILE "gradebook_c.txt"

typedef struct {
    char name[TEXT_SIZE];
    char subject[TEXT_SIZE];
    int score;
} Student;

typedef struct {
    Student students[MAX_STUDENTS];
    int count;
} Gradebook;

static int read_line(const char *prompt, char *buffer, size_t size)
{
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }
    size_t length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    } else {
        int character;
        while ((character = getchar()) != '\n' && character != EOF) {
            /* Discard the remainder of an overlong input line. */
        }
    }
    return 1;
}

static int read_integer(const char *prompt, int minimum, int maximum, int *value)
{
    char line[80];
    char *end = NULL;
    long parsed;

    for (;;) {
        if (!read_line(prompt, line, sizeof line)) {
            return 0;
        }
        parsed = strtol(line, &end, 10);
        while (isspace((unsigned char)*end)) {
            ++end;
        }
        if (end != line && *end == '\0' && parsed >= minimum && parsed <= maximum) {
            *value = (int)parsed;
            return 1;
        }
        printf("Enter a whole number from %d to %d.\n", minimum, maximum);
    }
}

static void save_gradebook(const Gradebook *book)
{
    FILE *file = fopen(SAVE_FILE, "w");
    if (file == NULL) {
        printf("Could not save %s.\n", SAVE_FILE);
        return;
    }
    for (int i = 0; i < book->count; ++i) {
        fprintf(file, "%s|%s|%d\n", book->students[i].name,
                book->students[i].subject, book->students[i].score);
    }
    fclose(file);
}

static void load_gradebook(Gradebook *book)
{
    FILE *file = fopen(SAVE_FILE, "r");
    char line[TEXT_SIZE * 2 + 32];
    if (file == NULL) {
        return;
    }
    while (book->count < MAX_STUDENTS && fgets(line, sizeof line, file) != NULL) {
        Student student;
        if (sscanf(line, "%59[^|]|%59[^|]|%d", student.name,
                   student.subject, &student.score) == 3 &&
            student.score >= 0 && student.score <= 100) {
            book->students[book->count++] = student;
        }
    }
    fclose(file);
}

static void list_students(const Gradebook *book)
{
    if (book->count == 0) {
        printf("No records yet. Add a student to get started.\n");
        return;
    }
    printf("\n%-4s %-24s %-24s %s\n", "No.", "Student", "Subject", "Score");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < book->count; ++i) {
        printf("%-4d %-24s %-24s %d\n", i + 1, book->students[i].name,
               book->students[i].subject, book->students[i].score);
    }
}

static void add_student(Gradebook *book)
{
    if (book->count == MAX_STUDENTS) {
        printf("The gradebook is full.\n");
        return;
    }
    Student student;
    if (!read_line("Student name: ", student.name, sizeof student.name) ||
        !read_line("Subject: ", student.subject, sizeof student.subject)) {
        return;
    }
    if (student.name[0] == '\0' || student.subject[0] == '\0' ||
        strchr(student.name, '|') != NULL || strchr(student.subject, '|') != NULL) {
        printf("Name and subject must be nonempty and cannot contain '|'.\n");
        return;
    }
    if (!read_integer("Score (0-100): ", 0, 100, &student.score)) {
        return;
    }
    book->students[book->count++] = student;
    save_gradebook(book);
    printf("Record added.\n");
}

static void search_students(const Gradebook *book)
{
    char query[TEXT_SIZE];
    int found = 0;
    if (!read_line("Search name contains: ", query, sizeof query) || query[0] == '\0') {
        printf("Enter a name to search for.\n");
        return;
    }
    for (int i = 0; i < book->count; ++i) {
        if (strstr(book->students[i].name, query) != NULL) {
            printf("%d. %s — %s: %d\n", i + 1, book->students[i].name,
                   book->students[i].subject, book->students[i].score);
            found = 1;
        }
    }
    if (!found) {
        printf("No matching students found.\n");
    }
}

static void delete_student(Gradebook *book)
{
    int selection;
    list_students(book);
    if (book->count == 0 || !read_integer("Record number to delete (0 cancels): ",
                                          0, book->count, &selection) || selection == 0) {
        return;
    }
    for (int i = selection - 1; i < book->count - 1; ++i) {
        book->students[i] = book->students[i + 1];
    }
    --book->count;
    save_gradebook(book);
    printf("Record deleted.\n");
}

static void show_statistics(const Gradebook *book)
{
    if (book->count == 0) {
        printf("There are no scores to summarize yet.\n");
        return;
    }
    int total = 0;
    int highest = 0;
    int lowest = 100;
    for (int i = 0; i < book->count; ++i) {
        int score = book->students[i].score;
        total += score;
        if (score > highest) highest = score;
        if (score < lowest) lowest = score;
    }
    printf("Records: %d\nAverage: %.1f\nHighest: %d\nLowest: %d\n",
           book->count, total / (double)book->count, highest, lowest);
}

int main(void)
{
    Gradebook book = {0};
    int choice;
    load_gradebook(&book);
    printf("Welcome to the C Gradebook (%d record(s) loaded).\n", book.count);

    for (;;) {
        printf("\n1. Add record\n2. List records\n3. Search names\n"
               "4. Delete record\n5. Show statistics\n0. Save and exit\n");
        if (!read_integer("Choose: ", 0, 5, &choice)) {
            save_gradebook(&book);
            break;
        }
        switch (choice) {
            case 1: add_student(&book); break;
            case 2: list_students(&book); break;
            case 3: search_students(&book); break;
            case 4: delete_student(&book); break;
            case 5: show_statistics(&book); break;
            case 0:
                save_gradebook(&book);
                printf("Saved. Goodbye!\n");
                return 0;
        }
    }
    return 0;
}
