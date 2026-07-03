#ifndef ADMIN_H
#define ADMIN_H

#include <string>

/**
 * @class Admin
 * @brief Handles administrator authentication for the Pharmacy Management System.
 *
 * Encapsulates the default credentials and provides a login mechanism
 * with a limited number of attempts. Designed so credentials could later
 * be swapped for a file-based or hashed credential store without changing
 * the public interface.
 */
class Admin {
private:
    std::string username;
    std::string password;

    static const int MAX_LOGIN_ATTEMPTS = 3;

public:
    // ---------- Constructor ----------
    Admin();
    Admin(const std::string& username, const std::string& password);

    // ---------- Getters ----------
    std::string getUsername() const;

    // ---------- Setters ----------
    void setUsername(const std::string& newUsername);
    void setPassword(const std::string& newPassword);

    // ---------- Authentication ----------
    bool authenticate(const std::string& inputUsername, const std::string& inputPassword) const;
    bool login() const; // Handles interactive console login with limited attempts
};

#endif // ADMIN_H