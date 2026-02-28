#ifndef USER_H
#define USER_H

#include <string>
#include <vector>
#include "Account.h"

class User {
private:
    std::string name;
    std::string surname;
    std::string fin;
    std::string phone;
    std::string cardNumber;
    std::string pin;

    Account checking;
    Account saving;
    Account credit;

    // Store last 7 checking account operations (+ or - values)
    std::vector<double> checkingTransactions;

public:

    // Constructor
    User(std::string name, std::string surname, std::string fin, std::string phone,
         std::string cardNumber, std::string pin);

    // Getters
    std::string getName() const;
    std::string getSurname() const;
    std::string getFIN() const;
    std::string getPhone() const;
    std::string getCardNumber() const;
    std::string getPIN() const;

    // Account references
    Account* getChecking();
    Account* getSaving();
    Account* getCredit();

    // Transaction history
    void addCheckingTransaction(double amount);
    void printLast7CheckingTransactions() const;
};

#endif
