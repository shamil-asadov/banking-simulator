#include "Bank.h"
#include "Transaction.h"
#include <iostream>
#include <limits>
#include <cstring>
#include <cctype>
#include <algorithm>

bool isAllletters(const std::string& str) {
    return std::all_of(str.begin(), str.end(), [](char c) { return std::isalpha(static_cast<unsigned char>(c)); });
}

Bank::Bank() {
    dataManager.loadUsers(users);
}

// ======================= MAIN MENU =======================
void Bank::MainMenu() {
    int choice;
    while (true) {
        std::cout << "\n===== Main Menu =====\n";
        std::cout << "0 - Admin login\n";
        std::cout << "1 - Sign up\n";
        std::cout << "2 - Sign in\n";
        std::cout << "3 - Exit\n";
        std::cout << "Choose: ";
        std::cin >> choice;

        switch (choice) {
            case 0: AdminMenu(); break;
            case 1: SignUpMenu(); break;
            case 2: SignInMenu(); break;
            case 3:
                dataManager.saveUsers(users);
                return;
            default:
                std::cout << "Invalid option.\n";
                MainMenu();
        }
    }
}

// ======================= SIGN UP =======================
void Bank::SignUpMenu() {
    std::string name, surname, fin, phone;
    std::cout << "\nEnter Name(or '0' for out): ";
    std::cin >> name;
    while(true) {
        if(name=="0") {
            std::cout << "Sign up cancelled.\n";
            MainMenu();
            return;
        }
        if(isAllletters(name) == false) {
        std::cout << "Invalid name. Name should contain only letters.\n";
        std::cout << "Enter Name: ";
        std::cin >> name;
        }
        else {
            break;
        }
    }
    std::cout << "Enter Surname(or '0' for out): ";
    std::cin >> surname;
    while(true) {
        if(surname=="0") {
            std::cout << "Sign up cancelled.\n";
            MainMenu();
            return;
        }
        if(isAllletters(surname) == false) {
            std::cout << "Invalid surname. Surname should contain only letters.\n";
            std::cout << "Enter Surname(or '0' for out): ";
            std::cin >> surname;
        }
        else {
            break;
        }
    }
    std::cout << "Enter FIN(or 0 for out): ";
    std::cin >> fin;
    while((findUserByFIN(fin)) || (fin == "0")) {
        if (fin == "0") {
            std::cout << "Sign up cancelled.\n";
            MainMenu();
            return;
        }
        std::cout << "FIN already registered. Enter a different FIN: ";
        std::cin >> fin;
    }
    
    std::cout << "Enter Phone(9 digits)(or 0 for out): +994";
    std::cin >> phone;
    while((finfUserByPhone(phone)) || (phone.length() != 9) || (!std::all_of(phone.begin(), phone.end(), ::isdigit)) || (phone != "0")) {
        if (phone == "0") {
            std::cout << "Sign up cancelled.\n";
            MainMenu();
            return;
        }
        if (finfUserByPhone(phone)) {
            std::cout << "Phone number already registered. Enter a different Phone(9 digits): +994";
            std::cin >> phone;
            continue;
        }
        if (phone.length() != 9 || !std::all_of(phone.begin(), phone.end(), ::isdigit)) {
            std::cout << "Invalid phone number. Enter Phone(9 digits)(or 0 for exit): +994";
            std::cin >> phone;
            continue;

        }
        else {
            break;
        }
    }
    

    std::string card = dataManager.generateCardNumber(users);
    std::string pin = dataManager.generatePIN();

    User* newUser = new User(name, surname, fin, phone, card, pin);
    users.push_back(newUser);

    std::cout << "Sign up successful!\n";
    std::cout << "Card Number: " << card << ", PIN: " << pin << "\n";
}

// ======================= SIGN IN =======================
void Bank::SignInMenu() {
    std::string card, pin;
    std::cout << "\nEnter Card Number: ";
    std::cin >> card;
    std::cout << "Enter PIN: ";
    std::cin >> pin;

    User* user = findUserByCard(card);
    if (!user || user->getPIN() != pin) {
        std::cout << "Invalid card or PIN.\n";
        return;
    }

    UserMenu(user);
}

