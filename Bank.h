#ifndef BANK_H
#define BANK_H

#include <vector>
#include <fstream>
#include <sstream>

#include "SavingsAccount.h"
#include "CurrentAccount.h"

class Bank
{
private:

    vector<Account*> accounts;

    int generateAccountNumber();

public:

    Bank();

    ~Bank();

    void loadAccounts();

    void saveAccounts();

    void registerUser();

    Account* login();

    void deposit(Account* user);

    void withdraw(Account* user);

    void transfer(Account* sender);

    void showBalance(Account* user);

    void showAllAccounts();

    void saveTransaction(string msg);
};

#endif
