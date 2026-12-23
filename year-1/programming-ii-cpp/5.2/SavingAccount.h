#ifndef SAVINGACCOUNT_H
#define SAVINGACCOUNT_H

#include "Account.h"
#include "DateTime.h"

class SavingAccount : public Account {
private:
    double interestRate;
    DateTime lastDepositDate;

public:
    SavingAccount(unsigned int number, double balance, Person* owner, double interestRate);

    double getInterestRate() const;
    void setInterestRate(double rate);

    bool makeDeposit(double amount) override;
    bool makeWithdrawal(double amount) override;
    std::string toString() const override;
};

#endif