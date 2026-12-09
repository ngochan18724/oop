#include "Admin.h"
#include "Student.h"
#include "StudentManagementSystem.h"
#include <filesystem>
#include <iostream>
#include <limits>
#include <string>

namespace fs = std::filesystem;

namespace {

constexpr const char* kDataFile = "data/students.csv";

void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int readInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            clearInputBuffer();
            return value;
        }
        std::cout << "Invalid number. Please enter an integer.\n";
        clearInputBuffer();
    }
}

std::string readLine(const std::string& prompt) {
    std::string line;
    std::cout << prompt;
    std::getline(std::cin, line);
    return line;
}

void persistStudents(const StudentManagementSystem& sms) {
    std::error_code ec;
    fs::create_directories("data", ec);
    if (!sms.saveToFile(kDataFile)) {
        std::cout << "Warning: Could not save student data to " << kDataFile << ".\n";
    }
}

void displayMainMenu() {
    std::cout << "\n=== Student Management System ===\n"
              << "1. Admin Login\n"
              << "2. Student Login\n"
              << "3. Exit\n";
}

void adminMenu(StudentManagementSystem& sms) {
    int choice = 0;
    do {
        std::cout << "\n--- Admin Menu ---\n"
                  << "1. Add Student\n"
                  << "2. Display All Students\n"
                  << "3. Search Student by ID\n"
                  << "4. Remove Student by ID\n"
                  << "5. Update Student\n"
                  << "6. Logout\n";
        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: {
                int id = readInt("Enter ID: ");
                std::string name = readLine("Enter Name: ");
                int age = readInt("Enter Age: ");
                std::string major = readLine("Enter Major: ");
                std::string password = readLine("Enter Password: ");

                Student newStudent(id, name, age, major, password);
                if (sms.addStudent(newStudent)) {
                    persistStudents(sms);
                    std::cout << "Student added and saved.\n";
                } else {
                    std::cout << "A student with ID " << id << " already exists.\n";
                }
                break;
            }
            case 2:
                sms.displayAllStudents();
                break;
            case 3: {
                int id = readInt("Enter Student ID to search: ");
                sms.searchStudentById(id);
                break;
            }
            case 4: {
                int id = readInt("Enter Student ID to remove: ");
                if (sms.removeStudentById(id)) {
                    persistStudents(sms);
                }
                break;
            }
            case 5: {
                int id = readInt("Enter ID of the student to update: ");
                if (sms.findStudentById(id) == nullptr) {
                    std::cout << "Student with ID " << id << " not found.\n";
                    break;
                }
                std::string name = readLine("Enter new Name: ");
                int age = readInt("Enter new Age: ");
                std::string major = readLine("Enter new Major: ");
                std::string password = readLine("Enter new Password: ");

                if (sms.updateStudent(id, name, age, major, password)) {
                    persistStudents(sms);
                }
                break;
            }
            case 6:
                std::cout << "Logging out...\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
                break;
        }
    } while (choice != 6);
}

void studentMenu(const StudentManagementSystem& sms) {
    int id = readInt("Enter your ID: ");
    std::string password = readLine("Enter your Password: ");

    if (sms.authenticateStudent(id, password)) {
        std::cout << "\nLogin successful! Student Profile:\n";
        sms.searchStudentById(id);
    } else {
        std::cout << "Invalid ID or Password. Please try again.\n";
    }
}

} // namespace

int main() {
    StudentManagementSystem sms;
    Admin admin("admin", "admin123"); // Demo credentials; replace before production use

    if (fs::exists(kDataFile)) {
        if (!sms.loadFromFile(kDataFile)) {
            std::cout << "Warning: Could not load data from " << kDataFile << ".\n";
        }
    }

    int choice = 0;
    do {
        displayMainMenu();
        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: {
                std::string username = readLine("Enter Admin Username: ");
                std::string password = readLine("Enter Admin Password: ");

                if (admin.authenticate(username, password)) {
                    std::cout << "Admin login successful!\n";
                    adminMenu(sms);
                } else {
                    std::cout << "Invalid admin credentials. Please try again.\n";
                }
                break;
            }
            case 2:
                studentMenu(sms);
                break;
            case 3:
                persistStudents(sms);
                std::cout << "Exiting the system.\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
                break;
        }
    } while (choice != 3);

    return 0;
}
