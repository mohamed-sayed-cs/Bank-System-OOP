#pragma once
#include<iostream>
#include "clsUser.h"
#include "Global.h"
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsMainScreen.h"
using namespace std;
class clsLoginScreen :protected clsScreen
{
private:
    static void _ShowMainMenueScreen()
    {
        system("cls");
        clsMainScreen::ShowMainScreen();
    }
public:
    static void ShowLoginScreen()
    {
        _DrawScreenHeader("\t Login Screen");
        bool Faild=false;
        do
        {
            if (Faild)
                cout<<"\n Invalid UserName/Password Enter again:\n";
            cout<<"Enter UserName: ";
            string UserName=clsInputValidate::ReadString();
            cout<<"Enter Password: ";
            string Password=clsInputValidate::ReadString();
            CurrentUser=clsUser::Find(UserName,Password);
            Faild=CurrentUser.IsEmpty();
        }while(Faild);
        _ShowMainMenueScreen();
    }
};