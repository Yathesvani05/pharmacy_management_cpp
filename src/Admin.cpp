#include "../include/Admin.h"
#include <iostream>
#include <limits>

// ---------- Constructors ----------

// Default constructor: sets the default admin credentials
Admin::Admin() : username("admin"), password("1234") {}

// Parameterized constructor: allows custom credentials
Admin::Admin(const std::string& username, const std::string& password)
    : username(username), password(password) {}

// ---------- Getters ----------

std::string Admin::getUsername() const {
    return username;
}

// ---------- Setters ----------

void Admin::setUsername(const std::string& newUsername) {
    if (!newUsername.empty()) {
        username = newUsername;
    }
}

void Admin::setPassword(const std::string& newPassword) {
    if (!newPassword.empty()) {
        password = newPassword;
    }
}

// ---------- Authentication ----------

// Pure logic check: compares given credentials against stored ones
bool Admin::authenticate(const std::string& inputUsername, const std::string& inputPassword) const {
    return (inputUsername == username) && (inputPassword == password);
}

// Interactive console login flow with a limited number of attempts
bool Admin::login() const {
    std::string inputUsername, inputPassword;

    for (int attempt = 1; attempt <= MAX_LOGIN_ATTEMPTS; ++attempt) {
        std::cout << "\n==================================\n";
        std::cout << "         ADMIN LOGIN\n";
        std::cout << "==================================\n";
        std::cout << "Username : ";
        std::getline(std::cin, inputUsername);
        std::cout << "Password : ";
        std::getline(std::cin, inputPassword);

        if (authenticate(inputUsername, inputPassword)) {
            std::cout << "\nLogin successful. Welcome, " << username << "!\n";
            return true;
        }

        int attemptsLeft = MAX_LOGIN_ATTEMPTS - attempt;
        if (attemptsLeft > 0) {
            std::cout << "Invalid credentials. Attempts remaining: " << attemptsLeft << "\n";
        } else {
            std::cout << "\nInvalid credentials. Maximum login attempts exceeded.\n";
        }
    }

    return false;
}