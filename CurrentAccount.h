#ifndef CURRENTACCOUNT_H
#define CURRENTACCOUNT_H

#include "Account.h"

class CurrentAccount : public Account
{
public:

    CurrentAccount();

    CurrentAccount(
        int accNo,
        string user,
        string pass,
        double bal
    );

    string getAccountType() const override;
};

#endif
