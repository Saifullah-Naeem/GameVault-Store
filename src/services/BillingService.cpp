#include "BillingService.h"
#include "database/DatabaseManager.h"

#include <QRegularExpression>
#include <QSqlDatabase>
#include <QSqlQuery>

bool BillingService::isValidCardholderName(const QString &name)
{
    const QString trimmed = name.trimmed();
    if (trimmed.isEmpty()) return false;
    static const QRegularExpression rx("^[a-zA-Z\\s]+$");
    return rx.match(trimmed).hasMatch();
}

bool BillingService::isValidLuhn(const QString &cardNumber)
{
    QString digits = cardNumber;
    digits.remove(' ').remove('-');
    if (digits.length() != 16) return false;

    for (const QChar &ch : digits) {
        if (!ch.isDigit()) return false;
    }
    if (digits == "0000000000000000") return false;

    int sum = 0;
    bool alternate = false;
    for (int i = digits.length() - 1; i >= 0; --i) {
        int n = digits[i].digitValue();
        if (alternate) {
            n *= 2;
            if (n > 9) n -= 9;
        }
        sum += n;
        alternate = !alternate;
    }
    return (sum % 10) == 0;
}

bool BillingService::isValidExpiry(const QString &expiryMMYY, const QDate &today, QString *reasonOut)
{
    const QStringList parts = expiryMMYY.trimmed().split('/');
    if (parts.size() != 2 || parts[0].length() != 2 || parts[1].length() != 2) {
        if (reasonOut) *reasonOut = "Format expiry as MM/YY.";
        return false;
    }

    bool okM = false, okY = false;
    const int expMonth = parts[0].toInt(&okM);
    const int expYear = parts[1].toInt(&okY);
    if (!okM || !okY || expMonth < 1 || expMonth > 12) {
        if (reasonOut) *reasonOut = "Invalid expiry month (must be 01-12).";
        return false;
    }

    const int curYear = today.year() % 100;
    const int curMonth = today.month();
    if (expYear < curYear || (expYear == curYear && expMonth < curMonth)) {
        if (reasonOut) *reasonOut = "This card has expired. Please use a valid card.";
        return false;
    }
    return true;
}

bool BillingService::isValidCvv(const QString &cvv)
{
    static const QRegularExpression rx("^\\d{3}$");
    return rx.match(cvv.trimmed()).hasMatch();
}

bool BillingService::addFunds(int userId, double amount, const QString &cardName,
                              const QString &cardNumber, const QString &expiry,
                              const QString &cvv, QString &messageOut)
{
    if (userId <= 0 || amount <= 0.0) {
        messageOut = "Invalid session or deposit amount.";
        return false;
    }
    if (!isValidCardholderName(cardName)) {
        messageOut = "Invalid cardholder name. Please use letters only.";
        return false;
    }
    if (!isValidLuhn(cardNumber)) {
        messageOut = "Invalid 16-digit card number detected (failed Luhn check).";
        return false;
    }
    QString expiryReason;
    if (!isValidExpiry(expiry, QDate::currentDate(), &expiryReason)) {
        messageOut = expiryReason;
        return false;
    }
    if (!isValidCvv(cvv)) {
        messageOut = "CVV must be 3 digits.";
        return false;
    }

    QSqlDatabase db = DatabaseManager::instance().database();
    db.transaction();

    QSqlQuery upd;
    upd.prepare("UPDATE Users SET WalletBalance = WalletBalance + :amt WHERE UserID = :uid");
    upd.bindValue(":amt", amount);
    upd.bindValue(":uid", userId);

    QSqlQuery trans;
    trans.prepare("INSERT INTO Transactions (UserID, TotalAmount, PaymentMethod) "
                  "VALUES (:uid, :amt, 'CreditCard')");
    trans.bindValue(":uid", userId);
    trans.bindValue(":amt", amount);

    if (upd.exec() && trans.exec()) {
        db.commit();
        messageOut = QString("$%1 added to your wallet!").arg(amount, 0, 'f', 2);
        return true;
    }

    db.rollback();
    messageOut = "Database failed to process payment.";
    return false;
}
