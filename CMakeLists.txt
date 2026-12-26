cmake_minimum_required(VERSION 3.16)
project(C_and_CPP_Starter_Lessons LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

set(C_LESSONS
    01_basics
    02_control_flow
    03_functions
    04_arrays
    05_records
)
foreach(lesson IN LISTS C_LESSONS)
    add_executable(c_${lesson} "c/${lesson}.c")
endforeach()

set(CPP_LESSONS
    01_basics
    02_control_flow
    03_functions
    04_arrays
    05_classes
)
foreach(lesson IN LISTS CPP_LESSONS)
    add_executable(cpp_${lesson} "cpp/${lesson}.cpp")
endforeach()

add_executable(c_gradebook "projects/gradebook_c.c")
add_executable(cpp_gradebook "projects/gradebook_cpp.cpp")
