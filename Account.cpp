#include "Account.h"

Account::Account()
{
    accountNumber = 0;
    username = "";
    password = "";
    balance = 0;
}

Account::Account(
    int accNo,
    string user,
    string pass,
    double bal
)
{
    accountNumber = accNo;
    username = user;
    password = pass;
    balance = bal;
}

int Account::getAccountNumber() const
{
    return accountNumber;
}

string Account::getUsername() const
{
    return username;
}

string Account::getPassword() const
{
    return password;
}

double Account::getBalance() const
{
    return balance;
}

void Account::setBalance(double amount)
{
    balance = amount;
}

void Account::deposit(double amount)
{
    balance += amount;
}

bool Account::withdraw(double amount)
{
    if(amount > balance)
    {
        return false;
    }

    balance -= amount;
    return true;
}

void Account::display() const
{
    cout << "\nAccount Number : "
         << accountNumber;

    cout << "\nUsername       : "
         << username;

    cout << "\nBalance        : "
         << balance << endl;
}