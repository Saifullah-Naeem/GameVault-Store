#pragma once

#include <QDate>
#include <QString>

/**
 * @brief Validates payment cards (Luhn, expiry, CVV, cardholder name) and adds wallet funds.
 */
class BillingService
{
public:
    static bool isValidCardholderName(const QString &name);
    static bool isValidLuhn(const QString &cardNumber);
    static bool isValidExpiry(const QString &expiryMMYY, const QDate &today = QDate::currentDate(),
                              QString *reasonOut = nullptr);
    static bool isValidCvv(const QString &cvv);

    bool addFunds(int userId, double amount, const QString &cardName, const QString &cardNumber,
                  const QString &expiry, const QString &cvv, QString &messageOut);
};
