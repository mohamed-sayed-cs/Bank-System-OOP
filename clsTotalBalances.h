#pragma once
#include<iostream>
#include "clsBankClient.h"
#include "clsScreen.h"
#include "clsInputValidate.h"
class clsTotalBalances :protected clsScreen
{

public:
    static void ShowTotalBalances()
    {
        vector<clsBankClient> vClients=clsBankClient::GetClientsList();
        _DrawScreenHeader("Total Balances","\t(" + to_string(vClients.size()) + ") Client(s).");
        double TotalBalance=clsBankClient::GetTotalBalances();
        if (vClients.size()==0)
        {
            cout<<"\t\t\t\t No Clients Available In The System!\n";
        }
        else
        {
            cout<<"Total Balances is= "<<TotalBalance<<endl;
        }
    }
};