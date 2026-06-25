#include "Bank.h"
#include <conio.h>

string inputPassword()
{
    string password = "";
    char ch;

    while((ch = _getch()) != 13)
    {
        if(ch == 8)
        {
            if(!password.empty())
            {
                password.pop_back();
                cout << "\b \b";
            }
        }
        else
        {
            password += ch;
            cout << "*";
        }
    }

    cout << endl;
    return password;
}
Bank::Bank()
{
    loadAccounts();
}

Bank::~Bank()
{
    saveAccounts();

    for(auto acc : accounts)
    {
        delete acc;
    }
}
int Bank::generateAccountNumber()
{
    if(accounts.empty())
    {
        return 1001;
    }

    return accounts.back()->getAccountNumber() + 1;
}
void Bank::loadAccounts()
{
    ifstream fin("users.txt");

    if(!fin)
    {
        return;
    }

    string line;

    while(getline(fin,line))
    {
        stringstream ss(line);

        string accNo;
        string user;
        string pass;
        string bal;
        string type;

        getline(ss,accNo,',');
        getline(ss,user,',');
        getline(ss,pass,',');
        getline(ss,bal,',');
        getline(ss,type,',');

        int accountNo = stoi(accNo);
        double balance = stod(bal);

        if(type=="Savings")
        {
            accounts.push_back(
                new SavingsAccount(
                    accountNo,
                    user,
                    pass,
                    balance
                )
            );
        }
        else
        {
            accounts.push_back(
                new CurrentAccount(
                    accountNo,
                    user,
                    pass,
                    balance
                )
            );
        }
    }

    fin.close();
}
void Bank::saveAccounts()
{
    ofstream fout("users.txt");

    for(auto acc : accounts)
    {
        fout
        << acc->getAccountNumber()
        << ","
        << acc->getUsername()
        << ","
        << acc->getPassword()
        << ","
        << acc->getBalance()
        << ","
        << acc->getAccountType()
        << endl;
    }

    fout.close();
}
void Bank::registerUser()
{
    string username;
    string password;

    double balance;

    int choice;

    cout<<"\nUsername : ";
    cin>>username;

    cout<<"Password : ";
    password = inputPassword();
    cout<<"Initial Deposit : ";
    cin>>balance;

    cout<<"\n1 Savings";
    cout<<"\n2 Current";

    cout<<"\nChoice : ";
    cin>>choice;

    int accNo = generateAccountNumber();

    Account* account;

    if(choice==1)
    {
        account =
        new SavingsAccount(
            accNo,
            username,
            password,
            balance
        );
    }
    else
    {
        account =
        new CurrentAccount(
            accNo,
            username,
            password,
            balance
        );
    }

    accounts.push_back(account);

    saveAccounts();

    cout<<"\nAccount Created Successfully";

    cout<<"\nAccount Number : "
        << accNo
        << endl;
}
Account* Bank::login()
{
    string username;
    string password;

    cout<<"\nUsername : ";
    cin>>username;

    cout<<"Password : ";
    password = inputPassword();

    for(auto acc : accounts)
    {
        if(
            acc->getUsername()==username
            &&
            acc->getPassword()==password
          )
        {
            cout<<"\nLogin Successful\n";

            return acc;
        }
    }

    cout<<"\nInvalid Credentials\n";

    return nullptr;
}
void Bank::deposit(Account* user)
{
    double amount;

    cout<<"\nAmount : ";
    cin>>amount;

    user->deposit(amount);

    saveAccounts();

    saveTransaction(
        to_string(
        user->getAccountNumber())
        +
        " Deposit "
        +
        to_string(amount)
    );

    cout<<"\nDeposit Successful\n";
}
void Bank::withdraw(Account* user)
{
    double amount;

    cout<<"\nAmount : ";
    cin>>amount;

    if(user->withdraw(amount))
    {
        saveAccounts();

        saveTransaction(
            to_string(
            user->getAccountNumber())
            +
            " Withdraw "
            +
            to_string(amount)
        );

        cout<<"\nWithdrawal Successful\n";
    }
    else
    {
        cout<<"\nInsufficient Balance\n";
    }
}
void Bank::transfer(Account* sender)
{
    int receiverAcc;

    double amount;

    cout<<"\nReceiver Account No : ";
    cin>>receiverAcc;

    cout<<"Amount : ";
    cin>>amount;

    Account* receiver = nullptr;

    for(auto acc : accounts)
    {
        if(
            acc->getAccountNumber()
            ==
            receiverAcc
          )
        {
            receiver = acc;
            break;
        }
    }

    if(receiver==nullptr)
    {
        cout<<"\nAccount Not Found\n";
        return;
    }

    if(sender->withdraw(amount))
    {
        receiver->deposit(amount);

        saveAccounts();

        saveTransaction(
        to_string(
        sender->getAccountNumber())
        +
        " Transfer "
        +
        to_string(amount)
        +
        " To "
        +
        to_string(receiverAcc)
        );

        cout<<"\nTransfer Successful\n";
    }
    else
    {
        cout<<"\nInsufficient Balance\n";
    }
}
void Bank::showBalance(Account* user)
{
    cout<<"\nCurrent Balance : "
        << user->getBalance()
        << endl;
}
void Bank::showAllAccounts()
{
    cout<<"\n========= USERS =========\n";

    for(auto acc : accounts)
    {
        acc->display();

        cout<<"Type : "
            << acc->getAccountType()
            << endl;

        cout<<"-----------------\n";
    }
}
void Bank::saveTransaction(string msg)
{
    ofstream fout(
        "transactions.txt",
        ios::app
    );

    fout<<msg<<endl;

    fout.close();
}