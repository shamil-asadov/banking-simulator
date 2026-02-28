#ifndef BANK_H
#define BANK_H

#include <vector>
#include "User.h"
#include "Admin.h"
#include "DataManager.h"

class Bank {
private:
    std::vector<User*> users;
    Admin admin;
    DataManager dataManager;

public:
    Bank();

    // Main menu
    void MainMenu();

private:
    // Menus
    void SignUpMenu();
    void SignInMenu();
    void UserMenu(User* user);
    void TransferMenu(User* user);
    void AdminMenu();

    // Helpers
    User* findUserByCard(const std::string& cardNumber);
    User* findUserByFIN(const std::string& fin);
    User* finfUserByPhone(const std::string& phone);
};

#endif
