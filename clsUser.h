#pragma once
#include <iostream>
#include <vector>
#include <fstream>
#include "clsPerson.h"
#include "ClsString.h"
using namespace std;
class clsUser :public clsPerson
{
private:
    enum enMode {mEmpty=1,mUpdate=2,mAdd=3};
    enMode _Mode;
    string _UserName;
    string _Password;
    int _Permissions;
    bool _MarkForDelete=false;
    static string _ConvertObjectUserToLine(clsUser User1,string Seperator="#//#")
    {
        string Line="";
        Line+=User1.GetFName()+Seperator;
        Line+=User1.GetLName()+Seperator;
        Line+=User1.GetEmail()+Seperator;
        Line+=User1.GetPhone()+Seperator;
        Line+=User1._UserName+Seperator;
        Line+=User1._Password+Seperator;
        Line+=to_string(User1._Permissions);
        return Line;
    }
    static clsUser _CovectLineToObjectUser(string Line,string Seperator="#//#")
    {
        vector<string> vUsers=clsString::Split(Line,Seperator);
        return clsUser(enMode::mUpdate,vUsers[0],vUsers[1],vUsers[2],vUsers[3],vUsers[4],vUsers[5],stoi(vUsers[6]));
    }
    static vector<clsUser> _LoadDataUserFromFile()
    {
        fstream MyFile;
        vector<clsUser> vUsers;
        MyFile.open("Users.txt",ios::in);
        if (MyFile.is_open())
        {
            string Line;
            while(getline(MyFile,Line))
            {
                clsUser User=_CovectLineToObjectUser(Line);
                vUsers.push_back(User);
            }
            MyFile.close();
        }
        return vUsers;
    }
    void SaveDataUsersToFile(vector<clsUser> vUsers)
    {
        fstream MyFile;
        MyFile.open("Users.txt",ios::out);
        if (MyFile.is_open())
        {
            for (clsUser U : vUsers)
            {
                if (U._MarkForDelete==false)
                {
                    string Line=_ConvertObjectUserToLine(U);
                    MyFile<<Line<<endl;
                }
            }
            MyFile.close();
        }
    }
    static clsUser _GetEmptyObject()
    {
        return clsUser(enMode::mEmpty, "", "", "", "", "", "", 0);
    }
    void _Update()
    {
        vector<clsUser> vUsers = _LoadDataUserFromFile();
        for (clsUser &U : vUsers)
        {
            if (U._UserName == _UserName)
            {
                U = *this;
                break;
            }
        }
        _SaveUsersDataToFile(vUsers);
    }
    void _AddDataLineToFile(string Line)
    {
        fstream MyFile;
        MyFile.open("Users.txt", ios::out | ios::app);
        if (MyFile.is_open())
        {
            MyFile << Line << endl;
            MyFile.close();
        }
    }
    void _AddNew()
    {
        _AddDataLineToFile(_ConvertObjectUserToLine(*this));
    }
    static void _SaveUsersDataToFile(vector<clsUser> vUsers)
    {
        fstream MyFile;
        MyFile.open("Users.txt", ios::out);
        if (MyFile.is_open())
        {
            for (clsUser &U : vUsers)
            {
                if (U._MarkForDelete==false)
                {
                    string Line = _ConvertObjectUserToLine(U);
                    MyFile << Line << endl;
                }
            }
            MyFile.close();
        }
    }
public:
    enum enPermissions {pAll=-1,pListClient=1,pAddNewClient=2,pDeleteClient=4,pUpdateClient=8,pFindClient=16,pTransaction=32,pMangesUsers=64};
    bool IsEmpty()
    {
        return (_Mode == enMode::mEmpty);
    }
    clsUser(enMode Mode,string FName,string LName,string Email,string Phone,string UserName,string Password,int Permissions):clsPerson(FName,LName,Email,Phone)
    {
        _Mode=Mode;
        _UserName=UserName;
        _Password=Password;
        _Permissions=Permissions;
    }
    string GetUserName()
    {
        return _UserName;
    }
    void SetPassword(string Password)
    {
        _Password=Password;
    }
    string GetPassword()
    {
        return _Password;
    }
    int GetPermission()
    {
        return _Permissions;
    }
    void SetPermission(int Permissions)
    {
        _Permissions=Permissions;
    }
    static vector<clsUser> GetUsersList()
    {
        return _LoadDataUserFromFile();
    }
    string FullName()
    {
        return GetFName() + " " + GetLName();
    }
    static bool IsUserExist(string UserName)
    {
        clsUser User1 = clsUser::Find(UserName);
        return (!User1.IsEmpty());
    }
    static clsUser Find(string Username)
    {
        fstream MyFile;
        MyFile.open("Users.txt", ios::in);
        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsUser User = _CovectLineToObjectUser(Line);
                if (User._UserName == Username)
                {
                    MyFile.close();
                    return User;
                }
            }
            MyFile.close();
        }
        return _GetEmptyObject();
    }
    static clsUser Find(string Username,string Password)
    {
        fstream MyFile;
        MyFile.open("Users.txt", ios::in);
        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsUser User = _CovectLineToObjectUser(Line);
                if (User._UserName == Username)
                {
                    if (User._Password==Password)
                    {
                        MyFile.close();
                        return User;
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
    static clsUser GetAddNewUserObject(string UserName)
    {
        return clsUser(enMode::mAdd, "", "", "", "", UserName, "", 0);
    }
    enum enSaveResults {svFaildEmptyObject = 0,svSucceded = 1,svFaildIsExist = 2};
    enSaveResults Save()
    {
        switch (_Mode)
        {
        case enMode::mEmpty:
        {
            if (IsEmpty())
                return enSaveResults::svFaildEmptyObject;
        }
        case enMode::mUpdate:
        {
            _Update();
            return enSaveResults::svSucceded;
        }
        case enMode::mAdd:
        {
            if (clsUser::IsUserExist(_UserName))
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
    bool Delete()
    {
        vector<clsUser> vUsers = _LoadDataUserFromFile();
        for (clsUser &U : vUsers)
        {
            if (U._UserName == _UserName)
            {
                U._MarkForDelete = true;
                _SaveUsersDataToFile(vUsers);
                *this = _GetEmptyObject();
                return true;
            }
        }
        return false;
    }
    bool CheckAccessPermission(enPermissions Permission)
    {
        if (this->_Permissions==enPermissions::pAll)
            return true;
        if ((Permission & this->_Permissions)==Permission)
            return true;
        return false;
    }
};