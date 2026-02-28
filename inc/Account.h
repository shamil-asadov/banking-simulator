#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <iostream>

enum class AccountType {
    CHECKING,
    SAVING,
    CREDIT
};

class Account {
private:
    AccountType type;
    double balance;

    // Only for credit accounts
    double creditLimit;      // personal limit (default 10,000)
    double maxCreditLimit;   // absolute max (100,000)

public:
    // Constructor
    Account(AccountType type);

    // Getters
    double getBalance() const;
    AccountType getType() const;

    // Setters
    void setBalance(double amount);

    // Deposit / Withdraw for checking & savings
    void deposit(double amount);
    bool withdraw(double amount);

    // CREDIT operations
    double getCreditLimit() const;
    void setCreditLimit(double newLimit); // ONLY ADMIN uses this

    bool takeCredit(double amount);  // user takes credit → checking +
    bool closeCredit(double amount); // user closes credit → checking or saving -

private:
    bool isCredit() const { return type == AccountType::CREDIT; }
};

#endif
