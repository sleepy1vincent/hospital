#include<iostream>
#include<string>
#include<iomanip>
#include "../include/person.h"
using namespace std;
    person::person(){};
    person::person(string name,int age,string gender):age(age),gender(gender),name(name){}
    void person::print()
    {
        cout<<setw(10)<<"基本信息:"
        <<setw(7)<<"名字："<<name
        <<setw(7)<<"年龄："<<age
        <<setw(7)<<"性别："<<gender;
        cout<<'\n';
    }