#include "Admin.h"
#include "Student.h"
#include "StudentManagementSystem.h"
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <string>
#include <vector>

using namespace ftxui;

int main() {
    StudentManagementSystem sms;
    sms.addStudent(Student(101, "Nguyen Van A", 20, "Electronics", "1234"));
    sms.addStudent(Student(102, "Tran Thi B", 21, "Robotics", "5678"));

    int selected_tab = 0;
    std::vector<std::string> tab_entries = {
        "Student List",
        "Add Student",
        "Exit",
    };

    std::string id_input;
    std::string name_input;
    std::string age_input;
    std::string major_input;
    std::string status_msg = "Use arrow keys to navigate, Enter to select.";

    auto menu_tabs = Menu(&tab_entries, &selected_tab);
    auto input_id = Input(&id_input, "ID (e.g. 103)");
    auto input_name = Input(&name_input, "Full Name");
    auto input_age = Input(&age_input, "Age");
    auto input_major = Input(&major_input, "Major");

    auto screen = ScreenInteractive::TerminalOutput();

    auto add_btn = Button("Save Student", [&] {
        try {
            int id = std::stoi(id_input);
            int age = std::stoi(age_input);
            if (name_input.empty() || major_input.empty()) {
                status_msg = "Name and Major must not be empty.";
                return;
            }
            if (sms.addStudent(Student(id, name_input, age, major_input, "default123"))) {
                status_msg = "Added student ID " + std::to_string(id) + " successfully.";
                id_input.clear();
                name_input.clear();
                age_input.clear();
                major_input.clear();
            } else {
                status_msg = "Student ID already exists.";
            }
        } catch (...) {
            status_msg = "Invalid ID or Age (must be integers).";
        }
    });

    auto exit_btn = Button("Quit App", [&] { screen.Exit(); });

    auto form_container = Container::Vertical({
        input_id,
        input_name,
        input_age,
        input_major,
        add_btn,
        exit_btn,
    });

    auto root_container = Container::Horizontal({
        menu_tabs,
        form_container,
    });

    auto renderer = Renderer(root_container, [&] {
        Elements rows = {
            hbox({
                text("ID") | bold | size(WIDTH, EQUAL, 8),
                separator(),
                text("Name") | bold | size(WIDTH, EQUAL, 24),
                separator(),
                text("Age") | bold | size(WIDTH, EQUAL, 6),
                separator(),
                text("Major") | bold | flex,
            }),
            separator(),
        };

        // Nếu StudentManagementSystem có getAllStudents(), duyệt từng sinh viên để render
        rows.push_back(text("Total students in memory: " + std::to_string(sms.getStudentCount())) | dim);

        Element right_panel;
        if (selected_tab == 0) {
            right_panel = vbox(std::move(rows)) | border;
        } else if (selected_tab == 1) {
            right_panel = vbox({
                text("Add New Student") | bold,
                separator(),
                hbox({text("ID   : ") | size(WIDTH, EQUAL, 8), input_id->Render()}),
                hbox({text("Name : ") | size(WIDTH, EQUAL, 8), input_name->Render()}),
                hbox({text("Age  : ") | size(WIDTH, EQUAL, 8), input_age->Render()}),
                hbox({text("Major: ") | size(WIDTH, EQUAL, 8), input_major->Render()}),
                separator(),
                hbox({add_btn->Render(), text("  "), exit_btn->Render()}),
            }) | border;
        } else {
            right_panel = vbox({
                text("Exit Student Management System") | bold,
                separator(),
                exit_btn->Render(),
            }) | border;
        }

        return vbox({
            text("STUDENT MANAGEMENT SYSTEM - TUI") | bold | center,
            separator(),
            hbox({
                menu_tabs->Render() | border | size(WIDTH, EQUAL, 20),
                right_panel | flex,
            }) | flex,
            separator(),
            text(status_msg) | color(Color::Cyan),
        }) | border;
    });

    screen.Loop(renderer);
    return 0;
}
