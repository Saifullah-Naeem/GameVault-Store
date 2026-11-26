#include "AuthService.h"

#include <QCryptographicHash>
#include <QSqlError>
#include <QSqlQuery>

QString AuthService::hashPassword(const QString &plainPassword)
{
    const QByteArray digest = QCryptographicHash::hash(plainPassword.toUtf8(), QCryptographicHash::Sha256);
    return QString::fromLatin1(digest.toHex());
}

bool AuthService::login(const QString &username, const QString &password, User &userOut, QString &errorOut)
{
    const QString trimmedUser = username.trimmed();
    if (trimmedUser.isEmpty() || password.isEmpty()) {
        errorOut = "Please enter both username and password.";
        return false;
    }

    QSqlQuery query;
    query.prepare("SELECT UserID, Username, PasswordHash, Role, WalletBalance "
                  "FROM Users WHERE Username = :u");
    query.bindValue(":u", trimmedUser);

    if (!query.exec()) {
        errorOut = "Database query failed: " + query.lastError().text();
        return false;
    }

    if (!query.next()) {
        errorOut = "Invalid username or password.";
        return false;
    }

    const QString storedHash = query.value(2).toString();
    const QString sha256Pass = hashPassword(password);

    // Support both SHA-256 hashed accounts and legacy plaintext seed accounts
    if (storedHash != sha256Pass && storedHash != password) {
        errorOut = "Invalid username or password.";
        return false;
    }

    userOut.id = query.value(0).toInt();
    userOut.username = query.value(1).toString();
    userOut.role = query.value(3).toString();
    userOut.walletBalance = query.value(4).toDouble();
    return true;
}

bool AuthService::signup(const QString &username, const QString &password, QString &errorOut)
{
    const QString trimmedUser = username.trimmed();
    if (trimmedUser.length() < 3) {
        errorOut = "Username must be at least 3 characters.";
        return false;
    }
    if (password.length() < 6) {
        errorOut = "Password must be at least 6 characters.";
        return false;
    }

    QSqlQuery checkQuery;
    checkQuery.prepare("SELECT 1 FROM Users WHERE Username = :u");
    checkQuery.bindValue(":u", trimmedUser);
    if (!checkQuery.exec()) {
        errorOut = "Database error: " + checkQuery.lastError().text();
        return false;
    }
    if (checkQuery.next()) {
        errorOut = "That username is already taken. Try logging in!";
        return false;
    }

    QSqlQuery insertQuery;
    insertQuery.prepare("INSERT INTO Users (Username, PasswordHash, Role, WalletBalance) "
                        "VALUES (:u, :p, 'User', 0.00)");
    insertQuery.bindValue(":u", trimmedUser);
    insertQuery.bindValue(":p", hashPassword(password));

    if (!insertQuery.exec()) {
        errorOut = "Could not create account: " + insertQuery.lastError().text();
        return false;
    }
    return true;
}

double AuthService::getWalletBalance(int userId)
{
    if (userId <= 0) return 0.0;
    QSqlQuery query;
    query.prepare("SELECT WalletBalance FROM Users WHERE UserID = :uid");
    query.bindValue(":uid", userId);
    if (query.exec() && query.next())
        return query.value(0).toDouble();
    return 0.0;
}
