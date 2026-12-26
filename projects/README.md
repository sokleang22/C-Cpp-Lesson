# Gradebook project

This is a small console app for managing student scores. The C and C++ versions have the same features, so you can compare how each language handles the same problem.

## Features

- Add a student, subject, and score from 0 to 100
- List saved records
- Search student names
- Delete a record by its displayed number
- Show record count, average, highest score, and lowest score
- Load records at startup and save after changes and when exiting

The C version uses a fixed-size array and a `struct`. The C++ version uses a `std::vector` and a `Student` class. Both store data in a plain text file in the folder where the program is run: `gradebook_c.txt` or `gradebook_cpp.txt`.

## Build and run

From the project root, build with CMake:

```sh
cmake -S . -B build
cmake --build build
```

Run `build/bin/c_gradebook` or `build/bin/cpp_gradebook` (add `.exe` on Windows). For a multi-configuration generator, the executables may be under `build/Debug/bin`.

## Suggested learning path

1. Read `gradebook_c.c` first and trace how the menu calls helper functions.
2. Run both versions and add several records.
3. Open each generated text file to see how records are stored.
4. Compare the C array and struct with the C++ vector and class.
5. Try adding a feature, such as editing a score or sorting by score.
