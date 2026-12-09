#include "ConsoleUI.h"
#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>

namespace {

constexpr const char* kReset  = "\033[0m";
constexpr const char* kBold   = "\033[1m";
constexpr const char* kCyan   = "\033[36m";
constexpr const char* kGreen  = "\033[32m";
constexpr const char* kYellow = "\033[33m";
constexpr const char* kRed    = "\033[31m";

void clearInputStream() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

std::string padRight(const std::string& text, std::size_t width) {
    if (text.size() >= width) {
        return text.substr(0, width);
    }
    return text + std::string(width - text.size(), ' ');
}

} // namespace

void ConsoleUI::clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::cout << "\033[2J\033[H";
#endif
}

void ConsoleUI::printHeader(const std::string& title) {
    const std::string border(52, '=');
    std::cout << "\n" << kCyan << kBold << border << "\n"
              << "  " << title << "\n"
              << border << kReset << "\n";
}

void ConsoleUI::printInfo(const std::string& message) {
    std::cout << kCyan << "[i] " << message << kReset << "\n";
}

void ConsoleUI::printSuccess(const std::string& message) {
    std::cout << kGreen << "[OK] " << message << kReset << "\n";
}

void ConsoleUI::printWarning(const std::string& message) {
    std::cout << kYellow << "[!] " << message << kReset << "\n";
}

void ConsoleUI::printError(const std::string& message) {
    std::cout << kRed << "[X] " << message << kReset << "\n";
}

void ConsoleUI::printStudentTable(const std::vector<Student>& students) {
    if (students.empty()) {
        printInfo("No students found in the system.");
        return;
    }

    std::size_t idWidth = 4;
    std::size_t nameWidth = 4;
    std::size_t ageWidth = 3;
    std::size_t majorWidth = 5;

    for (const auto& s : students) {
        idWidth = std::max(idWidth, std::to_string(s.getId()).size());
        nameWidth = std::max(nameWidth, s.getName().size());
        ageWidth = std::max(ageWidth, std::to_string(s.getAge()).size());
        majorWidth = std::max(majorWidth, s.getMajor().size());
    }

    auto printBorder = [&](const std::string& left, const std::string& mid,
                           const std::string& right, const std::string& fill) {
        std::cout << left
                  << std::string(idWidth + 2, *fill.c_str())
                  << mid
                  << std::string(nameWidth + 2, *fill.c_str())
                  << mid
                  << std::string(ageWidth + 2, *fill.c_str())
                  << mid
                  << std::string(majorWidth + 2, *fill.c_str())
                  << right << "\n";
    };

    // Dùng nét ASCII sạch sẽ để hiển thị chuẩn mọi terminal & log CI
    printBorder("+", "+", "+", "-");
    std::cout << "| " << padRight("ID", idWidth)
              << " | " << padRight("Name", nameWidth)
              << " | " << padRight("Age", ageWidth)
              << " | " << padRight("Major", majorWidth) << " |\n";
    printBorder("+", "+", "+", "-");

    for (const auto& s : students) {
        std::cout << "| " << padRight(std::to_string(s.getId()), idWidth)
                  << " | " << padRight(s.getName(), nameWidth)
                  << " | " << padRight(std::to_string(s.getAge()), ageWidth)
                  << " | " << padRight(s.getMajor(), majorWidth) << " |\n";
    }
    printBorder("+", "+", "+", "-");
}

void ConsoleUI::printMajorSummary(const std::vector<Student>& students) {
    if (students.empty()) {
        return;
    }

    std::map<std::string, int> counts;
    for (const auto& s : students) {
        counts[s.getMajor()]++;
    }

    std::cout << kBold << "Major Summary (Total: " << students.size() << "): " << kReset;
    bool first = true;
    for (const auto& [major, cnt] : counts) {
        if (!first) {
            std::cout << " | ";
        }
        std::cout << major << ": " << cnt;
        first = false;
    }
    std::cout << "\n";
}

int ConsoleUI::readInt(const std::string& prompt) {
    int value = 0;
    while (true) {
        std::cout << kBold << prompt << kReset;
        if (std::cin >> value) {
            clearInputStream();
            return value;
        }
        printError("Invalid input. Please enter a valid integer.");
        clearInputStream();
    }
}

std::string ConsoleUI::readLine(const std::string& prompt) {
    std::string line;
    std::cout << kBold << prompt << kReset;
    std::getline(std::cin, line);
    return line;
}

bool ConsoleUI::confirm(const std::string& prompt) {
    while (true) {
        std::string ans = readLine(prompt + " [y/n]: ");
        if (ans == "y" || ans == "Y") {
            return true;
        }
        if (ans == "n" || ans == "N") {
            return false;
        }
        printWarning("Please type 'y' or 'n'.");
    }
}

void ConsoleUI::pause(const std::string& prompt) {
    std::cout << "\n" << kYellow << prompt << kReset;
    std::string dummy;
    std::getline(std::cin, dummy);
}
