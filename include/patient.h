#pragma once
#include<iomanip>
#include<iostream>
#include<string>
#include "person.h"
using namespace std;
class patient:public person
{
    public:
    string num;
    string how;
    int whichRoom=000;
    patient(string p_name,int p_age,string p_gender,string p_num,int p_which,string p_how);
    patient();
    void print();
};
//病人管理系统
void patient_manage();
//挂号系统
void patient_appoint();
//回诊系统
void patient_again();
//输出信息
void patient_print();