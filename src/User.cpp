#include "User.h"
#include <iostream>

User::User(std::string name, std::string surname, std::string fin, std::string phone,
           std::string cardNumber, std::string pin)
    : name(name), surname(surname), fin(fin), phone(phone),
      cardNumber(cardNumber), pin(pin),
      checking(AccountType::CHECKING),
      saving(AccountType::SAVING),
      credit(AccountType::CREDIT)
{
}

// Getters
std::string User::getName() const { return name; }
std::string User::getSurname() const { return surname; }
std::string User::getFIN() const { return fin; }
std::string User::getPhone() const { return phone; }
std::string User::getCardNumber() const { return cardNumber; }
std::string User::getPIN() const { return pin; }

// Account pointers
Account* User::getChecking() { return &checking; }
Account* User::getSaving() { return &saving; }
Account* User::getCredit() { return &credit; }

// Store last 7 operations for checking
void User::addCheckingTransaction(double amount) {
    if (checkingTransactions.size() == 7)
        checkingTransactions.erase(checkingTransactions.begin());

    checkingTransactions.push_back(amount);
}

// Display last 7 checking transactions
void User::printLast7CheckingTransactions() const {
    if (checkingTransactions.empty()) {
        std::cout << "No checking account operations yet.\n";
        return;
    }

    std::cout << "\n===== Last 7 Checking Account Operations =====\n";
    for (double amount : checkingTransactions) {
        if (amount >= 0)
            std::cout << "+";
        std::cout << amount << "\n";
    }
    std::cout << "==============================================\n";
}
