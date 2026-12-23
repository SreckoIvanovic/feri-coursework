#ifndef ACCOUNT_H
#define ACCOUNT_H

#include "Person.h"
#include "DateTime.h"

class Account {
protected:
    unsigned int number;
    double balance;
    Person* owner;

public:
    Account(unsigned int number, double balance, Person* owner);
    virtual ~Account() = default;

    unsigned int getNumber() const;
    double getBalance() const;
    Person* getOwner() const;

    virtual bool makeDeposit(double amount);
    virtual bool makeWithdrawal(double amount);
    virtual std::string toString() const;
};

#endif