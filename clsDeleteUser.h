#pragma once
#include<iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"
class clsDeleteUser :protected clsScreen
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
    static void ShowDeleteClientScreen()
    {
        _DrawScreenHeader("\t Delete User Screen");
        cout << "\n Please Enter UserName To Delete User: ";
        string UserName = clsInputValidate::ReadString();
        while (!clsUser::IsUserExist(UserName))
        {
            cout << "\n UserNamer is Not Exist, Enter another UserName: ";
            UserName = clsInputValidate::ReadString();
        }
        clsUser User1 = clsUser::Find(UserName);
        _PrintUserCard(User1);
        char Answer='n';
        cout<<"Are You sure Delete this User? (y/n)? ";
        cin>>Answer;
        if (toupper(Answer)=='Y')
        {
            if (User1.Delete())
            {
                cout << "Delete Success..." << endl;
                _PrintUserCard(User1);
            }
            else
            {
                cout << "Not Delete Because Object Is Not Exist..." << endl;
            }
        }
    }
};