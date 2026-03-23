#pragma once
#include<iostream>
using namespace std;
class clsPerson
{
private:
    string _FName;
    string _LName;
    string _Email;
    string _Phone;
public:
    clsPerson(string FName,string Lname,string Email,string Phone)
    {
        _FName=FName;
        _LName=Lname;
        _Email=Email;
        _Phone=Phone;
    }
    void SetFName(string FName)
    {
        _FName=FName;
    }
    string GetFName()
    {
        return _FName;
    }
    void SetLName(string LName)
    {
        _LName=LName;
    }
    string GetLName()
    {
        return _LName;
    }
    void SetEmail(string Email)
    {
        _Email=Email;
    }
    string GetEmail()
    {
        return _Email;
    }
    void SetPhone(string Phone)
    {
        _Phone=Phone;
    }
    string GetPhone()
    {
        return _Phone;
    }
};