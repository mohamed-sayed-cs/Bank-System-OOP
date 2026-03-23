#pragma once
#include<iostream>
#include "clsBankClient.h"
#include "clsScreen.h"
#include "clsInputValidate.h"
class clsFindClient :protected clsScreen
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
public:
    static void ShowFindClientScreen()
    {
        if (!CheckAccessPermission(clsUser::enPermissions::pFindClient))
            return;
        _DrawScreenHeader("\t Find Client Screen");
        string AccountNumber="";
        cout<<"\n Please Enter Account Number To Find Client: ";
        AccountNumber=clsInputValidate::ReadString();
        while(!clsBankClient::IsClientExist(AccountNumber))
        {
            cout<<"\n Account Number is Not Found, Choose another one: ";
            AccountNumber=clsInputValidate::ReadString();
        }
        clsBankClient Client1=clsBankClient::Find(AccountNumber);
        if(!Client1.IsEmpty())
            cout<<"\n Client Found :-)\n";
        else
            cout<<"\n Client was not Found :-(\n";
        _PrintClient(Client1);
    }
};