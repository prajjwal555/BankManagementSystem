#include "CurrentAccount.h"

CurrentAccount::CurrentAccount()
    : Account()
{
}

CurrentAccount::CurrentAccount(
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

string CurrentAccount::getAccountType() const
{
    return "Current";
}