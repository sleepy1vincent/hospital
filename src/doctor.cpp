#include<vector>
#include<iostream>
#include<limits>
#include<string>
#include "../include/global.h"
#include "../include/person.h"
#include "../include/patient.h"
#include "../include/doctor.h"
using namespace std;
doctor::doctor(){};
    doctor::doctor(string name,int age,string gender,int person_num,string core,int roomNum):person(name,age,gender),person_num(person_num),core(core),roomNum(roomNum)
    {};
    void doctor::print()
    {
        person::print();
        cout<<"编号："<<this->person_num
        <<"主治方向："<<this->core<<"所在科室: "<<this->roomNum<<'\n';
    }
bool doctor_check(int num,string &temp,doctor* &do1)
{
    for(auto &doctornow:doctor_list)
    {
        if(num==doctornow.person_num)
        {
            temp=doctornow.name;
            do1=&doctornow;
            return 1;
        }
    }
    return 0;
}
void doctor_manage()
{
    int cho;
    cout<<"\n=======xx医院内部医生管理系统========="<<"\n";
    cout<<"1.查看目前医生      "<<"2.增添医生\n";
    cout<<"3.删除医生      "<<"4.退出系统";
    cout<<"\n===================================="<<'\n';
    while(true)
    {
            if(!(cin>>cho))
            {
                cout<<"输入错误，请输入数字，且不要加任何东西\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
                continue;
            }
        if(cho==4||cho==1||cho==2||cho==3)
        {
            break;
        }else
        {
            cout<<"错误的指令,请再次输入"<<'\n';
        }
    }
        if(cho==1)
        {
            if(doctor_list.empty())
            {
                cout<<"当前没有任何医生信息"<<'\n';
            }else
            {
                for(auto& doctornow:doctor_list)
                {
                    doctornow.print();
                }
            }
        }else if(cho==2) // 增添判断是否重复功能
        {
            bool issame=false;
            cout<<"\n======增加新医生.....=========\n";
            string name,gender,core;
            int age,person_num,roomNum;
            cout<<"三位医生编号:"<<'\n';
            while(true)
            {
                if(!(cin>>person_num))
                {
                cout<<"输入错误，请输入数字，且不要加任何东西\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
                continue;
                }else
                {
                    break;
                }
            }
            for(auto &dc1:doctor_list)
            {
                if(dc1.person_num==person_num)
                {
                    issame=true;
                    cout<<"该编号的医生已经存在\n";
                    break;
                }
            }
            if(issame){return;}
            cout<<"请输入名字:"<<'\n';
            cin>>name;
            cout<<"请输入年龄:"<<'\n';
            cin>>age;
            cout<<"请输入性别:"<<'\n';
            cin>>gender;
            cout<<"主治方向:"<<'\n';
            cout<<"目前开设科室:儿科,呼吸道科,皮肤科"<<'\n';
            cin>>core;
            cout<<"房间号"<<'\n';
            cin>>roomNum;
            doctor_list.push_back(doctor(name,age,gender,person_num,core,roomNum));
            cout<<name<<"医生录入成功"<<'\n';
        }else if(cho==3)
        {
            bool found=false;
            int erasenum;
            cout<<"要删除医生的三位医号:"<<'\n';
            while(true)
            {
                if(!(cin>>erasenum))
                {
                cout<<"输入错误，请输入数字，且不要加任何东西\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
                continue;
                }else
                {
                    break;
                }
            }
            for(int i=0;i<doctor_list.size();i++)
            {
                if(doctor_list[i].person_num==erasenum)
                {
                    found=true;
                    doctor_list.erase(doctor_list.begin()+i);
                    break;
                }
            }
            if(found)cout<<"操作成功"<<'\n';
            else cout<<"未找到所要操作对象"<<'\n';
        }
}
void doctor_internal(doctor* a)
{
    
    int cho;
    cout<<"========="<<a->name<<"医生操作系统"<<"==========\n";
    cout<<"1.查看当前患者排序      "<<"2.结束当前就诊\n";
    cout<<"3.下一位患者      "<<"4.要求回诊\n";
    cout<<"5.退出系统     "<<'\n';
    cout<<"===============================================\n";
    while(true)
    {
            if(!(cin>>cho))
            {
                cout<<"输入错误，请输入数字，且不要加任何东西\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
                continue;
            }
        if(cho==1)
        {
            cout<<"目前有"<<a->mypatientList.size()<<"名病人在排队\n";
            if(!a->mypatientList.empty())
            { 
                for(auto nowpatient:a->mypatientList)
                {
                    cout<<nowpatient->name<<" "<<nowpatient->how<<'\n';
                }
            }
            cout<<"========="<<a->name<<"医生操作系统"<<"==========\n";
            cout<<"1.查看当前患者排序      "<<"2.结束当前就诊\n";
            cout<<"3.下一位患者      "<<"4.要求回诊\n";
            cout<<"5.退出系统     "<<'\n';
            cout<<"===============================================\n";
        }else if(cho==2)
        {
            if(a->mypatientList.empty())
            {
                cout<<"未有患者"<<'\n';
            }
            else if(a->mypatientList[0]->how!="就诊中")
            {
                cout<<"当前未有患者在就诊\n";
            }
            else if(!a->mypatientList.empty())
            {
                for(auto it=patient_list.begin();it!=patient_list.end();it++)
                {
                    if((*it)->num==a->mypatientList[0]->num)
                    {
                        patient_list.erase(it);
                        break;
                    }
                }
                delete a->mypatientList[0];
                a->mypatientList.erase(a->mypatientList.begin());
                cout<<"已结束就诊\n";
                cout<<"========="<<a->name<<"医生操作系统"<<"==========\n";
                cout<<"1.查看当前患者排序      "<<"2.结束当前就诊\n";
                cout<<"3.下一位患者      "<<"4.要求回诊\n";
                cout<<"5.退出系统     "<<'\n';
                cout<<"===============================================\n";
            }
        }else if(cho==3)
        {
            if(!a->mypatientList.empty())
            {
                a->mypatientList[0]->how="就诊中";
            }else if(a->mypatientList[0]->how=="就诊中")
            {
                cout<<"请先结束当前病人\n";
            }
            else
            {
                cout<<"当前未有排队中的病人\n";
            }
            cout<<"========="<<a->name<<"医生操作系统"<<"==========\n";
            cout<<"1.查看当前患者排序      "<<"2.结束当前就诊\n";
            cout<<"3.下一位患者      "<<"4.要求回诊\n";
            cout<<"5.退出系统     "<<'\n';
            cout<<"===============================================\n";
        }else if(cho==4)
        {
            if(a->mypatientList.empty())
            {
                cout<<"当前未有患者在就诊\n";
            }
            else if(a->mypatientList[0]->how=="就诊中")
            {
                a->mypatientList[0]->how="待回诊";
                a->mypatientList.erase(a->mypatientList.begin());
            }else
            {
                cout<<"未有患者在就诊\n";
            }
            cout<<"========="<<a->name<<"医生操作系统"<<"==========\n";
            cout<<"1.查看当前患者排序      "<<"2.结束当前就诊\n";
            cout<<"3.下一位患者      "<<"4.要求回诊\n";
            cout<<"5.退出系统     "<<'\n';
            cout<<"===============================================\n";
        }else if(cho==5)
        {
            break;
        }
    }
};