#pragma once
#include<iostream>
#include "clsBankClient.h"
#include "clsScreen.h"
#include "clsInputValidate.h"
class clsUpdateClient :protected clsScreen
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
    static void _ReadClientInfo(clsBankClient& Client)
    {
        string FName;
        cout<<"Enter FirstName: ";
        FName=clsInputValidate::ReadString();;
        Client.SetFName(FName);

        string LName;
        cout<<"Enter LName: ";
        LName=clsInputValidate::ReadString();;
        Client.SetLName(LName);

        string Email;
        cout<<"Enter Email: ";
        Email=clsInputValidate::ReadString();;
        Client.SetEmail(Email);

        string Phone;
        cout<<"Enter Phone: ";
        Phone=clsInputValidate::ReadString();;
        Client.SetPhone(Phone);

        string PinCode;
        cout<<"Enter PinCode: ";
        PinCode=clsInputValidate::ReadString();;
        Client.SetPinCode(PinCode);

        float AccountBalance;
        cout<<"Enter Account Balance: ";
        cin>>AccountBalance;
        Client.SetAccountBalance(AccountBalance);
    }
    public:
    static void ShowUpdateClient()
    {
        if (!CheckAccessPermission(clsUser::enPermissions::pUpdateClient))
            return;
        _DrawScreenHeader("\t Update Client Screen.");
        string AccountNumber="";
        cout<<"Please Enter Account Number: ";
        AccountNumber=clsInputValidate::ReadString();
        while(!clsBankClient::IsClientExist(AccountNumber))
        {
            cout<<"Account Number is Not Found, Enter another Account Number: ";
            AccountNumber=clsInputValidate::ReadString();
        }
        clsBankClient Client1=clsBankClient::Find(AccountNumber);
        _PrintClient(Client1);
        cout<<"\n\nUpdate Client Info\n";
        _ReadClientInfo(Client1);

        clsBankClient::enSaveResults SaveResult=Client1.Save();
        switch(SaveResult)
        {
            case clsBankClient::enSaveResults::svFaildEmptyObject:
            {
                cout<<"\n Error Account is not Save because it's Empty\n";
                break;
            }
            case clsBankClient::enSaveResults::svSucceded:
            {
                cout<<"\n\nAccount Update Successfuly :-)\n";
                _PrintClient(Client1);
                break;
            }
        }
    }
};