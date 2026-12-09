#ifndef STUDENTMANAGEMENTSYSTEM_H
#define STUDENTMANAGEMENTSYSTEM_H

#include "Student.h"
#include <cstddef>
#include <string>
#include <vector>

class StudentManagementSystem {
private:
    std::vector<Student> students;

public:
    bool addStudent(const Student& student);
    const Student* findStudentById(int id) const;
    Student* findStudentById(int id);
    void displayAllStudents() const;
    bool searchStudentById(int id) const;
    bool removeStudentById(int id);
    bool updateStudent(int id,
                       const std::string& name,
                       int age,
                       const std::string& major,
                       const std::string& password);
    bool authenticateStudent(int id, const std::string& password) const;
    std::size_t getStudentCount() const;

    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    const std::vector<Student>& getAllStudents() const { return students; }
};

#endif
