#pragma once
#include<iostream>
#include<iomanip>
#include "clsMainScreen.h"
#include "clsBankClient.h"
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsWithdrawScreen.h"
#include "clsTotalBalances.h"
#include "clsDepositScreen.h"
class clsTransactionMenue :protected clsScreen
{
private:
    enum enTransactionsMenue {tmDeposit=1,tmwithdraw=2,tmTotalBalance=3,tmMainMenue=4};
    static enTransactionsMenue _ReadTratnsactionOption()
    {
        int Choose;
        cout<<"\t\t\t\t Choose what do you want to do? [1 to 4]? ";
        Choose=clsInputValidate::ReadIntNumberBetween(1,4);
        return enTransactionsMenue(Choose);
    }
    static void _GoBackTranactionsMenue()
    {
        cout<<"Press any key To Back Transaction Menue...";
        system("pause>0");
        system("cls");
        ShowTransactionMenueScreen();
    }
    static void _ShowDepositScreen()
    {
        clsDepositScreen::ShowDepositScreen();
    }
    static void _ShowWithdrawScreen()
    {
        clsWithdrawScreen::ShowWithdrawScreen();
    }
    static void _ShowTotalBalancesScreen()
    {
        clsTotalBalances::ShowTotalBalances();
    }
    static void _PerformTransactionsOptions(enTransactionsMenue Option)
    {
        switch(Option)
        {
            case enTransactionsMenue::tmDeposit:
            {
                system("cls");
                _ShowDepositScreen();
                _GoBackTranactionsMenue();
                break;
            }
            case enTransactionsMenue::tmwithdraw:
            {
                system("cls");
                _ShowWithdrawScreen();
                _GoBackTranactionsMenue();
                break;
            }
            case enTransactionsMenue::tmTotalBalance:
            {
                system("cls");
                _ShowTotalBalancesScreen();
                _GoBackTranactionsMenue();
                break;
            }
            case enTransactionsMenue::tmMainMenue:
            {
                //
            }
        }
    }
    public:
    static void ShowTransactionMenueScreen()
    {
        if (!CheckAccessPermission(clsUser::enPermissions::pTransaction))
            return;
        _DrawScreenHeader("\t Transactions Screen");
        cout<<"\n"<<setw(80)<<"============================================\n";
        cout<<setw(60)<<" Transactions Menue";
        cout<<"\n"<<setw(80)<<"============================================\n";
        cout<<"\t\t\t\t\t[1] Deposit.\n";
        cout<<"\t\t\t\t\t[2] Withdraw.\n";
        cout<<"\t\t\t\t\t[3] Total Balances..\n";
        cout<<"\t\t\t\t\t[4] Main Menue.";
        cout<<"\n"<<setw(80)<<"============================================\n";
        _PerformTransactionsOptions(_ReadTratnsactionOption());
    }
};