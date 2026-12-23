#include "password.h"
#include <vector>

void menu() {
    std::cout << "============================" << std::endl;
    std::cout << "=========== MENU ===========" << std::endl;
    std::cout << "============================" << std::endl;
    std::cout << "1 ... GENERATE RANDOM PASSWORDS" << std::endl;
    std::cout << "2 ... PRINT PASSWORDS" << std::endl;
    std::cout << "3 ... SORT PASSWORDS" << std::endl;
    std::cout << "4 ... PRINT PASSWORDS CONTAINING 'a'" << std::endl;
    std::cout << "5 ... CALCULATE AVERAGE PASSWORD LENGTH" << std::endl;
    std::cout << "6 ... PRINT PASSWORDS LONGER THAN INPUT" << std::endl;
    std::cout << "7 ... CHANGE i PASSWORD" << std::endl;
    std::cout << "0 ... EXIT" << std::endl;
    std::cout << "============================" << std::endl;
    std::cout << "Select: ";
}

int main() {
    std::vector<Password> passwords;
    bool running = true;
    int selection, index;
    std::string inputString;

    do {
        menu();
        std::cin >> selection;

        switch (selection) {
            case 1:
                fillVector(passwords);
            std::cout << "Passwords generated!" << std::endl;
            break;
            case 2:
                printVector(passwords);
            break;
            case 3:
                sortVector(passwords);
            std::cout << "Passwords sorted!" << std::endl;
            break;
            case 4:
                printPasswordsContainingA(passwords);
            break;
            case 5:
                std::cout << "Average password length: " << calculateAverageLength(passwords) << std::endl;
            break;
            case 6:
                std::cout << "Enter a string: ";
            std::cin >> inputString;
            printLongerPasswords(inputString, passwords);
            break;
            case 7:
                std::cout << "Enter index of password to change: ";
            std::cin >> index;
            changePassword(passwords, index);
            break;
            case 0:
                running = false;
            break;
            default:
                std::cout << "Wrong selection!" << std::endl;
            break;
        }
        std::cout << std::endl;
    } while (running);

    return 0;
}
