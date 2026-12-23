#include "dodatna.h"
#include <iostream>
#include <random>
#include <algorithm>
#include <ctime>


void menu() {
    std::cout << "============================" << std::endl;
    std::cout << "=========== MENU ==========" << std::endl;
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

std::string generateRandomString(int minLength, int maxLength) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> lengthDist(minLength, maxLength);
    std::uniform_int_distribution<char> charDist('a', 'z');

    int length = lengthDist(gen);
    std::string str;
    for (int i = 0; i < length; i++) {
        str += charDist(gen);
    }
    return str;
}

void fillVector(std::vector<Password>& passwords) {
    passwords.clear();
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dayDist(1, 31);
    std::uniform_int_distribution<int> monthDist(1, 12);
    std::uniform_int_distribution<int> yearDist(2020, 2025);

    for (unsigned int i = 0; i < 20; i++) {
        passwords.emplace_back(generateRandomString(5, 10), dayDist(gen), monthDist(gen), yearDist(gen));
    }
}

void printVector(const std::vector<Password>& passwords) {
    for (const auto& p : passwords) {
        std::cout << p.toString() << std::endl;
    }
}

void sortVector(std::vector<Password>& passwords) {
    std::sort(passwords.begin(), passwords.end(), [](const Password& a, const Password& b) {
        return a.getValue() < b.getValue();
    });
}

void printPasswordsContainingA(const std::vector<Password>& passwords) {
    for (const auto& p : passwords) {
        if (p.getValue().find('a') != std::string::npos) {
            std::cout << p.toString() << std::endl;
        }
    }
}

double calculateAverageLength(const std::vector<Password>& passwords) {
    int totalLength = 0;
    for (const auto& p : passwords) {
        totalLength += p.getValue().length();
    }
    return (double)totalLength / passwords.size();
}

void printLongerPasswords(const std::string& inputString, const std::vector<Password>& passwords) {
    std::cout << "Passwords longer than '" << inputString << "':" << std::endl;
    for (const auto& p : passwords) {
        if (p.getValue().length() > inputString.length()) {
            std::cout << p.toString() << std::endl;
        }
    }
}

void changePassword(std::vector<Password>& passwords, int index) {
    if (index < 0 || index >= passwords.size()) {
        std::cout << "Invalid index!" << std::endl;
        return;
    }
    time_t now = time(0);
    tm* localTime = localtime(&now);
    passwords[index].setValue(generateRandomString(5, 10));
    passwords[index].setDate(localTime->tm_mday, localTime->tm_mon + 1, localTime->tm_year + 1900);
    std::cout << "Password at index " << index << " changed!" << std::endl;
}