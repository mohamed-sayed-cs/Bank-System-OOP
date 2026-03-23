#pragma once
#include<iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
using namespace std;
class clsAddClient : protected clsScreen
{
    static void _ReadClientInfo(clsBankClient& Client)
    {
        string FName;
        cout<<"Enter FirstName: ";
        FName=clsInputValidate::ReadString();
        Client.SetFName(FName);

        string LName;
        cout<<"Enter LName: ";
        LName=clsInputValidate::ReadString();
        Client.SetLName(LName);

        string Email;
        cout<<"Enter Email: ";
        Email=clsInputValidate::ReadString();
        Client.SetEmail(Email);

        string Phone;
        cout<<"Enter Phone: ";
        Phone=clsInputValidate::ReadString();
        Client.SetPhone(Phone);

        string PinCode;
        cout<<"Enter PinCode: ";
        PinCode=clsInputValidate::ReadString();
        Client.SetPinCode(PinCode);

        float AccountBalance;
        cout<<"Enter Account Balance: ";
        cin>>AccountBalance;
        Client.SetAccountBalance(AccountBalance);
    }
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
    static void ShowAddClientScreen()
    {
        if (!CheckAccessPermission(clsUser::enPermissions::pAddNewClient))
            return;
        clsScreen::_DrawScreenHeader("\t Add Client Screen");
        cout<<"\n Please Enter New Account Number To Add New Client: ";
        string AccountNumber=clsInputValidate::ReadString();
        while(clsBankClient::IsClientExist(AccountNumber))
        {
            cout<<"\n Account Number is alreay Exist, Enter another Acccount Number: ";
            AccountNumber=clsInputValidate::ReadString();
        }
        clsBankClient Client1=clsBankClient::GetAddNewClientObject(AccountNumber);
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
                cout<<"\n\nAccount Add Successfuly :-)\n";
                _PrintClient(Client1);
                break;
            }
            case clsBankClient::enSaveResults::svFaildIsExist:
            {
                cout<<"\n Error Account is not Save because it's Exist\n";
                break;
            }
        }
    }
};