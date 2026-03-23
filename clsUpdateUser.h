#pragma once
#include<iostream>
#include "clsUser.h"
#include "clsScreen.h"
#include "clsInputValidate.h"
class clsUpdateCUser :protected clsScreen
{
    static void _PrintUserCard(clsUser User)
    {
        cout << "\n\n_____________________ Card User _______________\n";
        cout << "First Name         :" << User.GetFName() << endl;
        cout << "Last Name          :" << User.GetLName() << endl;
        cout << "Email              :" << User.GetEmail() << endl;
        cout << "Phone              :" << User.GetPhone() << endl;
        cout << "UserName           :" << User.GetUserName() << endl;
        cout << "Password           :" << User.GetPassword() << endl;
        cout << "Permissions        :" << User.GetPermission() << endl;
        cout << "_____________________ Card User _______________\n";
    }
    static int _ReadUserPermissions()
    {
        int Permission=0;
        char Answer='n';
        cout<<"Do You want to give full access? y/n? ";
        cin>>Answer;
        if (tolower(Answer)=='y')
            return -1;
        
        cout<<"\n Do you want to give access to: \n";

        cout<<"\n Show List Client? y/n? ";
        cin>>Answer;
        if (tolower(Answer)=='y')
            Permission+=clsUser::enPermissions::pListClient;

        cout<<"\n Add New Client? y/n? ";
        cin>>Answer;
        if (tolower(Answer)=='y')
            Permission+=clsUser::enPermissions::pAddNewClient;

        cout<<"\n Delete Client? y/n? ";
        cin>>Answer;
        if (tolower(Answer)=='y')
            Permission+=clsUser::enPermissions::pDeleteClient;

        cout<<"\n Update Client? y/n? ";
        cin>>Answer;
        if (tolower(Answer)=='y')
            Permission+=clsUser::enPermissions::pUpdateClient;

        cout<<"\n Transactions Client? y/n? ";
        cin>>Answer;
        if (tolower(Answer)=='y')
            Permission+=clsUser::enPermissions::pTransaction;

        cout<<"\n Mange Users? y/n? ";
        cin>>Answer;
        if (tolower(Answer)=='y')
            Permission+=clsUser::enPermissions::pMangesUsers;

        cout<<"\n Find Client? y/n? ";
        cin>>Answer;
        if (tolower(Answer)=='y')
            Permission+=clsUser::enPermissions::pFindClient;
        
        return Permission;
    }
    static void _ReadUserInfo(clsUser& User)
    {
        cout<<"Enter FirstName: ";
        User.SetFName(clsInputValidate::ReadString());

        cout<<"Enter LName: ";
        User.SetLName(clsInputValidate::ReadString());

        cout<<"Enter Email: ";
        User.SetEmail(clsInputValidate::ReadString());

        cout<<"Enter Phone: ";
        User.SetPhone(clsInputValidate::ReadString());

        cout<<"Enter Password: ";
        User.SetPassword(clsInputValidate::ReadString());

        cout<<"\n Enter Permission: \n";
        User.SetPermission(_ReadUserPermissions());
    }
    public:
    static void ShowUpdateUserScreen()
    {
        _DrawScreenHeader("\t Update User Screen.");
        string UserName="";
        cout<<"Please Enter UserName: ";
        UserName=clsInputValidate::ReadString();
        while(!clsUser::IsUserExist(UserName))
        {
            cout<<"UserName is Not Found, Enter another Account Number: ";
            UserName=clsInputValidate::ReadString();
        }
        clsUser User1=clsUser::Find(UserName);
        _PrintUserCard(User1);
        cout<<"\n\n Update User Info\n";
        _ReadUserInfo(User1);

        clsUser::enSaveResults SaveResult=User1.Save();
        switch(SaveResult)
        {
            case clsUser::enSaveResults::svFaildEmptyObject:
            {
                cout<<"\n Error User is not Save because it's Empty\n";
                break;
            }
            case clsUser::enSaveResults::svSucceded:
            {
                cout<<"\n\n User Update Successfuly :-)\n";
                _PrintUserCard(User1);
                break;
            }
        }
    }
};