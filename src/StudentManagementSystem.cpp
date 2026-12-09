#include "StudentManagementSystem.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <utility>

namespace {

std::string escapeCsvField(const std::string& field) {
    bool needsQuotes = field.find_first_of(",\"\n\r") != std::string::npos;
    if (!needsQuotes) {
        return field;
    }

    std::string escaped = "\"";
    for (char ch : field) {
        if (ch == '"') {
            escaped += "\"\"";
        } else {
            escaped += ch;
        }
    }
    escaped += '"';
    return escaped;
}

bool parseCsvLine(const std::string& line, std::vector<std::string>& fields) {
    fields.clear();
    std::string current;
    bool inQuotes = false;

    for (std::size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (inQuotes) {
            if (ch == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    current += '"';
                    ++i;
                } else {
                    inQuotes = false;
                }
            } else {
                current += ch;
            }
        } else {
            if (ch == '"') {
                inQuotes = true;
            } else if (ch == ',') {
                fields.push_back(current);
                current.clear();
            } else if (ch == '\r') {
                // Ignore CR for CRLF line endings
            } else {
                current += ch;
            }
        }
    }

    if (inQuotes) {
        return false;
    }

    fields.push_back(current);
    return true;
}

} // namespace

bool StudentManagementSystem::addStudent(const Student& student) {
    if (findStudentById(student.getId()) != nullptr) {
        return false;
    }
    students.push_back(student);
    return true;
}

const Student* StudentManagementSystem::findStudentById(int id) const {
    for (const auto& student : students) {
        if (student.getId() == id) {
            return &student;
        }
    }
    return nullptr;
}

Student* StudentManagementSystem::findStudentById(int id) {
    for (auto& student : students) {
        if (student.getId() == id) {
            return &student;
        }
    }
    return nullptr;
}

void StudentManagementSystem::displayAllStudents() const {
    if (students.empty()) {
        std::cout << "No students found in the system.\n";
        return;
    }

    for (const auto& student : students) {
        student.display();
        std::cout << "--------------------\n";
    }
}

bool StudentManagementSystem::searchStudentById(int id) const {
    const Student* found = findStudentById(id);
    if (found == nullptr) {
        std::cout << "Student with ID " << id << " not found.\n";
        return false;
    }
    found->display();
    return true;
}

bool StudentManagementSystem::removeStudentById(int id) {
    auto it = std::find_if(students.begin(), students.end(),
                           [id](const Student& s) { return s.getId() == id; });
    if (it == students.end()) {
        std::cout << "Student with ID " << id << " not found.\n";
        return false;
    }

    students.erase(it);
    std::cout << "Student with ID " << id << " removed.\n";
    return true;
}

bool StudentManagementSystem::updateStudent(int id,
                                          const std::string& name,
                                          int age,
                                          const std::string& major,
                                          const std::string& password) {
    Student* found = findStudentById(id);
    if (found == nullptr) {
        std::cout << "Student with ID " << id << " not found.\n";
        return false;
    }

    found->setName(name);
    found->setAge(age);
    found->setMajor(major);
    found->setPassword(password);
    std::cout << "Student with ID " << id << " updated.\n";
    return true;
}

bool StudentManagementSystem::authenticateStudent(int id, const std::string& password) const {
    const Student* found = findStudentById(id);
    return (found != nullptr && found->getPassword() == password);
}

std::size_t StudentManagementSystem::getStudentCount() const {
    return students.size();
}

bool StudentManagementSystem::saveToFile(const std::string& filename) const {
    std::ofstream out(filename, std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }

    out << "id,name,age,major,password\n";
    for (const auto& student : students) {
        out << student.getId() << ','
            << escapeCsvField(student.getName()) << ','
            << student.getAge() << ','
            << escapeCsvField(student.getMajor()) << ','
            << escapeCsvField(student.getPassword()) << '\n';
    }

    return out.good();
}

bool StudentManagementSystem::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        return false;
    }

    std::vector<Student> loadedStudents;
    std::string line;
    bool isFirstLine = true;

    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }

        std::vector<std::string> fields;
        if (!parseCsvLine(line, fields)) {
            continue;
        }

        if (isFirstLine) {
            isFirstLine = false;
            if (fields.size() >= 5 && fields[0] == "id" && fields[1] == "name") {
                continue;
            }
        }

        if (fields.size() != 5) {
            continue;
        }

        try {
            int id = std::stoi(fields[0]);
            int age = std::stoi(fields[2]);
            loadedStudents.emplace_back(id, fields[1], age, fields[3], fields[4]);
        } catch (...) {
            continue;
        }
    }

    students = std::move(loadedStudents);
    return true;
}
const std::vector<Student>& getAllStudents() const { return students; }
