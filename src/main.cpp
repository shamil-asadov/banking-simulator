#include "Bank.h"
#include <iostream>

int main() {
    Bank bank;

    std::cout << "-------Welcome to the Banking Simulator!-------\n";
    std::cout << "---------------Banking_Simulator---------------\n";
    // Show the main menu (menu logic handled inside Bank class)
    bank.MainMenu();

    // Message after exiting the menu
    std::cout << "\nThank you for using the Banking Simulator!\n";
 
    return 0;
}
