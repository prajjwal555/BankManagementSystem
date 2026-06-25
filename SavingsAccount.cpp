#include "SavingsAccount.h"

SavingsAccount::SavingsAccount()
    : Account()
{
}

SavingsAccount::SavingsAccount(
    int accNo,
    string user,
    string pass,
    double bal
)
    : Account(
        accNo,
        user,
        pass,
        bal
      )
{
}

string SavingsAccount::getAccountType() const
{
    return "Savings";
}
