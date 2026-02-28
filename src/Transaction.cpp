#include "Transaction.h"
#include <iostream>

// Deposit into checking account
void Transaction::deposit(User* user, double amount) {
    if (amount <= 0) {
        std::cout << "Invalid deposit amount\n";
        return;
    } 
    user->getChecking()->deposit(amount);
    user->addCheckingTransaction(amount);
    std::cout << "Deposit successful.\n";
}

// Withdraw from checking account
void Transaction::withdraw(User* user, double amount) {
    if (amount <= 0) {
        std::cout << "Invalid amount.\n";
        return;
    }
    if (user->getChecking()->withdraw(amount)) {
        user->addCheckingTransaction(-amount);
        std::cout << "Withdraw successful.\n";
    } else {
        std::cout << "Insufficient funds.\n";
    }
}

// Transfer from one user's checking to another
void Transaction::transfer(User* fromUser, User* toUser, double amount) {
    if (amount <= 0) {
        std::cout << "Invalid amount.\n";
        return;
    }
    if (!fromUser->getChecking()->withdraw(amount)) {
        std::cout << "Not enough funds to transfer.\n";
        return;
    }
    toUser->getChecking()->deposit(amount);

    fromUser->addCheckingTransaction(-amount);
    toUser->addCheckingTransaction(amount);

    std::cout << "Transfer successful.\n";
}

// Take credit from credit account to checking
bool Transaction::takeCredit(User* user, double amount) {
    if (amount <= 0) return false;

    double borrowed = -user->getCredit()->getBalance(); // negative balance = borrowed
    double available = user->getCredit()->getCreditLimit() - borrowed;

    if (amount > available) return false;

    if (!user->getCredit()->takeCredit(amount)) return false;

    user->getChecking()->deposit(amount);
    user->addCheckingTransaction(amount);

    return true;
}

// Repay credit from checking account
bool Transaction::repayCreditFromChecking(User* user, double amount) {
    if (amount <= 0) return false;

    double creditBal = user->getCredit()->getBalance(); // negative if borrowed
    if (creditBal >= 0) return false; // nothing to repay

    double repay = amount;
    if (repay > -creditBal)
        repay = -creditBal;

    if (!user->getChecking()->withdraw(repay)) return false;

    user->getCredit()->closeCredit(repay);
    user->addCheckingTransaction(-repay);

    return true;
}

// Repay credit from saving account
bool Transaction::repayCreditFromSaving(User* user, double amount) {
    if (amount <= 0) return false;

    double creditBal = user->getCredit()->getBalance();
    if (creditBal >= 0) return false; // nothing to repay

    double repay = amount;
    if (repay > -creditBal)
        repay = -creditBal;

    if (!user->getSaving()->withdraw(repay)) return false;

    user->getCredit()->closeCredit(repay);
    // Note: no checking transaction logged because money came from saving
    return true;
}
