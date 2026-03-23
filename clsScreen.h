#pragma once
#include<iostream>
#include<string>
#include "Global.h"
using namespace std;
class clsScreen
{
protected:
    static void _DrawScreenHeader(string Title,string SubTitle="")
    {
        cout<<"\t\t\t\t\t__________________________________";
        cout<<"\n\n\t\t\t\t\t  "<<Title;
        if (SubTitle!="")
        {
            cout<<"\n\t\t\t\t\t  "<<SubTitle;
        }
        cout<<"\n\t\t\t\t\t__________________________________\n\n";   
    }
    static bool CheckAccessPermission(clsUser::enPermissions Permission)
    {
        if (!CurrentUser.CheckAccessPermission(Permission))
        {
            cout<<"\t\t\t\t\t_________________________________________________";
            cout<<"\n\n\t\t\t\t\t Access Denied! Contact Your Admin.\n";
            cout<<"\t\t\t\t\t_________________________________________________";
            return false;
        }
        return true;
    }
};