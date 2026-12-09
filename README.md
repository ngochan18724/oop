# Student Management System (C++17)
[![C++ CI](https://github.com/ngochan18724/oop/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/ngochan18724/oop/actions/workflows/ci.yml)

A modular C++17 Student Management System built with **CMake**, featuring role-based access (Admin & Student), CSV persistence with quote/comma escaping, a formatted console UI (`ConsoleUI`), an optional interactive TUI (`FTXUI`), unit tests via **CTest**, and automated **GitHub Actions** CI/CD.

## Features

* **Role-Based Menus**:
  * **Admin Dashboard**: Add, list, search, update, and remove (with confirmation) student records, plus manual or automatic saving.
  * **Student Portal**: Authenticate by Student ID and password to view profile details.
* **CSV Persistence**: Saves and loads student records (`data/students.csv`) with proper CSV field escaping and parsing.
* **Console UI (`ConsoleUI`)**: Formatted headers, status messages, dynamic ASCII tables, and major-based student count summaries.
* **Optional FTXUI TUI**: Interactive terminal UI target (`student_management_tui`) enabled via CMake option (`-DENABLE_TUI=ON`).
* **Automated Testing & CI**: Unit tests executed via `ctest` and end-to-end flow checks on GitHub Actions.

## Project Structure

```text
.
├── .github/
│   └── workflows/
│       └── ci.yml                  # Build, unit tests (CTest), and E2E check
├── include/
│   ├── Admin.h
│   ├── ConsoleUI.h
│   ├── Student.h
│   └── StudentManagementSystem.h
├── src/
│   ├── Admin.cpp
│   ├── ConsoleUI.cpp
│   ├── main.cpp                    # Console application entry point
│   ├── Student.cpp
│   ├── StudentManagementSystem.cpp
│   └── tui_main.cpp                # Optional FTXUI TUI entry point
├── tests/
│   └── test_student_management.cpp # Unit tests (Admin, CRUD, auth, CSV)
└── CMakeLists.txt
```

## Build & Run
1. Console Application & Unit Tests
Bash
cmake -B build -S .
cmake --build build
ctest --test-dir build --output-on-failure
./build/student_management_system
2. Optional FTXUI TUI Build
```Bash
cmake -B build-tui -S . -DENABLE_TUI=ON
cmake --build build-tui --target student_management_tui
./build-tui/student_management_tui
```

## Default Demo Credentials
```
Admin: admin / admin123 (change before production use)
Student: Created by Admin with a numeric ID and password.
```

## CI / CD
Every push or pull request to main runs the GitHub Actions pipeline defined in .github/workflows/ci.yml:

1. Configures and builds the project with CMake and g++.

2. Runs unit tests with ctest.

3. Runs a scripted end-to-end session to verify core workflows and CSV output.
