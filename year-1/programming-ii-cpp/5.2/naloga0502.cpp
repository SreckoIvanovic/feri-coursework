#include <iostream>
#include "Bank.h"
#include "Person.h"
#include "SavingAccount.h"
#include "ForeignAccount.h"
#include "DateTime.h"

int main() {
    // Kreiranje osobe
    Person* john = new Person("John", "Doe");
    Person* ana = new Person("Ana", "Smith");

    // Kreiranje banke
    Bank bank;

    // Kreiranje racuna
    Account* acc1 = new SavingAccount(1001, 500.0, john, 2.5);
    Account* acc2 = new SavingAccount(1002, 1000.0, john, 3.0);
    Account* acc3 = new ForeignAccount(2001, 1500.0, ana, "EUR");
    Account* acc4 = new ForeignAccount(2002, 2000.0, ana, "USD");

    // Dodavanje racuna u banku
    bank.addAccount(acc1);
    bank.addAccount(acc2);
    bank.addAccount(acc3);
    bank.addAccount(acc4);

    // Testiranje depozita i isplate
    bool depositSuccess = bank.makeDepositOnAccount(200.0, 1001);
    bool foreignDeposit = bank.makeDepositOnAccount(300.0, 2001);
    bool withdrawalSuccess = bank.makeWithdrawalOnAccount(100.0, 2002);

    // Simulacija promjene datuma (testiranje kamata)
    DateTime::setTimeZone(1);

    // Ispis stanja prije kamata
    std::cout << " Stanje prije kamata \n";
    std::cout << bank.toString() << "\n";

    // Primjena kamata
    bank.applyInterestRates();
    // Ispis stanja nakon kamata
    std::cout << " Stanje nakon kamata \n";
    std::cout << bank.toString() << "\n";

    // Testiranje zabrane podizanja novca u roku od 7 dana
    bool earlyWithdrawal = bank.makeWithdrawalOnAccount(100.0, 1002);
    std::cout << "Podizanje sa racuna 1002: " << (earlyWithdrawal ? "Uspjesno" : "Neuspjesno (nedovoljno dana)") << "\n";
    // Testiranje deviznih racuna
    std::cout << "Podizanje sa racuna 2001: "
              << (bank.makeWithdrawalOnAccount(100.0, 2001) ? "Uspjesno" : "Neuspjesno")
              << std::endl;
    // Ciscenje memorije
    delete john;
    delete ana;
    return 0;
}