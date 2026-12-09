cmake_minimum_required(VERSION 3.14)
project(StudentManagementSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(student_management_system
    src/main.cpp
    src/Admin.cpp
    src/Student.cpp
    src/StudentManagementSystem.cpp
)

target_include_directories(student_management_system PRIVATE include)

if(MSVC)
    target_compile_options(student_management_system PRIVATE /W4)
else()
    target_compile_options(student_management_system PRIVATE -Wall -Wextra -Wpedantic)
endif()
