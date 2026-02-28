#include "Account.h"

// Constructor
Account::Account(AccountType type)
    : type(type), balance(0.0),
      creditLimit(10000.0),      // default personal credit limit
      maxCreditLimit(100000.0)   // absolute maximum credit limit
{
}

// Getters
double Account::getBalance() const {
    return balance;
}

AccountType Account::getType() const {
    return type;
}

//Setters
void Account::setBalance(double amount) {
    this->balance = amount;
}

// Deposit (for CHECKING & SAVING only)
void Account::deposit(double amount) {
    if (amount <= 0) {
        std::cout << "Invalid deposit amount.\n";
        return;
    }
    balance += amount;
}

// Withdraw (CHECKING & SAVING only)
bool Account::withdraw(double amount) {
    if (amount <= 0) return false;
    if (balance < amount) return false;

    balance -= amount;
    return true;
}

// CREDIT limit getter
double Account::getCreditLimit() const {
    return creditLimit;
}

// CREDIT limit setter (ADMIN ONLY)
void Account::setCreditLimit(double newLimit) {
    if (newLimit < 0) {
        std::cout << "Credit limit cannot be negative.\n";
        return;
    }
    if (newLimit > maxCreditLimit) {
        std::cout << "Credit limit exceeds maximum allowed.\n";
        return;
    }
    creditLimit = newLimit;
    if ((newLimit < maxCreditLimit) && (newLimit != creditLimit)) {
        std::cout << "Credit limit updated successfully.\n";
    }
}

// User takes credit → CREDIT balance becomes NEGATIVE
bool Account::takeCredit(double amount) {
    if (!isCredit()) return false;

    double allowed = creditLimit + balance; 
    // balance is negative, so effectively: allowed = creditLimit - |balance|

    if (amount <= 0 || amount > allowed)
        return false;

    balance -= amount; // credit becomes more negative
    return true;
}

// User closes credit → CREDIT balance becomes LESS NEGATIVE
bool Account::closeCredit(double amount) {
    if (!isCredit()) return false;

    if (amount <= 0) return false;

    balance += amount;

    if (balance > 0)
        balance = 0;

    return true;
}
