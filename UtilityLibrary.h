#pragma once
#include<iostream>
#include<ctime>
using namespace std;
class clsUtil
{

public:
    static void Srand()
    {
        srand((unsigned)time(NULL));
    }
    static int GetRandomNumber(int from,int to)
    {
        int randNum=rand()%(to-from+1)+from;
        return randNum;
    }
    enum enCharType {ctSmallChar,ctCaptital=2,ctDigit=3,ctMixChar=4,ctSpecialChar=5};
    static char GetRandomCharacter(enCharType CharType)
    {
        if (CharType==enCharType::ctMixChar)
        {
            CharType=enCharType(GetRandomNumber(1,3));
        }
        switch(CharType)
        {
            case enCharType::ctCaptital:
            {
                return char(GetRandomNumber(65,90));
                break;
            }
            case enCharType::ctSmallChar:
            {
                return char(GetRandomNumber(97,122));
                break;
            }
            case enCharType::ctDigit:
            {
                return char(GetRandomNumber(48,57));
                break;
            }
            case enCharType::ctSpecialChar:
            {
                return char(GetRandomNumber(33,47));
                break;
            }
        }
    }
    static string GenerateWord(enCharType CharType,int length)
    {
        string Word="";
        for (int i=1;i<=length;i++)
        {
            Word+=GetRandomCharacter(CharType);
        }
        return Word;
    }
    static string GenerateKey(enCharType CharType)
    {
        string Key="";
        Key+=GenerateWord(CharType,4) + "-";
        Key+=GenerateWord(CharType,4) + "-";
        Key+=GenerateWord(CharType,4) + "-";
        Key+=GenerateWord(CharType,4);
        return Key;
    }
    static void GenerateKeys(short NumberOfKey,enCharType CharType)
    {
        for (int i=1;i<=NumberOfKey;i++)
        {
            cout<<"K["<<i<<"]: "<<GenerateKey(CharType)<<endl;
        }
    }
    static int Swap(int& a,int& b)
    {
        int Temp=a;
        a=b;
        b=Temp;
    }
    static void Swap(double& a,double& b)
    {
        double Temp=a;
        a=b;
        b=Temp;
    }
    static void Swap(string& a,string& b)
    {
        string Temp=a;
        a=b;
        b=Temp;
    }
    static void ShuffleArray(int A[],int Length)
    {
        for (int i=0;i<Length;i++)
        {
            swap(A[GetRandomNumber(1,Length)-1],A[GetRandomNumber(1,Length)-1]);
        }
    }
    static void FillArrayWithRandomNumbers(int A[],int Length)
    {
        for (int i=0;i<Length;i++)
        {
            A[i]=GetRandomNumber(20,50);
        }
    }
    static string Tabs(int Length)
    {
        string tab="";
        for (int i=0;i<Length;i++)
        {
            tab+="\t";
        }
        return tab;
    }
    static string EncryptText(string Text,int EncryptKey)
    {
        for (int i=0;i<Text.length();i++)
        {
            Text[i]=char(int(Text[i])+EncryptKey);
        }
        return Text;
    }
    static string DecryptText(string Text,int EncryptKey)
    {
        for (int i=0;i<Text.length();i++)
        {
            Text[i]=char(int(Text[i])-EncryptKey);
        }
        return Text;
    }
    static string NumberToText(int Number)
    {
        if (Number==0)
        {
            return "";
        }
        if (Number>=1 && Number<=19)
        {
            string arrNumber[]={"","One","Two","Three","Four","Five","Six","Seven","Eight","Nine","Ten","Eleven","Twelve","Thirteen","Fourteen","Fifeteen","Sixteen","Seventeen","Eighteen","Nineteen"};
            return (arrNumber[Number] + " ");
        }
        if (Number>=20 && Number<=99)
        {
            string arrNumbers[]={"","","twenty","Thirty","Forty","Fifty","Sixty","Seventy","Eighty","Ninety"};
            return (arrNumbers[Number/10] + " " + NumberToText(Number%10));
        }
        if (Number>=100 && Number<=999)
        {
            return (NumberToText(Number/100) + "Hundred " + NumberToText(Number%100));
        }
        if (Number>=1000 && Number<=999999)
        {
            return (NumberToText(Number/1000) + "Thousand " + NumberToText(Number%1000));
        }
        if (Number>=1000000 && Number<=999999999)
        {
            return (NumberToText(Number/1000000) + "Million " + NumberToText(Number%1000000));
        }
        if (Number>=1000000000 && Number<=999999999999)
        {
            return (NumberToText(Number/1000000000) + "Billion " + NumberToText(Number%1000000000));
        }
    }
};