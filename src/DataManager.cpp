#include "DataManager.h"
#include <fstream>
#include <iostream>
#include <cstdlib>
#include <ctime>

DataManager::DataManager(const std::string& file)
    : filename(file)
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

// Load users from JSON file
void DataManager::loadUsers(std::vector<User*>& users) {
    std::ifstream inFile(filename);
    if (!inFile.is_open()) return;

    json jArray;
    inFile >> jArray;

    for (auto& jUser : jArray) {
        User* u = new User(
            jUser["name"].get<std::string>(),
            jUser["surname"].get<std::string>(),
            jUser["fin"].get<std::string>(),
            jUser["phone"].get<std::string>(),
            jUser["cardNumber"].get<std::string>(),
            jUser["pin"].get<std::string>()
        );

        u->getChecking()->setBalance(jUser["checking"].get<double>());////////////////////////
        u->getSaving()->setBalance(jUser["saving"].get<double>());////////////////////////////////

        double creditBalance = jUser["credit"].get<double>();
        if (creditBalance < 0) {
            u->getCredit()->takeCredit(-creditBalance);
        }
        

        u->getCredit()->setCreditLimit(jUser["creditLimit"].get<double>());

        users.push_back(u);
    }
}

// Save users to JSON file
void DataManager::saveUsers(const std::vector<User*>& users) {
    json jArray = json::array();

    for (auto u : users) {
        json jUser;
        jUser["name"] = u->getName();
        jUser["surname"] = u->getSurname();
        jUser["fin"] = u->getFIN();
        jUser["phone"] = u->getPhone();
        jUser["cardNumber"] = u->getCardNumber();
        jUser["pin"] = u->getPIN();

        jUser["checking"] = u->getChecking()->getBalance();
        jUser["saving"] = u->getSaving()->getBalance();
        jUser["credit"] = u->getCredit()->getBalance();
        jUser["creditLimit"] = u->getCredit()->getCreditLimit();

        jArray.push_back(jUser);
    }

    std::ofstream outFile(filename);
    if (!outFile.is_open()) {
        std::cout << "Error saving data to " << filename << "\n";
        return;
    }

    outFile << jArray.dump(4); // pretty print with 4 spaces
}

// Generate unique 8-digit card number
std::string DataManager::generateCardNumber(const std::vector<User*>& users) {
    std::string card;
    bool unique = false;

    while (!unique) {
        card.clear();
        for (int i = 0; i < 8; ++i)
            card += '0' + (std::rand() % 10);

        unique = true;
        for (auto u : users) {
            if (u->getCardNumber() == card) {
                unique = false;
                break;
            }
        }
    }

    return card;
}

// Generate random 4-digit PIN
std::string DataManager::generatePIN() {
    std::string pin;
    for (int i = 0; i < 4; ++i)
        pin += '0' + (std::rand() % 10);
    return pin;
}
