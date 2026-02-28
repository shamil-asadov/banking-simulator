#ifndef ADMIN_H
#define ADMIN_H

#include <string>
#include <vector>
#include "User.h"

class Admin {
private:
    std::string adminLogin;
    std::string adminPassword;

public:
    Admin(const std::string& login = "admin", const std::string& password = "1234");

    bool loginCheck(const std::string& login, const std::string& password) const;

    // Admin operations
    void showAllUsers(const std::vector<User*>& users) const;
    User* findUserByFIN(std::vector<User*>& users, const std::string& fin) const;
    User* findUserByCard(std::vector<User*>& users, const std::string& cardNumber) const;

    // Credit account management
    void showUserCreditAccounts(const std::vector<User*>& users) const;
    void changeUserCreditLimit(User* user, double newLimit);
};

#endif
