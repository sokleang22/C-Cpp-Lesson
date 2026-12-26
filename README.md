# C and C++ Starter Lessons

A small, hands-on project for learning the foundations of C and C++. Each lesson is a separate program, so you can build and run one example at a time.

For a larger project that combines the lessons, see [the Gradebook project](projects/README.md). It has a C version and a C++ version.

## Lessons

| Topic | C | C++ |
|---|---|---|
| Variables and input | `c/01_basics.c` | `cpp/01_basics.cpp` |
| Conditions and loops | `c/02_control_flow.c` | `cpp/02_control_flow.cpp` |
| Functions | `c/03_functions.c` | `cpp/03_functions.cpp` |
| Arrays and collections | `c/04_arrays.c` | `cpp/04_arrays.cpp` |
| Structs and classes | `c/05_records.c` | `cpp/05_classes.cpp` |

The examples use a tiny number-guessing game, grade calculation, reusable functions, score collections, and a simple student record/class. Read the comments and change the values to experiment.

## Build with CMake

Install a C compiler, a C++ compiler, and CMake. From this folder, run:

```sh
cmake -S . -B build
cmake --build build
```

Executables are placed in `build/bin`. Run one by its target name, for example:

```sh
./build/bin/c_01_basics
./build/bin/cpp_05_classes
```

On Windows, the executable files have `.exe` at the end. CMake may place them under a configuration folder such as `build/Debug/bin` when using a multi-configuration generator.

## Build one file directly

```sh
gcc -std=c11 -Wall -Wextra -pedantic c/01_basics.c -o c_01_basics
g++ -std=c++17 -Wall -Wextra -pedantic cpp/01_basics.cpp -o cpp_01_basics
```

Then run the executable created for your operating system. The C examples use standard C; the C++ examples use standard C++17.
