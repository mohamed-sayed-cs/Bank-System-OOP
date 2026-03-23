#pragma once
#include<iostream>
#include<limits>
using namespace std;
class clsInputValidate
{
public:
    static bool IsNumberBetween(int Number,int From,int To)
    {
        return (Number<=To && Number>=From) || (Number<=From && Number>=To);
    }
    static int ReadIntNumber(string Error="Invalid Number, Enter again\n")
    {
        int Number;
        while(!(cin>>Number))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
            cout<<Error;
        }
        return Number;
    }
    static int ReadIntNumberBetween(int From,int To,string Error="Invalid, Enter again? \n")
    {
        int Number=ReadIntNumber();
        while(!IsNumberBetween(Number,From,To))
        {
            cout<<Error;
            Number=ReadIntNumber();
        }
        return Number;
    }
    static string ReadString(string Error="Invalid Number, Enter again\n")
    {
        string S1="";
        getline(cin>>ws,S1);
        return S1;
    }
};