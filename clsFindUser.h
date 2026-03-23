#pragma once
#include<iostream>
#include "clsUser.h"
#include "clsScreen.h"
#include "clsInputValidate.h"
class clsFindUser :protected clsScreen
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
public:
    static void ShowFindUserScreen()
    {
        _DrawScreenHeader("\t Find User Screen");
        string UserName="";
        cout<<"\n Please Enter UserName To Find User: ";
        UserName=clsInputValidate::ReadString();
        while(!clsUser::IsUserExist(UserName))
        {
            cout<<"\n UserName is Not Found, Choose another one: ";
            UserName=clsInputValidate::ReadString();
        }
        clsUser User1=clsUser::Find(UserName);
        if(!User1.IsEmpty())
            cout<<"\n Client Found :-)\n";
        else
            cout<<"\n Client was not Found :-(\n";
        _PrintUserCard(User1);
    }
};