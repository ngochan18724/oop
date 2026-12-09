#ifndef CONSOLEUI_H
#define CONSOLEUI_H

#include "Student.h"
#include <string>
#include <vector>

class ConsoleUI {
public:
    static void clearScreen();
    static void printHeader(const std::string& title);
    static void printInfo(const std::string& message);
    static void printSuccess(const std::string& message);
    static void printWarning(const std::string& message);
    static void printError(const std::string& message);

    static void printStudentTable(const std::vector<Student>& students);
    static void printMajorSummary(const std::vector<Student>& students);

    static int readInt(const std::string& prompt);
    static std::string readLine(const std::string& prompt);
    static bool confirm(const std::string& prompt);
    static void pause(const std::string& prompt = "Press Enter to continue...");
};

#endif
