#include "Account.h"
#include <sstream>
Account::Account(unsigned int number, double balance, Person* owner)
    : number(number), balance(balance), owner(owner) {}

unsigned int Account::getNumber() const {
    return number;
}

double Account::getBalance() const {
    return balance;
}

Person* Account::getOwner() const {
    return owner;
}

// Implementacija virtualnih metoda
bool Account::makeDeposit(double amount) {
    if (amount <= 0) return false;
    balance += amount;
    return true;
}

bool Account::makeWithdrawal(double amount) {
    if (amount <= 0 || balance < amount) return false;
    balance -= amount;
    return true;
}

std::string Account::toString() const {
    std::ostringstream oss;
    oss << "Account [Number: " << number
        << ", Balance: " << balance
        << ", Owner: " << owner->toString() << "]";
    return oss.str();
}