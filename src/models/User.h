#pragma once

#include <QString>

/**
 * @brief Represents an authenticated user session from the `Users` table.
 */
struct User {
    int id = -1;
    QString username;
    QString role; // "User" or "Admin"
    double walletBalance = 0.0;

    bool isValid() const { return id > 0; }
    bool isAdmin() const { return role.compare("Admin", Qt::CaseInsensitive) == 0; }
};
