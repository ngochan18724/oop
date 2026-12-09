#include "Admin.h"
#include "ConsoleUI.h"
#include "Student.h"
#include "StudentManagementSystem.h"
#include <filesystem>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

namespace {

constexpr const char* kDataFile = "data/students.csv";

void persistStudents(const StudentManagementSystem& sms) {
    std::error_code ec;
    fs::create_directories("data", ec);
    if (!sms.saveToFile(kDataFile)) {
        ConsoleUI::printWarning("Could not save student data to " + std::string(kDataFile) + ".");
    }
}

void displayMainMenu() {
    ConsoleUI::printHeader("STUDENT MANAGEMENT SYSTEM");
    std::cout << "  [1] Admin Login\n"
              << "  [2] Student Login\n"
              << "  [3] Exit\n"
              << "----------------------------------------------------\n";
}

void adminMenu(StudentManagementSystem& sms) {
    int choice = 0;
    do {
        ConsoleUI::printHeader("ADMIN DASHBOARD");
        ConsoleUI::printMajorSummary(sms.getAllStudents());
        std::cout << "----------------------------------------------------\n"
                  << "  [1] Add Student\n"
                  << "  [2] Display All Students\n"
                  << "  [3] Search Student by ID\n"
                  << "  [4] Remove Student by ID\n"
                  << "  [5] Update Student\n"
                  << "  [6] Save Data Now\n"
                  << "  [7] Logout\n"
                  << "----------------------------------------------------\n";
        choice = ConsoleUI::readInt("Select an option: ");

        switch (choice) {
            case 1: {
                ConsoleUI::printHeader("ADD NEW STUDENT");
                int id = ConsoleUI::readInt("  ID       : ");
                std::string name = ConsoleUI::readLine("  Name     : ");
                int age = ConsoleUI::readInt("  Age      : ");
                std::string major = ConsoleUI::readLine("  Major    : ");
                std::string password = ConsoleUI::readLine("  Password : ");

                Student newStudent(id, name, age, major, password);
                if (sms.addStudent(newStudent)) {
                    persistStudents(sms);
                    ConsoleUI::printSuccess("Student added and saved to " + std::string(kDataFile) + ".");
                } else {
                    ConsoleUI::printWarning("A student with ID " + std::to_string(id) + " already exists.");
                }
                break;
            }
            case 2:
                ConsoleUI::printHeader("ALL STUDENTS");
                ConsoleUI::printMajorSummary(sms.getAllStudents());
                ConsoleUI::printStudentTable(sms.getAllStudents());
                break;
            case 3: {
                ConsoleUI::printHeader("SEARCH STUDENT");
                int id = ConsoleUI::readInt("  Enter Student ID: ");
                sms.searchStudentById(id);
                break;
            }
            case 4: {
                ConsoleUI::printHeader("REMOVE STUDENT");
                int id = ConsoleUI::readInt("  Enter Student ID to remove: ");
                if (sms.findStudentById(id) == nullptr) {
                    ConsoleUI::printWarning("Student with ID " + std::to_string(id) + " not found.");
                    break;
                }
                if (ConsoleUI::confirm("  Are you sure you want to remove this student?")) {
                    if (sms.removeStudentById(id)) {
                        persistStudents(sms);
                        ConsoleUI::printSuccess("Changes saved.");
                    }
                } else {
                    ConsoleUI::printInfo("Removal cancelled.");
                }
                break;
            }
            case 5: {
                ConsoleUI::printHeader("UPDATE STUDENT");
                int id = ConsoleUI::readInt("  Enter Student ID to update: ");
                if (sms.findStudentById(id) == nullptr) {
                    ConsoleUI::printWarning("Student with ID " + std::to_string(id) + " not found.");
                    break;
                }
                std::string name = ConsoleUI::readLine("  New Name     : ");
                int age = ConsoleUI::readInt("  New Age      : ");
                std::string major = ConsoleUI::readLine("  New Major    : ");
                std::string password = ConsoleUI::readLine("  New Password : ");

                if (sms.updateStudent(id, name, age, major, password)) {
                    persistStudents(sms);
                    ConsoleUI::printSuccess("Changes saved.");
                }
                break;
            }
            case 6:
                persistStudents(sms);
                ConsoleUI::printSuccess("Data saved to " + std::string(kDataFile) + ".");
                break;
            case 7:
                ConsoleUI::printInfo("Logging out from Admin...");
                break;
            default:
                ConsoleUI::printWarning("Invalid choice. Please select 1-7.");
                break;
        }
    } while (choice != 7);
}

void studentMenu(const StudentManagementSystem& sms) {
    ConsoleUI::printHeader("STUDENT PORTAL");
    int id = ConsoleUI::readInt("  Student ID : ");
    std::string password = ConsoleUI::readLine("  Password   : ");

    if (sms.authenticateStudent(id, password)) {
        ConsoleUI::printSuccess("Login successful! Profile details:");
        sms.searchStudentById(id);
    } else {
        ConsoleUI::printError("Invalid ID or Password.");
    }
}

} // namespace

int main() {
    StudentManagementSystem sms;
    Admin admin("admin", "admin123"); // Demo credentials; replace before production use

    if (fs::exists(kDataFile)) {
        if (sms.loadFromFile(kDataFile)) {
            ConsoleUI::printInfo("Loaded existing data from " + std::string(kDataFile) + ".");
        } else {
            ConsoleUI::printWarning("Could not load data from " + std::string(kDataFile) + ".");
        }
    }

    int choice = 0;
    do {
        displayMainMenu();
        choice = ConsoleUI::readInt("Select an option: ");

        switch (choice) {
            case 1: {
                ConsoleUI::printHeader("ADMIN LOGIN");
                std::string username = ConsoleUI::readLine("  Username : ");
                std::string password = ConsoleUI::readLine("  Password : ");

                if (admin.authenticate(username, password)) {
                    ConsoleUI::printSuccess("Welcome, " + username + "!");
                    adminMenu(sms);
                } else {
                    ConsoleUI::printError("Invalid admin credentials.");
                }
                break;
            }
            case 2:
                studentMenu(sms);
                break;
            case 3:
                persistStudents(sms);
                ConsoleUI::printInfo("Data saved. Goodbye!");
                break;
            default:
                ConsoleUI::printWarning("Invalid choice. Please select 1-3.");
                break;
        }
    } while (choice != 3);

    return 0;
}
