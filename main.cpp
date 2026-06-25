#include <iostream>
#include "Bank.h"

using namespace std;

int main()
{
    Bank bank;

    int choice;

    while(true)
    {
        cout<<"\n==========================";
        cout<<"\nBANK MANAGEMENT SYSTEM";
        cout<<"\n==========================";

        cout<<"\n1. Register";
        cout<<"\n2. Login";
        cout<<"\n3. Admin Panel";
        cout<<"\n4. Exit";

        cout<<"\n\nEnter Choice : ";
        cin>>choice;

        switch(choice)
        {
            case 1:
            {
                bank.registerUser();
                break;
            }

            case 2:
            {
                Account* currentUser =
                bank.login();

                if(currentUser==nullptr)
                {
                    break;
                }

                int userChoice;

                do
                {
                    cout<<"\n========================";
                    cout<<"\nUSER DASHBOARD";
                    cout<<"\n========================";

                    cout<<"\n1 Deposit";
                    cout<<"\n2 Withdraw";
                    cout<<"\n3 Transfer";
                    cout<<"\n4 Balance";
                    cout<<"\n5 Logout";

                    cout<<"\n\nChoice : ";
                    cin>>userChoice;

                    switch(userChoice)
                    {
                        case 1:
                            bank.deposit(currentUser);
                            break;

                        case 2:
                            bank.withdraw(currentUser);
                            break;

                        case 3:
                            bank.transfer(currentUser);
                            break;

                        case 4:
                            bank.showBalance(currentUser);
                            break;

                        case 5:
                            cout<<"\nLogged Out\n";
                            break;

                        default:
                            cout<<"\nInvalid Choice\n";
                    }

                }while(userChoice!=5);

                break;
            }

            case 3:
            {
                string adminPass;

                cout<<"\nAdmin Password : ";
                cin>>adminPass;

                if(adminPass=="admin123")
                {
                    bank.showAllAccounts();
                }
                else
                {
                    cout<<"\nWrong Password\n";
                }

                break;
            }

            case 4:
            {
                cout<<"\nThank You\n";
                return 0;
            }

            default:
            {
                cout<<"\nInvalid Choice\n";
            }
        }
    }

    return 0;
}