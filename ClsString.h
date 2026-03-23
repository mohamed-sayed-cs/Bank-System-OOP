#pragma once
#include <iostream>
#include <vector>
#include <cmath>
#include <ctime>
#include <string>
using namespace std;
class clsString
{
private:
    string _Value;
public:
    void Set(string Value)
    {
        _Value=Value;
    }
    string Get()
    {
        return _Value;
    }
    clsString()
    {
        _Value="";
    }
    clsString(string Value)
    {
        _Value=Value;
    }
    static int CountWords(string S1)
    {
        short pos=0;
        short count=0;
        string sword="";
        string Dillum=" ";
        while((pos=S1.find(Dillum))!=std::string::npos)
        {
            sword=S1.substr(0,pos);
            if (sword!="")
            {
                count++;
            }
            S1.erase(0,pos+Dillum.length());
        }
        if (S1!="")
        {
            count++;
        }
        return count;
    }
    int CountWords()
    {
        return CountWords(_Value);
    }
    static int CountLetters(string S1)
    {
        short count=0;
        for (int i=0;i<S1.length();i++)
        {
            if (S1[i]!=' ')
            {
                count++;
            }
        }
        return count;
    }
    int CountLetters()
    {
        return CountLetters(_Value);
    }
    static int CountCapitalLetters(string S1)
    {
        short count=0;
        for (int i=0;i<S1.length();i++)
        {
            if (isupper(S1[i]))
            {
                count++;
            }
        }
        return count;
    }
    int CountCapitalLetters()
    {
        return CountCapitalLetters(_Value);
    }
    static int CountSmallLetters(string S1)
    {
        short count=0;
        for (int i=0;i<S1.length();i++)
        {
            if (islower(S1[i]))
            {
                count++;
            }
        }
        return count;
    }
    int CountSmallLetters()
    {
        return CountSmallLetters(_Value);
    }
    static int CountSpecificLetters(string S1,char L1)
    {
        short count=0;
        for (int i=0;i<S1.length();i++)
        {
            if (S1[i]==L1)
            {
                count++;
            }
        }
        return count;
    }
    int CountSpecificLetters(char L1)
    {
        return CountSpecificLetters(_Value,L1);
    }
    static int CountVowels(string S1)
    {
        short count=0;
        for (int i=0;i<S1.length();i++)
        {
            if (IsVowel(S1[i]))
            {
                count++;                
            }
        }
        return count;
    }
    int CountVowels()
    {
        return CountVowels(_Value);
    }
    static void InvertAllLettersCase(string &S1)
    {
        for (int i=0;i<S1.length();i++)
        {
            InvertLetterCase(S1[i]);
        }
    }
    void InvertAllLettersCase()
    {
        InvertAllLettersCase(_Value);
    }
    static void InvertLetterCase(char &L1)
    {
        (isupper(L1))? tolower(L1) : toupper(L1);
    }
    static bool IsVowel(char L1)
    {
        L1=tolower(L1);
        return (L1=='a' || L1=='e' || L1=='i' || L1=='o' || L1=='u');
    }
    static string JoinString(string arrString[],int length,string Dellim)
    {
        string S1="";
        for (int i=0;i<length;i++)
        {
            S1+=(arrString[i]+Dellim);
        }
        return (S1.substr(0,S1.length()-Dellim.length()));
    }
    static string JoinString(vector<string> vString,string Dellim)
    {
        string S1="";
        for (string &S : vString)
        {
            S1+=(S+Dellim);
        }
        return (S1.substr(0,S1.length()-Dellim.length()));
    }
    static int Length(string S1)
    {
        return (S1.length());
    }
    int Length()
    {
        return Length(_Value);
    }
    static void LowerAllString(string &S1)
    {
        for (int i=0;i<S1.length();i++)
        {
            if (IsUpper(S1[i]))
            {
                S1[i]=tolower(S1[i]);
            }
        }
    }
    void LowerAllString()
    {
        LowerAllString(_Value);
    }
    static void LowerFirstLetterOfEachWord(string &S1)
    {
        if (IsUpper(S1[0]))
        {
            S1[0]=tolower(S1[0]);
        }
        for (int i=0;i<S1.length();i++)
        {
            if (S1[i]==' ')
            {
                if (IsUpper(S1[i+1]))
                {
                    S1[i+1]=tolower(S1[i+1]);
                }
            }
        }
    }
    void LowerFirstLetterOfEachWord()
    {
        LowerFirstLetterOfEachWord(_Value);
    }
    static void RemovePunctuations(string &S1)
    {
        string S2="";
        for (int i=0;i<S1.length();i++)
        {
            if (!ispunct(S1[i]))
            {
                S2+=S1[i];
            }
        }
        S1=S2;
    }
    void RemovePunctuations()
    {
        RemovePunctuations(_Value);
    }
    static vector<string> Split(string S1,string Delim)
    {
        vector<string> vString;
        short pos=0;
        string sword;
        while((pos=S1.find(Delim))!=std::string::npos)
        {
            sword=S1.substr(0,pos);
            if (sword!="")
            {
                vString.push_back(sword);
            }
            S1.erase(0,pos+Delim.length());
        }
        if (S1!="")
        {
            vString.push_back(S1);
        }
        return vString;
    }
    vector<string> Split(string Delim)
    {
        return Split(_Value,Delim);
    }
    static void ReplaceWord(string &S1,string LoseWord,string WinWord)
    {
        vector<string> vstring=Split(S1," ");
        for (string &S : vstring)
        {
            if (S==LoseWord)
            {
                S=WinWord;
            }
        }
        S1=JoinString(vstring," ");
    }
    void ReplaceWord(string LoseWord,string WinWord)
    {
        ReplaceWord(_Value,LoseWord,WinWord);
    }
    static void ReverseWord(string &Word)
    {
        int count=Word.length()-1;
        string Temp=Word;
        for (int i=0;i<Word.length();i++)
        {
            Word[i]=Temp[count];
            count--;
        }
    }
    static void ReverseWordInString(string &S1,string Word)
    {
        vector<string> vstring=Split(S1," ");
        for (string &S : vstring)
        {
            if (S==Word)
            {
                ReverseWord(S);
            }
        }
        S1=JoinString(vstring," ");
    }
    void ReverseWordInString(string Word)
    {
        ReverseWordInString(_Value,Word);
    }
    static void TrimLeft(string &S1)
    {
        for (int i=0;i<S1.length();i++)
        {
            if (S1[i]!=' ')
            {
                S1=S1.substr(i,S1.length()-i);
            }
        }
    }
    void TrimLeft()
    {
        TrimLeft(_Value);
    }
    static void TrimRigth(string &S1)
    {
        for (int i=S1.length();i<0;i--)
        {
            if (S1[i]!=' ')
            {
                S1=S1.substr(0,i+1);
            }
        }
    }
    void TrimRigth()
    {
        TrimRigth(_Value);
    } 
    static bool IsUpper (char L1)
    {
        return (L1>=65 && L1<=90);
    }
    static bool IsLower (char L1)
    {
        return (L1>=97 && L1<=122);
    }
    static void UpperAllString(string &S1)
    {
        for (int i=0;i<S1.length();i++)
        {
            if (IsLower(S1[i]))
            {
                S1[i]=toupper(S1[i]);
            }
        }
    }
    void UpperAllString()
    {
        UpperAllString(_Value);
    }
    static void UpperFirstLetterOfEachWord(string &S1)
    {
        if (IsLower(S1[0]))
        {
            S1[0]=toupper(S1[0]);
        }
        for (int i=0;i<S1.length();i++)
        {
            if (S1[i]==' ')
            {
                if (IsLower(S1[i+1]))
                {
                    S1[i+1]=toupper(S1[i+1]);
                }
            }
        }
    }
    void UpperFirstLetterOfEachWord()
    {
        UpperFirstLetterOfEachWord(_Value);
    }
};