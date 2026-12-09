#include "StudentManagementSystem.h"
#include <algorithm>
#include <iostream>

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