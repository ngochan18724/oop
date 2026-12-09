#include "StudentManagementSystem.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>

namespace {

std::string escapeCsvField(const std::string& field) {
    bool needsQuotes = field.find_first_of(",\"\n\r") != std::string::npos;
    if (!needsQuotes) {
        return field;
    }

    std::string escaped = "\"";
    for (char ch : field) {
        if (ch == '"') {
            escaped += "\"\"";
        } else {
            escaped += ch;
        }
    }
    escaped += '"';
    return escaped;
}

bool parseCsvLine(const std::string& line, std::vector<std::string>& fields) {
    fields.clear();
    std::string current;
    bool inQuotes = false;

    for (std::size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (inQuotes) {
            if (ch == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    current += '"';
                    ++i;
                } else {
                    inQuotes = false;
                }
            } else {
                current += ch;
            }
        } else {
            if (ch == '"') {
                inQuotes = true;
            } else if (ch == ',') {
                fields.push_back(current);
                current.clear();
            } else if (ch == '\r') {
                // Ignore CR for CRLF line endings
            } else {
                current += ch;
            }
        }
    }

    if (inQuotes) {
        return false;
    }

    fields.push_back(current);
    return true;
}

} // namespace

bool StudentManagementSystem::saveToFile(const std::string& filename) const {
    std::ofstream out(filename, std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }

    out << "id,name,age,major,password\n";
    for (const auto& student : students) {
        out << student.getId() << ','
            << escapeCsvField(student.getName()) << ','
            << student.getAge() << ','
            << escapeCsvField(student.getMajor()) << ','
            << escapeCsvField(student.getPassword()) << '\n';
    }

    return out.good();
}

bool StudentManagementSystem::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        return false;
    }

    std::vector<Student> loadedStudents;
    std::string line;
    bool isFirstLine = true;

    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }

        std::vector<std::string> fields;
        if (!parseCsvLine(line, fields)) {
            continue;
        }

        // Skip header row if present
        if (isFirstLine) {
            isFirstLine = false;
            if (fields.size() >= 5 && fields[0] == "id" && fields[1] == "name") {
                continue;
            }
        }

        if (fields.size() != 5) {
            continue;
        }

        try {
            int id = std::stoi(fields[0]);
            int age = std::stoi(fields[2]);
            loadedStudents.emplace_back(id, fields[1], age, fields[3], fields[4]);
        } catch (...) {
            // Skip malformed rows instead of crashing
            continue;
        }
    }

    students = std::move(loadedStudents);
    return true;
}