#ifndef FOREIGNACCOUNT_H
#define FOREIGNACCOUNT_H

#include "Account.h"
#include <string>

class ForeignAccount : public Account {
private:
    std::string currency;

public:
    ForeignAccount(unsigned int number, double balance, Person* owner, const std::string& currency);

    std::string getCurrency() const;
    void setCurrency(const std::string& currency);

    bool makeDeposit(double amount) override;
    bool makeWithdrawal(double amount) override;
    std::string toString() const override;
};

#endif