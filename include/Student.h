#ifndef STUDENT_H
#define STUDENT_H

#include <string>

class Student {
private:
    int id;
    std::string name;
    int age;
    std::string major;
    std::string password;

public:
    Student(int studentId,
            const std::string& studentName,
            int studentAge,
            const std::string& studentMajor,
            const std::string& studentPassword);

    int getId() const;
    const std::string& getName() const;
    int getAge() const;
    const std::string& getMajor() const;
    const std::string& getPassword() const;

    void setName(const std::string& studentName);
    void setAge(int studentAge);
    void setMajor(const std::string& studentMajor);
    void setPassword(const std::string& studentPassword);

    void display() const;
};

#endif