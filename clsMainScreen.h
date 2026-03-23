#pragma once
#include<iostream>
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "UtilityLibrary.h"
#include "clsScreen.h"
#include "clsListClients.h"
#include "clsAddClient.h"
#include "clsDeleteClient.h"
#include "clsUpdateClient.h"
#include "clsFindClient.h"
#include "clsTransactionMenue.h"
#include "clsMangesUsers.h"
#include "clsLoginScreen.h"
#include "Global.h"
using namespace std;
class clsMainScreen : clsScreen
{
    enum enMainMenueOptions {mmList=1,mmAdd=2,mmDelete=3,mmUpdate=4,mmFind=5,mmTransactions=6,mmMangeUsers=7,mmLogout=8};
    static enMainMenueOptions _ReadMainMenueOption()
    {
        int Choose=0;
        cout<<"\t\t\t\t Choose what do you want to do? [1 to 8]? ";
        Choose=clsInputValidate::ReadIntNumberBetween(1,8,"\t\t\t\t Invalid, Please Enter Int Number From 1 To 8? ");
        return enMainMenueOptions(Choose);
    }
    static void _GoBackToMainMenue()
    {
        cout<<"Pree any Key To Back Main Meune Screen...";
        system("pause>0");
        system("cls");
        ShowMainScreen();
    }
    static void _ShowAllClientsScreen()
    {
        clsListClients::ShowClientList();
    }
    static void _ShowAddClientScreen()
    {
        clsAddClient::ShowAddClientScreen();
    }
    static void _ShowDeleteClientScreen()
    {
        clsDeleteClient::ShowDeleteClientScreen();
    }
    static void _ShowUpdateClientScreen()
    {
        clsUpdateClient::ShowUpdateClient();
    }
    static void _ShowFindClientScreen()
    {
        clsFindClient::ShowFindClientScreen();
    }
    static void _ShowTransactionsClientScreen()
    {
        clsTransactionMenue::ShowTransactionMenueScreen();
    }
    static void _ShowMangesUsersScreen()
    {
        clsMangesUsers::ShowMangesUsersScreen();
    }
    static void _PerFromMainMenueOptions(enMainMenueOptions Choose)
    {
        switch(Choose)
        {
            case enMainMenueOptions::mmList:
            {
                system("cls");
                _ShowAllClientsScreen();
                _GoBackToMainMenue();
                break;
            }
            case enMainMenueOptions::mmAdd:
            {
                system("cls");
                _ShowAddClientScreen();
                _GoBackToMainMenue();
                break;
            }
            case enMainMenueOptions::mmDelete:
            {
                system("cls");
                _ShowDeleteClientScreen();
                _GoBackToMainMenue();
                break;
            }
            case enMainMenueOptions::mmFind:
            {
                system("cls");
                _ShowFindClientScreen();
                _GoBackToMainMenue();
                break;
            }
            case enMainMenueOptions::mmUpdate:
            {
                system("cls");
                _ShowUpdateClientScreen();
                _GoBackToMainMenue();
                break;
            }
            case enMainMenueOptions::mmTransactions:
            {
                system("cls");
                _ShowTransactionsClientScreen();
                _GoBackToMainMenue();
                break;
            }
            case enMainMenueOptions::mmMangeUsers:
            {
                system("cls");
                _ShowMangesUsersScreen();
                _GoBackToMainMenue();
                break;
            }
            case enMainMenueOptions::mmLogout:
            {
                system("cls");
                _ShowLogoutScreen();
                break;
            }
        }
    }
    static void _ShowLogoutScreen()
    {
        CurrentUser=clsUser::Find("","");
        // clsLoginScreen::ShowLoginScreen(); Error
    }
public:
    
    static void ShowMainScreen()
    {
        clsScreen::_DrawScreenHeader("\t Main Screen");
        cout<<"\n\t\t\t\t=================================================================\n";
        cout<<"\t\t\t\t\t\t\t Main Menue";
        cout<<"\n\t\t\t\t=================================================================\n";
        cout<<"\t\t\t\t\t [1] Show Client List.\n";
        cout<<"\t\t\t\t\t [2] Add Client.\n";
        cout<<"\t\t\t\t\t [3] Delete Client.\n";
        cout<<"\t\t\t\t\t [4] Update Client.\n";
        cout<<"\t\t\t\t\t [5] Find Client.\n";
        cout<<"\t\t\t\t\t [6] Transactions.\n";
        cout<<"\t\t\t\t\t [7] Mange Users.\n";
        cout<<"\t\t\t\t\t [8] Logout.";
        cout<<"\n\t\t\t\t=================================================================\n";
        _PerFromMainMenueOptions(_ReadMainMenueOption());
    }
};