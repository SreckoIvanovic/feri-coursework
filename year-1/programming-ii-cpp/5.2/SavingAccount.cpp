#include "SavingAccount.h"
#include <sstream>

// Konstruktor stednog računa koji inicijalizuje broj, stanje, vlasnika, kamatnu stopu i datum poslednje uplate
SavingAccount::SavingAccount(unsigned int number, double balance, Person* owner, double interestRate)
    : Account(number, balance, owner), interestRate(interestRate),
      lastDepositDate(DateTime::getCurrentTime()) {}

// Funkcija koja vraća kamatnu stopu štednog računa
double SavingAccount::getInterestRate() const { return interestRate; }

// Funkcija koja postavlja novu kamatnu stopu štednog računa
void SavingAccount::setInterestRate(double rate) { interestRate = rate; }

// Funkcija koja omogucava uplatu na štedni račun
bool SavingAccount::makeDeposit(double amount) {
    if (amount <= 0) return false; // Provera da li je iznos pozitivan
    balance += amount; // Uvećanje stanja
    lastDepositDate = DateTime::getCurrentTime(); // Ažuriranje datuma poslednje uplate
    return true;
}

// Funkcija koja omogućava isplatu sa štednog računa
bool SavingAccount::makeWithdrawal(double amount) {
    if (amount <= 0 || balance < amount) return false; // Provera da li je iznos validan
    DateTime current = DateTime::getCurrentTime(); // Ažuriranje trenutnog datuma
    if (DateTime::getDifferenceDays(lastDepositDate, current) < 7) return false; // Provera da li je prošlo najmanje 7 dana
    balance -= amount; // Oduzimanje iznosa sa računa
    return true;
}

// Funkcija koja vraća string reprezentaciju štednog računa
std::string SavingAccount::toString() const {
    std::ostringstream oss;
    oss << "SavingAccount [Number: " << number
        << ", Balance: " << balance
        << ", Interest Rate: " << interestRate << "%"
        << ", Last Deposit: " << lastDepositDate.toString() << "]";
    return oss.str();
}