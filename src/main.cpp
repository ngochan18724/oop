#include "Admin.h"
#include "Student.h"
#include "StudentManagementSystem.h"
#include <filesystem>
#include <iomanip>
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
        std::cout << "[!] Invalid number. Please enter an integer.\n";
        clearInputBuffer();
    }
}

std::string readLine(const std::string& prompt) {
    std::string line;
    std::cout << prompt;
    std::getline(std::cin, line);
    return line;
}

bool confirmAction(const std::string& prompt) {
    while (true) {
        std::string ans = readLine(prompt + " (y/n): ");
        if (ans == "y" || ans == "Y") {
            return true;
        }
        if (ans == "n" || ans == "N") {
            return false;
        }
        std::cout << "[!] Please enter 'y' or 'n'.\n";
    }
}

void printBanner(const std::string& title) {
    const std::string line(44, '=');
    std::cout << "\n" << line << "\n";
    std::cout << "  " << title << "\n";
    std::cout << line << "\n";
}

void printStudentTable(const StudentManagementSystem& sms) {
    std::cout << "\n+------+----------------------+-----+----------------------+\n"
              << "| ID   | Name                 | Age | Major                |\n"
              << "+------+----------------------+-----+----------------------+\n";
    // Nếu Student có getId(), getName(), getAge(), getMajor() thì gọi trực tiếp;
    // nếu chỉ dùng displayAllStudents() sẵn có thì giữ nguyên dòng dưới:
    sms.displayAllStudents();
    std::cout << "+------+----------------------+-----+----------------------+\n";
}

void persistStudents(const StudentManagementSystem& sms) {
    std::error_code ec;
    fs::create_directories("data", ec);
    if (!sms.saveToFile(kDataFile)) {
        std::cout << "[!] Warning: Could not save student data to " << kDataFile << ".\n";
    }
}

void displayMainMenu() {
    printBanner("STUDENT MANAGEMENT SYSTEM");
    std::cout << "  [1] Admin Login\n"
              << "  [2] Student Login\n"
              << "  [3] Exit\n"
              << "--------------------------------------------\n";
}

void adminMenu(StudentManagementSystem& sms) {
    int choice = 0;
    do {
        printBanner("ADMIN DASHBOARD");
        std::cout << "  [1] Add Student\n"
                  << "  [2] Display All Students\n"
                  << "  [3] Search Student by ID\n"
                  << "  [4] Remove Student by ID\n"
                  << "  [5] Update Student\n"
                  << "  [6] Save Data Now\n"
                  << "  [7] Logout\n"
                  << "--------------------------------------------\n";
        choice = readInt("Select an option: ");

        switch (choice) {
            case 1: {
                printBanner("ADD NEW STUDENT");
                int id = readInt("  ID       : ");
                std::string name = readLine("  Name     : ");
                int age = readInt("  Age      : ");
                std::string major = readLine("  Major    : ");
                std::string password = readLine("  Password : ");

                Student newStudent(id, name, age, major, password);
                if (sms.addStudent(newStudent)) {
                    persistStudents(sms);
                    std::cout << "[OK] Student added and saved to " << kDataFile << ".\n";
                } else {
                    std::cout << "[!] A student with ID " << id << " already exists.\n";
                }
                break;
            }
            case 2:
                printBanner("ALL STUDENTS");
                printStudentTable(sms);
                break;
            case 3: {
                printBanner("SEARCH STUDENT");
                int id = readInt("  Enter Student ID: ");
                sms.searchStudentById(id);
                break;
            }
            case 4: {
                printBanner("REMOVE STUDENT");
                int id = readInt("  Enter Student ID to remove: ");
                if (sms.findStudentById(id) == nullptr) {
                    std::cout << "[!] Student with ID " << id << " not found.\n";
                    break;
                }
                if (confirmAction("  Are you sure you want to remove this student?")) {
                    if (sms.removeStudentById(id)) {
                        persistStudents(sms);
                        std::cout << "[OK] Changes saved.\n";
                    }
                } else {
                    std::cout << "[i] Removal cancelled.\n";
                }
                break;
            }
            case 5: {
                printBanner("UPDATE STUDENT");
                int id = readInt("  Enter Student ID to update: ");
                if (sms.findStudentById(id) == nullptr) {
                    std::cout << "[!] Student with ID " << id << " not found.\n";
                    break;
                }
                std::string name = readLine("  New Name     : ");
                int age = readInt("  New Age      : ");
                std::string major = readLine("  New Major    : ");
                std::string password = readLine("  New Password : ");

                if (sms.updateStudent(id, name, age, major, password)) {
                    persistStudents(sms);
                    std::cout << "[OK] Changes saved.\n";
                }
                break;
            }
            case 6:
                persistStudents(sms);
                std::cout << "[OK] Data saved to " << kDataFile << ".\n";
                break;
            case 7:
                std::cout << "[i] Logging out from Admin...\n";
                break;
            default:
                std::cout << "[!] Invalid choice. Please select 1-7.\n";
                break;
        }
    } while (choice != 7);
}

void studentMenu(const StudentManagementSystem& sms) {
    printBanner("STUDENT PORTAL");
    int id = readInt("  Student ID : ");
    std::string password = readLine("  Password   : ");

    if (sms.authenticateStudent(id, password)) {
        std::cout << "\n[OK] Login successful! Profile details:\n";
        sms.searchStudentById(id);
    } else {
        std::cout << "[!] Invalid ID or Password.\n";
    }
}

} // namespace

int main() {
    StudentManagementSystem sms;
    Admin admin("admin", "admin123"); // Demo credentials; replace before production use

    if (fs::exists(kDataFile)) {
        if (sms.loadFromFile(kDataFile)) {
            std::cout << "[i] Loaded existing data from " << kDataFile << ".\n";
        } else {
            std::cout << "[!] Warning: Could not load data from " << kDataFile << ".\n";
        }
    }

    int choice = 0;
    do {
        displayMainMenu();
        choice = readInt("Select an option: ");

        switch (choice) {
            case 1: {
                printBanner("ADMIN LOGIN");
                std::string username = readLine("  Username : ");
                std::string password = readLine("  Password : ");

                if (admin.authenticate(username, password)) {
                    std::cout << "[OK] Welcome, " << username << "!\n";
                    adminMenu(sms);
                } else {
                    std::cout << "[!] Invalid admin credentials.\n";
                }
                break;
            }
            case 2:
                studentMenu(sms);
                break;
            case 3:
                persistStudents(sms);
                std::cout << "[i] Data saved. Goodbye!\n";
                break;
            default:
                std::cout << "[!] Invalid choice. Please select 1-3.\n";
                break;
        }
    } while (choice != 3);

    return 0;
}
