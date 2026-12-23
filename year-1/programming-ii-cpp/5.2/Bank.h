#ifndef BANK_H
#define BANK_H

#include <vector>
#include "Account.h"

// Klasa koja predstavlja banku, upravlja bankovnim nalozima
class Bank {
private:
    std::vector<Account*> accounts; // Lista svih bankovnih naloga

public:
    // Konstruktor banke
    Bank();

    // Destruktor koji oslobađa memoriju zauzetu od strane naloga
    virtual ~Bank();

    // Funkcija za dodavanje novog bankovnog naloga u banku
    void addAccount(Account* account);

    // Funkcija koja vraća sve naloge koji pripadaju određenoj osobi
    std::vector<Account*> getAccounts(Person* person) const;

    // Funkcija koja vrši uplatu na određeni bankovni nalog
    bool makeDepositOnAccount(double amount, unsigned int accountNumber);

    // Funkcija koja vrši isplatu sa određenog bankovnog naloga
    bool makeWithdrawalOnAccount(double amount, unsigned int accountNumber);

    // Funkcija koja primenjuje kamatne stope na štedne račune
    void applyInterestRates();

    // Funkcija koja vraća string reprezentaciju svih naloga u banci
    std::string toString() const;
};

#endif