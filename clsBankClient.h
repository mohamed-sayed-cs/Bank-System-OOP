#pragma once
#include <iostream>
#include <vector>
#include <fstream>
#include "clsPerson.h"
#include "ClsString.h"
using namespace std;
class clsBankClient : public clsPerson
{
private:
    enum enMode
    {
        EmptyMode = 0,
        UpdateMode = 1,
        AddNewMode = 2
    };
    string _AccountNumber;
    string _PinCode;
    enMode _Mode;
    float _AccountBalance;
    bool _MarkForDelete=false;
    static clsBankClient _ConvertLineToClientObject(string Line, string Seperator = "#//#")
    {
        vector<string> vString = clsString::Split(Line, Seperator);
        return clsBankClient(enMode::UpdateMode, vString[0], vString[1], vString[2], vString[3], vString[4], vString[5], stof(vString[6]));
    }
    static clsBankClient _GetEmptyObject()
    {
        return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }
    static string _ConvertClientObjectToLine(clsBankClient Client, string Seperator = "#//#")
    {
        string Line = "";
        Line += Client.GetFName() + Seperator;
        Line += Client.GetLName() + Seperator;
        Line += Client.GetEmail() + Seperator;
        Line += Client.GetPhone() + Seperator;
        Line += Client.GetAccountNumber() + Seperator;
        Line += Client.GetPinCode() + Seperator;
        Line += to_string(Client.GetAccountBalance());
        return Line;
    }
    static vector<clsBankClient> _LoadClientDataFromFile()
    {
        fstream MyFile;
        vector<clsBankClient> vClient;
        MyFile.open("Client#.txt", ios::in);
        if (MyFile.is_open())
        {
            string Line = "";
            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLineToClientObject(Line);
                vClient.push_back(Client);
            }
            MyFile.close();
        }
        return vClient;
    }
    static void _SaveClientDataToFile(vector<clsBankClient> vClient)
    {
        fstream MyFile;
        MyFile.open("Client#.txt", ios::out);
        if (MyFile.is_open())
        {
            for (clsBankClient &C : vClient)
            {
                if (C._MarkForDelete==false)
                {
                    string Line = _ConvertClientObjectToLine(C);
                    MyFile << Line << endl;
                }
            }
            MyFile.close();
        }
    }
    void _Update()
    {
        vector<clsBankClient> vClient = _LoadClientDataFromFile();
        for (clsBankClient &C : vClient)
        {
            if (C._AccountNumber == _AccountNumber)
            {
                C = *this;
                break;
            }
        }
        _SaveClientDataToFile(vClient);
    }
    void _AddDataLineToFile(string Line)
    {
        fstream MyFile;
        MyFile.open("Client#.txt", ios::out | ios::app);
        if (MyFile.is_open())
        {
            MyFile << Line << endl;
            MyFile.close();
        }
    }
    void _AddNew()
    {
        _AddDataLineToFile(_ConvertClientObjectToLine(*this));
    }

public:
    /////////////////////
    // Find Client
    clsBankClient(enMode Mode, string FName, string LName, string Email, string Phone, string AccountNumber, string PinCode, float AccountBalance) : clsPerson(FName, LName, Email, Phone)
    {
        _Mode = Mode;
        _AccountBalance = AccountBalance;
        _AccountNumber = AccountNumber;
        _PinCode = PinCode;
    }
    string GetAccountNumber()
    {
        return _AccountNumber;
    }
    void SetPinCode(string PinCode)
    {
        _PinCode = PinCode;
    }
    string GetPinCode()
    {
        return _PinCode;
    }
    void SetAccountBalance(float AccountBalance)
    {
        _AccountBalance = AccountBalance;
    }
    float GetAccountBalance()
    {
        return _AccountBalance;
    }
    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }
    // void Print()
    // {
    //     cout << "\n\n_____________________ Card Client _______________\n";
    //     cout << "First Name         :" << GetFName() << endl;
    //     cout << "Last Name          :" << GetLName() << endl;
    //     cout << "Email              :" << GetEmail() << endl;
    //     cout << "Phone              :" << GetPhone() << endl;
    //     cout << "Account Number     :" << _AccountNumber << endl;
    //     cout << "Pin Code           :" << _PinCode << endl;
    //     cout << "Account Balance    :" << _AccountBalance << endl;
    //     cout << "_____________________ Card Client _______________\n";
    // }
    static clsBankClient Find(string AccountNumber)
    {
        fstream MyFile;
        MyFile.open("Client#.txt", ios::in);
        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLineToClientObject(Line);
                if (Client._AccountNumber == AccountNumber)
                {
                    MyFile.close();
                    return Client;
                }
            }
            MyFile.close();
        }
        return _GetEmptyObject();
    }
    static clsBankClient Find(string AccountNumber, string PinCode)
    {
        fstream MyFile;
        MyFile.open("Client#.txt", ios::in);
        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLineToClientObject(Line);
                if (Client._AccountNumber == AccountNumber)
                {
                    if (Client._PinCode == PinCode)
                    {
                        MyFile.close();
                        return Client;
                    }
                    else
                    {
                        break;
                    }
                }
            }
            MyFile.close();
        }
        return _GetEmptyObject();
    }
    static bool IsClientExist(string AccountNumber)
    {
        clsBankClient Client1 = clsBankClient::Find(AccountNumber);
        return (!Client1.IsEmpty());
    }
    //////////////////////////
    // Update
    enum enSaveResults {svFaildEmptyObject = 0,svSucceded = 1,svFaildIsExist = 2};
    enSaveResults Save()
    {
        switch (_Mode)
        {
        case enMode::EmptyMode:
        {
            if (IsEmpty())
                return enSaveResults::svFaildEmptyObject;
        }
        case enMode::UpdateMode:
        {
            _Update();
            return enSaveResults::svSucceded;
        }
        case enMode::AddNewMode:
        {
            if (clsBankClient::IsClientExist(_AccountNumber))
            {
                return enSaveResults::svFaildIsExist;
            }
            else
            {
                _AddNew();
                return enSaveResults::svSucceded;
            }
        }
        }
    }
    //////////////////////////
    // Add
    static clsBankClient GetAddNewClientObject(string AccountNumber)
    {
        return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
    }
    //////////////////////////
    // Delete
    bool Delete()
    {
        vector<clsBankClient> vClient = _LoadClientDataFromFile();
        for (clsBankClient &C : vClient)
        {
            if (C.GetAccountNumber() == _AccountNumber)
            {
                C._MarkForDelete = true;
                _SaveClientDataToFile(vClient);
                *this = _GetEmptyObject();
                return true;
            }
        }
        return false;
    }
    //////////////////////////
    // List
    static vector<clsBankClient> GetClientsList()
    {
        return _LoadClientDataFromFile();
    }
    string FullName()
    {
        return GetFName() + " " + GetLName();
    }
    static double TotalBalnce()
    {
        vector<clsBankClient> vClient=_LoadClientDataFromFile();
        double Total=0;
        for (clsBankClient C : vClient)
        {
            Total+=C.GetAccountBalance();
        }
        return Total;
    }
    //////////////////////////
    // Deposit && Withdraw
    void Deposit(double Amount)
    {
        _AccountBalance+=Amount;
        Save();
    }
    bool Withdraw(double Amount)
    {
        if (Amount>_AccountBalance)
            return false;
        else
        {
            _AccountBalance-=Amount;
            Save();
            return true;
        }
    }
    //////////////////////////
    // Total Balances
    static double GetTotalBalances()
    {
        return TotalBalnce();
    }
};