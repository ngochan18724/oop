#include "ConsoleUI.h"
#include <iostream>
#include <limits>

namespace {

// ANSI color codes (supported by modern terminals & GitHub Actions logs)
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

} // namespace

void ConsoleUI::clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::cout << "\033[2J\033[H";
#endif
}

void ConsoleUI::printHeader(const std::string& title) {
    const std::string border(48, '=');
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
