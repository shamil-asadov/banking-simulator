#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include <vector>
#include <string>
#include "User.h"
#include "nlohmann/json.hpp"

using json = nlohmann::json;

class DataManager {
private:
    std::string filename;

public:
    DataManager(const std::string& file = "users.json");

    // Load users from JSON
    void loadUsers(std::vector<User*>& users);

    // Save users to JSON
    void saveUsers(const std::vector<User*>& users);

    // Generate unique 8-digit card number
    std::string generateCardNumber(const std::vector<User*>& users);

    // Generate random 4-digit PIN
    std::string generatePIN();
};

#endif
