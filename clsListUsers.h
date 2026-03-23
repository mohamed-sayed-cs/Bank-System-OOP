#pragma once
#include<iostream>
#include<iomanip>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsUser.h"
class clsListUsers :protected clsScreen
{
private:
    static void _PrintUser(clsUser User)
    {
        cout<<"| "<<left<<setw(15)<<User.GetUserName();
        cout<<"| "<<left<<setw(30)<<User.FullName();
        cout<<"| "<<left<<setw(12)<<User.GetPhone();
        cout<<"| "<<left<<setw(30)<<User.GetEmail();
        cout<<"| "<<left<<setw(10)<<User.GetPassword();
        cout<<"| "<<left<<setw(10)<<User.GetPermission();
        cout<<"\n++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++";
    }
public:
    static void ShowUsersListScreen()
    {
        vector<clsUser> vUsers=clsUser::GetUsersList();
        _DrawScreenHeader("\t users List Screen","\t  (" + to_string(vUsers.size()) + ") User(s).");
        cout<<"\n__________________________________________________________________________________________________________________________________\n";
        cout<<"| "<<left<<setw(15)<<"User Name";
        cout<<"| "<<left<<setw(30)<<"Full Name";
        cout<<"| "<<left<<setw(12)<<"Phone";
        cout<<"| "<<left<<setw(30)<<"Email";
        cout<<"| "<<left<<setw(10)<<"Password";
        cout<<"| "<<left<<setw(10)<<"Permission";
        cout<<"\n_______________________________________________________________________________________________________________________________________\n";
        if (vUsers.size()==0)
        {
            cout<<"\nSorry Users Not Exist...\n";
        }
        else
        {
            for (clsUser U : vUsers)
            {
                _PrintUser(U);
                cout<<endl;
            }
            cout<<"\nThis all Users List...\n";
        }
    }
};