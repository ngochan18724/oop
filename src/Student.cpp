#include "Student.h"
#include <iostream>

Student::Student(int studentId,
                 const std::string& studentName,
                 int studentAge,
                 const std::string& studentMajor,
                 const std::string& studentPassword)
    : id(studentId), name(studentName), age(studentAge), major(studentMajor), password(studentPassword) {}

int Student::getId() const {
    return id;
}

const std::string& Student::getName() const {
    return name;
}

int Student::getAge() const {
    return age;
}

const std::string& Student::getMajor() const {
    return major;
}

const std::string& Student::getPassword() const {
    return password;
}

void Student::setName(const std::string& studentName) {
    name = studentName;
}

void Student::setAge(int studentAge) {
    age = studentAge;
}

void Student::setMajor(const std::string& studentMajor) {
    major = studentMajor;
}

void Student::setPassword(const std::string& studentPassword) {
    password = studentPassword;
}

void Student::display() const {
    std::cout << "ID: " << id << "\n"
              << "Name: " << name << "\n"
              << "Age: " << age << "\n"
              << "Major: " << major << "\n";
}