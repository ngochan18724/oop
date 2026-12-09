#include "Admin.h"
#include "Student.h"
#include "StudentManagementSystem.h"
#include <cassert>
#include <filesystem>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

void testAdminAuthentication() {
    Admin admin("admin", "admin123");
    assert(admin.getUsername() == "admin");
    assert(admin.authenticate("admin", "admin123"));
    assert(!admin.authenticate("admin", "wrongpass"));
    assert(!admin.authenticate("other", "admin123"));
}

void testCrudAndStudentAuth() {
    StudentManagementSystem sms;
    assert(sms.getStudentCount() == 0);

    Student s1(101, "Nguyen Van A", 20, "Electronics", "pass101");
    Student s2(102, "Tran Thi B, PhD", 21, "Computer Vision", "pass,202");
    Student duplicateId(101, "Duplicate", 22, "Physics", "dup");

    assert(sms.addStudent(s1));
    assert(sms.addStudent(s2));
    assert(!sms.addStudent(duplicateId));
    assert(sms.getStudentCount() == 2);

    assert(sms.findStudentById(101) != nullptr);
    assert(sms.findStudentById(999) == nullptr);

    assert(sms.authenticateStudent(101, "pass101"));
    assert(!sms.authenticateStudent(101, "wrong"));
    assert(!sms.authenticateStudent(999, "pass101"));

    assert(sms.updateStudent(101, "Nguyen Van A Updated", 21, "Robotics", "newpass"));
    assert(sms.authenticateStudent(101, "newpass"));
    assert(!sms.authenticateStudent(101, "pass101"));
    assert(!sms.updateStudent(999, "Ghost", 19, "None", "none"));

    assert(sms.removeStudentById(102));
    assert(!sms.removeStudentById(102));
    assert(sms.getStudentCount() == 1);
}

void testCsvPersistence() {
    const std::string tempFile = "test_students_temp.csv";
    std::error_code ec;
    fs::remove(tempFile, ec);

    StudentManagementSystem sms;
    sms.addStudent(Student(201, "Le Minh", 20, "Embedded Systems", "sec\"1"));
    sms.addStudent(Student(202, "Pham, Hoa", 22, "IC Design", "sec,2"));

    assert(sms.saveToFile(tempFile));
    assert(fs::exists(tempFile));

    StudentManagementSystem loadedSms;
    assert(loadedSms.loadFromFile(tempFile));
    assert(loadedSms.getStudentCount() == 2);
    assert(loadedSms.authenticateStudent(201, "sec\"1"));
    assert(loadedSms.authenticateStudent(202, "sec,2"));

    const Student* s202 = loadedSms.findStudentById(202);
    assert(s202 != nullptr);
    assert(s202->getName() == "Pham, Hoa");
    assert(s202->getMajor() == "IC Design");

    fs::remove(tempFile, ec);
}

int main() {
    testAdminAuthentication();
    testCrudAndStudentAuth();
    testCsvPersistence();
    std::cout << "All unit tests passed successfully!\n";
    return 0;
}
