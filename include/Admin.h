#ifndef ADMIN_H
#define ADMIN_H

#include <string>

class Admin {
private:
    std::string username;
    std::string password;

public:
    Admin(const std::string& adminUsername, const std::string& adminPassword);

    const std::string& getUsername() const;
    bool authenticate(const std::string& adminUsername, const std::string& adminPassword) const;
};

#endif