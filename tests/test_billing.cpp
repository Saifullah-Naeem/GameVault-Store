#include "services/AuthService.h"
#include "services/BillingService.h"

#include <QCoreApplication>
#include <QDate>
#include <cassert>
#include <iostream>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    // 1. Cardholder name validation
    assert(BillingService::isValidCardholderName("Saifullah Naeem"));
    assert(!BillingService::isValidCardholderName(""));
    assert(!BillingService::isValidCardholderName("John123"));

    // 2. Luhn validation (4111... is valid, 4111...2 is invalid)
    assert(BillingService::isValidLuhn("4111111111111111"));
    assert(!BillingService::isValidLuhn("4111111111111112"));
    assert(!BillingService::isValidLuhn("0000000000000000"));
    assert(!BillingService::isValidLuhn("1234"));

    // 3. Expiry validation relative to fixed reference date (2026-11-27)
    const QDate refDate(2026, 11, 27);
    assert(BillingService::isValidExpiry("12/26", refDate));
    assert(BillingService::isValidExpiry("01/29", refDate));
    assert(!BillingService::isValidExpiry("10/26", refDate));
    assert(!BillingService::isValidExpiry("13/28", refDate));
    assert(!BillingService::isValidExpiry("bad", refDate));

    // 4. CVV validation
    assert(BillingService::isValidCvv("123"));
    assert(!BillingService::isValidCvv("12"));
    assert(!BillingService::isValidCvv("12a"));

    // 5. SHA-256 deterministic password hashing
    const QString h1 = AuthService::hashPassword("secret123");
    const QString h2 = AuthService::hashPassword("secret123");
    assert(h1 == h2);
    assert(h1.length() == 64);
    assert(h1 != "secret123");

    std::cout << "All GameVault Store validation & auth unit tests passed!" << std::endl;
    return 0;
}
