#ifndef SAVINGSACCOUNT_H
#define SAVINGSACCOUNT_H

#include "Account.h"

class SavingsAccount : public Account
{
public:

    SavingsAccount();

    SavingsAccount(
        int accNo,
        string user,
        string pass,
        double bal
    );

    string getAccountType() const override;
};

#endif