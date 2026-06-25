#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <iostream>
#include <string>

using namespace std;

class Account
{
protected:
    int accountNumber;
    string username;
    string password;
    double balance;

public:
    Account();

    Account(
        int accNo,
        string user,
        string pass,
        double bal
    );

    virtual ~Account() {}

    int getAccountNumber() const;
    string getUsername() const;
    string getPassword() const;
    double getBalance() const;

    void setBalance(double amount);

    virtual void deposit(double amount);
    virtual bool withdraw(double amount);

    virtual string getAccountType() const = 0;

    virtual void display() const;
};

#endif