// ======================= FIND USER =======================
User* Bank::findUserByCard(const std::string& cardNumber) {
    for (auto u : users) {
        if (u->getCardNumber() == cardNumber) return u;
    }
    return nullptr;
}
User* Bank::findUserByFIN(const std::string& fin) {
    for (auto u : users) {
        if (u->getFIN() == fin) return u;
    }
    return nullptr;
}
User* Bank::finfUserByPhone(const std::string& phone) {
    for (auto u : users) {
        if (u->getPhone() == phone) return u;
    }
    return nullptr;
}


// ======================= USER MENU =======================
void Bank::UserMenu(User* user) {
    int choice;
    while (true) {
        std::cout << "\n===== User Menu =====\n";
        std::cout << "1 - Show accounts\n";
        std::cout << "2 - Deposit (Checking)\n";
        std::cout << "3 - Withdraw (Checking)\n";
        std::cout << "4 - Transfers\n";
        std::cout << "5 - Last 7 operations (Checking)\n";
        std::cout << "6 - Exit\n";
        std::cout << "Choose: ";
        std::cin >> choice;
        std::cout << "\n";

        switch (choice) {
            case 1: {
            std::cout << "=== Account Balances ===\n";
            std::cout << "Checking: " << user->getChecking()->getBalance() << "\n";
            std::cout << "Saving: " << user->getSaving()->getBalance() << "\n";
            std::cout << "Credit: " << user->getCredit()->getBalance() << "\n";
            break;
        }
            case 2: {
                double amount;
                std::cout << "Deposit amount: ";
                std::cin >> amount;
                Transaction::deposit(user, amount);
                break;
            }
            case 3: {
                double amount;
                std::cout << "Withdraw amount: ";
                std::cin >> amount;
                Transaction::withdraw(user, amount);
                break;
            }
            case 4:
                TransferMenu(user);
                break;
            case 5:
                user->printLast7CheckingTransactions();
                break;
            case 6:
                return;
            default:
                std::cout << "Invalid option.\n";
        }
    }
}

// ======================= TRANSFER MENU =======================
void Bank::TransferMenu(User* user) {
    int choice1;
    while (true) {
        std::cout << "\n===== Transfer Menu =====\n";
        std::cout << "1 - Transfer to another user\n";
        std::cout << "2 - Take Credit\n";
        std::cout << "3 - Repay Credit\n";
        std::cout << "4 - transfer to saving from checking account\n";
        std::cout << "5 - transfer to checking from saving account\n";
        std::cout << "6 - Back\n";
        std::cout << "Choose: ";
        std::cin >> choice1;
        std::cout << "\n";

        if (choice1 == 1) {
            std::string targetCard;
            double amount;
            std::cout << "Enter recipient card: ";
            std::cin >> targetCard;
            User* target = findUserByCard(targetCard);
            if (!target) {
                std::cout << "User not found.\n";
                continue;
            }
            std::cout << "Amount to transfer: ";
            std::cin >> amount;
            Transaction::transfer(user, target, amount);
        } else if (choice1 == 2) {
            std::cout << "=== Take Credit ===\n";
            std::cout << "Your credit limit: " << user->getCredit()->getCreditLimit() << "\n";
            double amount;
            std::cout << "Enter amount to take as credit(amount must be less then credit limit): ";
            std::cin >> amount;
            if (Transaction::takeCredit(user, amount))
                std::cout << "Credit taken successfully.\n";
            else
                std::cout << "Cannot take credit (limit exceeded).\n";
        } else if (choice1 == 3) {
            int repayChoice;
            std::cout << "Repay from: 1 - Checking, 2 - Saving: ";
            std::cin >> repayChoice;
            double amount;
            std::cout << "Enter amount to repay: ";
            std::cin >> amount;

            bool success = false;
            if (repayChoice == 1) {
                success = Transaction::repayCreditFromChecking(user, amount);
            } else if (repayChoice == 2) {
                success = Transaction::repayCreditFromSaving(user, amount);
            } else {
                std::cout << "Invalid option.\n";
                continue;
            }

            if (success)
                std::cout << "Credit repaid successfully.\n";
            else
                std::cout << "Repayment failed (insufficient funds or invalid amount).\n";
        } else if (choice1 == 4) {
            double amount;
            std::cout << "Enter amount to transfer from checking to saving: ";
            std::cin >> amount;
            if (user->getChecking()->withdraw(amount)) {
                user->getSaving()->deposit(amount);
                user->addCheckingTransaction(-amount);
                std::cout << "Transfer successful.\n";
            } else {
                std::cout << "Insufficient funds in checking account.\n";
            }
        } else if (choice1 == 5) {
            double amount;
            std::cout << "Enter amount to transfer from saving to checking: ";
            std::cin >> amount;
            if (user->getSaving()->withdraw(amount)) {
                user->getChecking()->deposit(amount);
                user->addCheckingTransaction(amount);
                std::cout << "Transfer successful.\n";
            } else {
                std::cout << "Insufficient funds in saving account.\n";
            }
        } else if (choice1 == 6) {
            return;
        } else {
            std::cout << "Invalid option.\n";
        }
    }
}


