#pragma once
#include<iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include <iomanip>
using namespace std;
class clsListClients : protected clsScreen
{
private:
    static void _PrintClient(clsBankClient Client)
    {
        cout<<"| "<<left<<setw(15)<<Client.GetAccountNumber();
        cout<<"| "<<left<<setw(30)<<Client.FullName();
        cout<<"| "<<left<<setw(12)<<Client.GetPhone();
        cout<<"| "<<left<<setw(30)<<Client.GetEmail();
        cout<<"| "<<left<<setw(10)<<Client.GetPinCode();
        cout<<"| "<<left<<setw(10)<<Client.GetAccountBalance();
        cout<<"\n++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++";
    }
public:
    static void ShowClientList()
    {
        if (!CheckAccessPermission(clsUser::enPermissions::pListClient))
            return;
        vector<clsBankClient> vClients=clsBankClient::GetClientsList();
        clsScreen::_DrawScreenHeader("\t Client ListScreen","\t  (" + to_string(vClients.size()) + ") Client(s).");
        cout<<"\n__________________________________________________________________________________________________________________________________\n";
        cout<<"| "<<left<<setw(15)<<"Account Number";
        cout<<"| "<<left<<setw(30)<<"Client Name";
        cout<<"| "<<left<<setw(12)<<"Phone";
        cout<<"| "<<left<<setw(30)<<"Email";
        cout<<"| "<<left<<setw(10)<<"Pin Code";
        cout<<"| "<<left<<setw(10)<<"Balance";
        cout<<"\n_______________________________________________________________________________________________________________________________________\n";
        if (vClients.size()==0)
        {
            cout<<"\nSorry Clients Not Exist...\n";
        }
        else
        {
            for (clsBankClient& C : vClients)
            {
                _PrintClient(C);
                cout<<endl;
            }
            cout<<"\nThis all Client List...\n";
        }
    }
};