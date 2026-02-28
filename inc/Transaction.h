#ifndef TRANSACTION_H
#define TRANSACTION_H

#include "User.h"

class Transaction {
public:
    // Deposit into checking
    static void deposit(User* user, double amount);

    // Withdraw from checking
    static void withdraw(User* user, double amount);

    // Transfer from one user's checking to another user's checking
    static void transfer(User* fromUser, User* toUser, double amount);

    // Take credit from credit account to checking
    static bool takeCredit(User* user, double amount);

    // Repay credit from checking or saving
    static bool repayCreditFromChecking(User* user, double amount);
    static bool repayCreditFromSaving(User* user, double amount);
};

#endif
