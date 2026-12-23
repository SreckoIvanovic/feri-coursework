#include "Bank.h"
#include "SavingAccount.h"
#include <algorithm>
#include <sstream>

Bank::Bank() {} // Konstruktor banke, ne inicijalizuje nista

Bank::~Bank() {
    // Oslobadjanje memorije za sve naloge
    for (auto acc : accounts) delete acc;
}

void Bank::addAccount(Account* account) {
    // Dodavanje novog naloga u banku
    accounts.push_back(account);
}

std::vector<Account*> Bank::getAccounts(Person* person) const {
    std::vector<Account*> result;
    // Pretraga svih naloga banke i dodavanje onih koji pripadaju zadatoj osobi
    for (auto acc : accounts) {
        if (acc->getOwner() == person) result.push_back(acc);
    }
    return result;
}

bool Bank::makeDepositOnAccount(double amount, unsigned int accountNumber) {
    // Pretraga naloga po broju i obavljanje uplate
    for (auto acc : accounts) {
        if (acc->getNumber() == accountNumber) return acc->makeDeposit(amount);
    }
    return false; // Ako nalog nije pronadjen, vrati false
}

bool Bank::makeWithdrawalOnAccount(double amount, unsigned int accountNumber) {
    // Pretraga naloga po broju i obavljanje isplate
    for (auto acc : accounts) {
        if (acc->getNumber() == accountNumber) return acc->makeWithdrawal(amount);
    }
    return false; // Ako nalog nije pronadjen, vrati false
}

void Bank::applyInterestRates() {
    DateTime current = DateTime::getCurrentTime();
    // Ako treba da se primene kamate na stedne naloge
    if (current.getDay() != 1) return;

    for (auto acc : accounts) {
        // Proverava da li je nalog stedni, ako jeste, primenjuje kamate
        if (auto savingAcc = dynamic_cast<SavingAccount*>(acc)) {
            double interest = savingAcc->getBalance() * (savingAcc->getInterestRate() / 100);
            savingAcc->makeDeposit(interest);
        }
    }
}

std::string Bank::toString() const {
    std::ostringstream oss;
    oss << "Bank Accounts:\n";
    // Ispis svih naloga u banci
    for (auto acc : accounts) oss << acc->toString() << "\n";
    return oss.str();
}