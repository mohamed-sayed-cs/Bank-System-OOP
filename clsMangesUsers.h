#pragma once
#include<iostream>
#include<iomanip>
#include "clsBankClient.h"
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsListUsers.h"
#include "clsAddNewUser.h"
#include "clsDeleteUser.h"
#include "clsUpdateUser.h"
#include "clsFindUser.h"
class clsMangesUsers :protected clsScreen
{
private:
    enum enMangeUsers {muListUsers=1,muAddUser=2,muDeleteUser=3,muUpdateUser=4,muFindUser=5,muMainMenue=6};
    static enMangeUsers _ReadMangeUsersOption()
    {
        int Choose=0;
        cout<<"\n Choose do you want to do? [1 to 6]? ";
        Choose=clsInputValidate::ReadIntNumberBetween(1,6);
        return enMangeUsers(Choose);
    }
    static void GoBackMangeUsersMenue()
    {
        cout<<"\n Press any key to Back to Mange Users Menue...";
        system("pause>0");
        system("cls");
        ShowMangesUsersScreen();
    }
    static void _PerformMangeUsersOptions(enMangeUsers Choose)
    {
        switch(Choose)
        {
            case enMangeUsers::muListUsers:
            {
                system("cls");
                _ShowListUsersScreen();
                GoBackMangeUsersMenue();
                break;
            }
            case enMangeUsers::muAddUser:
            {
                system("cls");
                _ShowAddUserScreen();
                GoBackMangeUsersMenue();
                break;
            }
            case enMangeUsers::muDeleteUser:
            {
                system("cls");
                _ShowDeleteUserScreen();
                GoBackMangeUsersMenue();
                break;
            }
            case enMangeUsers::muUpdateUser:
            {
                system("cls");
                _ShowUpdateUserScreen();
                GoBackMangeUsersMenue();
                break;
            }
            case enMangeUsers::muFindUser:
            {
                system("cls");
                _ShowFindUserScreen();
                GoBackMangeUsersMenue();
                break;
            }
            case enMangeUsers::muMainMenue:
            {
                //
            }
        }
    }
    static void _ShowListUsersScreen()
    {
        clsListUsers::ShowUsersListScreen();
    }
    static void _ShowAddUserScreen()
    {
        clsAddUser::ShowAddUserScreen();
    }
    static void _ShowDeleteUserScreen()
    {
        clsDeleteUser::ShowDeleteClientScreen();
    }
    static void _ShowUpdateUserScreen()
    {
        clsUpdateCUser::ShowUpdateUserScreen();
    }
    static void _ShowFindUserScreen()
    {
        clsFindUser::ShowFindUserScreen();
    }
public:
    static void ShowMangesUsersScreen()
    {
        if (!CheckAccessPermission(clsUser::enPermissions::pMangesUsers))
            return;
        _DrawScreenHeader("\t Mange Users Screen");
        cout<<"\n"<<setw(80)<<"============================================\n";
        cout<<setw(65)<<" Mange Users Menue";
        cout<<"\n"<<setw(80)<<"============================================\n";
        cout<<setw(55)<<"[1] List Users.\n";
        cout<<setw(57)<<"[2] Add New User.\n";
        cout<<setw(56)<<"[3] Delete User.\n";
        cout<<setw(56)<<"[4] Update User.\n";
        cout<<setw(54)<<"[5] Find User.\n";
        cout<<setw(54)<<"[6] Main Menue.";
        cout<<"\n"<<setw(80)<<"============================================\n";
        _PerformMangeUsersOptions(_ReadMangeUsersOption());
    }
};