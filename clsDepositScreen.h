#pragma once
#include<iostream>
#include "clsBankClient.h"
#include "clsScreen.h"
#include "clsInputValidate.h"
class clsDepositScreen :protected clsScreen
{
    static void _PrintClient(clsBankClient Client)
    {
        cout << "\n\n_____________________ Card Client _______________\n";
        cout << "First Name         :" << Client.GetFName() << endl;
        cout << "Last Name          :" << Client.GetLName() << endl;
        cout << "Email              :" << Client.GetEmail() << endl;
        cout << "Phone              :" << Client.GetPhone() << endl;
        cout << "Account Number     :" << Client.GetAccountNumber() << endl;
        cout << "Pin Code           :" << Client.GetPinCode() << endl;
        cout << "Account Balance    :" << Client.GetAccountBalance() << endl;
        cout << "_____________________ Card Client _______________\n";
    }
    static string _ReadAccountNumber()
    {
        string AccountNumber="";
        cout<<"Please Enter Account Number: ";
        AccountNumber=clsInputValidate::ReadString();
        return AccountNumber;
    }
    public:
    static void ShowDepositScreen()
    {
        _DrawScreenHeader("\t Deposit Screen");
        string AccountNumber="";
        AccountNumber=_ReadAccountNumber();
        while(!clsBankClient::IsClientExist(AccountNumber))
        {
            cout<<"\n Account Number ["<<AccountNumber<<"]  is not found.\n ";
            AccountNumber=_ReadAccountNumber();
        }
        clsBankClient Client1=clsBankClient::Find(AccountNumber);
        _PrintClient(Client1);
        double Amount=0;
        cout<<"\n Please Enter Deposit amount? ";
        Amount=clsInputValidate::ReadIntNumber();
        char Answer='n';
        cout<<"\n Are you sure you want to perform this Transaction? (y/n)? ";
        cin>>Answer;
        if (toupper(Answer)=='Y')
        {
            Client1.Deposit(Amount);
            cout<<"\n Account Deposited Succesfuly...\n";
            cout<<"\n New Balance is: "<<Client1.GetAccountBalance()<<endl;
        }
        else
            cout<<"\n Operations was cancelled.\n";
    }
};