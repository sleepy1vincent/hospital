#pragma once
#include<iostream>
#include<string>
#include<iomanip>
using namespace std;
class person
{
    public:
    string name;
    int age;
    string gender;
    person();
    person(string name,int age,string gender);
    virtual void print();
    virtual ~person(){}
};