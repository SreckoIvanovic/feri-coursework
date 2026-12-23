#include "ForeignAccount.h"
#include <sstream>

// Konstruktor koji inicijalizuje devizni račun
ForeignAccount::ForeignAccount(unsigned int number, double balance, 
                             Person* owner, const std::string& currency)
    : Account(number, balance, owner), currency(currency) {}

// Vraća valutu računa
std::string ForeignAccount::getCurrency() const {
    return currency;
}

// Postavlja novu valutu računa
void ForeignAccount::setCurrency(const std::string& currency) {
    this->currency = currency;
}

// Implementacija uplate na devizni račun
bool ForeignAccount::makeDeposit(double amount) {
    if (amount <= 0) return false;
    balance += amount;
    return true;
}

// Implementacija isplate sa deviznog računa
bool ForeignAccount::makeWithdrawal(double amount) {
    if (amount <= 0 || balance < amount) return false;
    balance -= amount;
    return true;
}

// Vraća string reprezentaciju deviznog računa
std::string ForeignAccount::toString() const {
    std::ostringstream oss;
    oss << "ForeignAccount [Number: " << number
        << ", Balance: " << balance << " " << currency
        << ", Owner: " << owner->toString() << "]";
    return oss.str();
}