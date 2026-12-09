cmake_minimum_required(VERSION 3.14)
project(StudentManagementSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(sms_core STATIC
    src/Admin.cpp
    src/ConsoleUI.cpp
    src/Student.cpp
    src/StudentManagementSystem.cpp
)
target_include_directories(sms_core PUBLIC include)

add_executable(student_management_system
    src/main.cpp
)
target_link_libraries(student_management_system PRIVATE sms_core)

if(MSVC)
    target_compile_options(sms_core PRIVATE /W4)
    target_compile_options(student_management_system PRIVATE /W4)
else()
    target_compile_options(sms_core PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(student_management_system PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(unit_tests
        tests/test_student_management.cpp
    )
    target_link_libraries(unit_tests PRIVATE sms_core)
    if(MSVC)
        target_compile_options(unit_tests PRIVATE /W4)
    else()
        target_compile_options(unit_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME StudentManagementTests COMMAND unit_tests)
endif()

option(ENABLE_TUI "Build interactive FTXUI terminal UI executable" OFF)

if(ENABLE_TUI)
    include(FetchContent)
    FetchContent_Declare(
        ftxui
        GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI.git
        GIT_TAG v7.0.3
    )
    FetchContent_MakeAvailable(ftxui)

    add_executable(student_management_tui
        src/tui_main.cpp
    )
    target_link_libraries(student_management_tui PRIVATE
        sms_core
        ftxui::ftxui
    )
endif()

