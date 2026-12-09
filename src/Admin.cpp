#include "Admin.h"

Admin::Admin(const std::string& adminUsername, const std::string& adminPassword)
    : username(adminUsername), password(adminPassword) {}

const std::string& Admin::getUsername() const {
    return username;
}

bool Admin::authenticate(const std::string& adminUsername, const std::string& adminPassword) const {
    return (username == adminUsername && password == adminPassword);
}