// ======================= ADMIN MENU =======================
void Bank::AdminMenu() {
    std::string login, password;
    std::cout << "\nAdmin login: ";
    std::cin >> login;
    std::cout << "Password: ";
    std::cin >> password;

    if (!admin.loginCheck(login, password)) {
        std::cout << "Incorrect admin credentials.\n";
        return;
    }

    int choice;
    while (true) {
        std::cout << "\n===== Admin Menu =====\n";
        std::cout << "1 - Show all users\n";
        std::cout << "2 - Find user by FIN\n";
        std::cout << "3 - Find user by Card Number\n";
        std::cout << "4 - Credit Menu\n";
        std::cout << "5 - Exit\n";
        std::cout << "Choose: ";
        std::cin >> choice;

        if (choice == 1) {
            admin.showAllUsers(users);
        } else if (choice == 2) {
            std::string fin;
            std::cout << "Enter FIN: ";
            std::cin >> fin;
            User* u = admin.findUserByFIN(users, fin);
            if (!u) std::cout << "No user found.\n";
            else {
                std::cout << "User found: " << u->getName() << " " << u->getSurname()
                          << ", Card: " << u->getCardNumber()
                          << ", PIN: " << u->getPIN()
                          << ", Phone: " << u->getPhone()
                          << ", Credit balance: " << u->getCredit()->getBalance()
                          << "\n";
            }
        } else if (choice == 3) {
            std::string card;
            std::cout << "Enter Card Number: ";
            std::cin >> card;
            User* u = admin.findUserByCard(users, card);
            if (!u) std::cout << "No user found.\n";
            else {
                std::cout << "User found: " << u->getName() << " " << u->getSurname()
                          << ", FIN: " << u->getFIN()
                          << ", Phone: " << u->getPhone()
                          << ", Credit balance: " << u->getCredit()->getBalance()
                          << "\n";
            }
        } else if (choice == 4) {
            std::cout << "\n=== Credit Menu ===\n";
            admin.showUserCreditAccounts(users);

            std::string fin;
            std::cout << "Enter FIN to change credit limit (or 0 to cancel): ";
            std::cin >> fin;
            if (fin == "0") continue;

            User* u = admin.findUserByFIN(users, fin);
            if (!u) {
                std::cout << "User not found.\n";
                continue;
            }

            double newLimit;
            std::cout << "Current limit: " << u->getCredit()->getCreditLimit() << "\n";
            std::cout << "Enter new limit: ";
            std::cin >> newLimit;
            admin.changeUserCreditLimit(u, newLimit);
            std::cout << "Credit limit updated.\n";
        } else if (choice == 5) {
            return;
        } else {
            std::cout << "Invalid option.\n";
        }
    }
}
