#include "Admin.h"
#include <iostream>
#include <iomanip>

Admin::Admin(const std::string& login, const std::string& password)
    : adminLogin(login), adminPassword(password) {}

// Check admin login
bool Admin::loginCheck(const std::string& login, const std::string& password) const {
    return login == adminLogin && password == adminPassword;
}

// Show all users
void Admin::showAllUsers(const std::vector<User*>& users) const {
    std::cout << "\n=== All Users ===\n";
    for (auto u : users) {
        std::cout << "Name: " << u->getName() << " " << u->getSurname()
                  << ", FIN: " << u->getFIN()
                  << ", PIN: " << u->getPIN()
                  << ", Phone: " << u->getPhone()
                  << ", Card: " << u->getCardNumber()
                  << ", Credit limit: " << u->getCredit()->getCreditLimit()
                  << ", Credit balance: " << u->getCredit()->getBalance()
                  << "\n";
    }
}

// Find user by FIN
User* Admin::findUserByFIN(std::vector<User*>& users, const std::string& fin) const {
    for (auto u : users) {
        if (u->getFIN() == fin) return u;
    }
    return nullptr;
}

// Find user by card number
User* Admin::findUserByCard(std::vector<User*>& users, const std::string& cardNumber) const {
    for (auto u : users) {
        if (u->getCardNumber() == cardNumber) return u;
    }
    return nullptr;
}

// Show users with credit accounts
void Admin::showUserCreditAccounts(const std::vector<User*>& users) const {
    std::cout << "\n=== Users with Credit Accounts ===\n";
    for (auto u : users) {
        double creditBal = u->getCredit()->getBalance();
        if (creditBal != 0.0) {
            std::cout << "Name: " << u->getName() << " " << u->getSurname()
                      << ", FIN: " << u->getFIN()
                      << ", Phone: " << u->getPhone()
                      << ", Card: " << u->getCardNumber()
                      << ", Credit balance: " << u->getCredit()->getBalance()
                      << ", Credit limit: " << u->getCredit()->getCreditLimit()
                      << "\n";
        }
    }
}

// Admin changes user's credit limit
void Admin::changeUserCreditLimit(User* user, double newLimit) {
    if (!user) return;
    user->getCredit()->setCreditLimit(newLimit);
}
