# Student Management System (C++)

A console-based Student Management System written in modern C++ (C++17) demonstrating object-oriented design, encapsulation, and input validation.

## Features
- **Admin Authentication & Management**: Add, view, search, update, and remove student records, with duplicate ID protection.
- **Student Login**: Students can log in with their ID and password to view their profile.
- **Input Validation**: Handles invalid numeric inputs safely without infinite loops.

## Build & Run

### Using CMake
```bash
cmake -B build -S .
cmake --build build
./build/student_management_system
```

### Using g++ directly
```Bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/*.cpp -o student_management_system
./student_management_system
```

### Default Demo Admin Credentials
``` bash
Username: admin
Password: admin123
```

![C++ CI](https://github.com/ngochan18724/oop/actions/workflows/ci.yml/badge.svg)
