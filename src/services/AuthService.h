#pragma once

#include "models/User.h"
#include <QString>

/**
 * @brief Handles user authentication, registration, and wallet queries.
 */
class AuthService
{
public:
    static QString hashPassword(const QString &plainPassword);

    bool login(const QString &username, const QString &password, User &userOut, QString &errorOut);
    bool signup(const QString &username, const QString &password, QString &errorOut);
    double getWalletBalance(int userId);
};
