#pragma once
#ifndef USER_H
#define USER_H
#include<vector>
#include "../include/person.h"
#include "../include/patient.h"
using namespace std;
class doctor:public person
{
    public:
    int person_num;
    string core;
    int roomNum;
    vector<patient*>mypatientList;
    //bool inWork;
    doctor();
    doctor(string name,int age,string gender,int person_num,string core,int roomNum);
    void print();
};
    //医生管理
    void doctor_manage();
    //检测医生身份
    bool doctor_check(int num,string &temp,doctor* &dc1);
    //医生内部系统
    void doctor_internal(doctor* dc1);
#endif 