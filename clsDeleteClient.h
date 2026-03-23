#pragma once
#include<iostream>
#include "clsBankClient.h"
#include "clsScreen.h"
#include "clsInputValidate.h"
class clsDeleteClient :protected clsScreen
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
    static void ShowDeleteClientScreen()
    {
        if (!CheckAccessPermission(clsUser::enPermissions::pDeleteClient))
            return;
        _DrawScreenHeader("\t Delete Client Screen");
        cout << "\n Please Enter Account Number To Delete Client: ";
        string AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\n Account Number is Not Exist, Enter another Acccount Number: ";
            AccountNumber = clsInputValidate::ReadString();
        }
        clsBankClient Client1 = clsBankClient::Find(AccountNumber);
        _PrintClient(Client1);
        char Answer='n';
        cout<<"Are You sure Delete this Client? (y/n)? ";
        cin>>Answer;
        if (toupper(Answer)=='Y')
        {
            if (Client1.Delete())
            {
                cout << "Delete Success..." << endl;
                _PrintClient(Client1);
            }
            else
            {
                cout << "Not Delete Because Object Is Not Exist..." << endl;
            }
        }
    }
};