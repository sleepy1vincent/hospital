#include<iomanip>
#include<iostream>
#include<limits>
#include<string>
#include "../include/person.h"
#include "../include/global.h"
using namespace std;
int cho1;
    patient::patient(){
    };
    patient::patient(string name,int age,string gender,string num,int which,string how="未就诊"):person(name,age,gender),
    num(num),whichRoom(which),how(how){}
    void patient::print()
    {
        person::print();
        cout<<"当前编号："<<num;
        if(whichRoom==000)
        {
            cout<<"未分配科室，请联系工作人员"<<'\n';
        }else
        {
            cout<<"前往科室："<<whichRoom<<'\n';
        }
        cout<<"当前状态"<<how<<'\n';
    }
//病人管理系统的实现
void patient_manage()
{
    int cho;
    cout<<"\n========病人管理系统========\n";
    cout<<"1.查看目前病人     "<<"2.修改病人信息(不支持修改病号)\n";
    cout<<"3.删除病人      "<<"4.退出系统\n";
    cout<<"==============================\n";
    while(true)
    {
            if(!(cin>>cho))
            {
                cout<<"输入错误，请输入数字，且不要加任何东西\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
                continue;
            }
        if(cho==1||cho==2||cho==3||cho==4)
        {
            break;
        }else
        {
            cout<<"指令错误"<<'\n';
        }
    }
    if(cho==1)
    {
        if(patient_list.empty())
        {
            cout<<"当前没有病人信息\n";
        }else
        {
            for(auto nowpatient:patient_list)
            {
                nowpatient->print();
            }
        }
    }else if(cho==2)
    {
        bool found=false;
        string change_num;
        cout<<"请输入要修改病人的三位病号:";
        cin>>change_num;
        for(auto& nowpatient:patient_list)
        {
            int cho2;
            if(nowpatient->num==change_num)
            {
                found=true;
                cout<<"==========请选择要修改:========\n";
                cout<<"1.姓名     "<<"2.性别\n";
                cout<<"3.年龄     "<<"4.前往科室\n";
                cout<<"5.就诊状态      "<<"6.退出\n";
                cout<<"==============================\n";
                while(cin>>cho2)
                {
                    if(cho2==1)
                    {
                        string newname;
                        cout<<"请输入新名字:";
                        cin>>newname;
                        nowpatient->name=newname;
                        cout<<"修改成功,取消修改输入6"<<'\n';
                    }else if(cho2==2)
                    {
                        if(nowpatient->gender=="男")
                        {
                            nowpatient->gender="女";
                        }else
                        {
                            nowpatient->gender="男";
                        }
                        cout<<"性别修改成功,取消修改输入6,当前为"<<nowpatient->gender<<'\n';
                    }else if(cho2==3)
                    {
                        int newage;
                        cout<<"请输入新年龄\n";
                        cin>>newage;
                        nowpatient->age=newage;
                        cout<<"修改成功,取消修改输入6"<<'\n';
                    }else if(cho2==4)
                    {
                        int newroom;
                        cout<<"请输入新地点\n";
                        while(true)
                        {
                            if(!(cin>>newroom))
                            {
                                cout<<"输入错误，请输入数字，且不要加任何东西\n";
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(),'\n');
                                continue;
                            }
                        }
                        nowpatient->whichRoom=newroom;
                        cout<<"修改成功,取消修改输入6"<<'\n';
                    }else if(cho2==5)
                    {
                        string newhow;
                        cout<<"当前状态"<<nowpatient->how<<'\n';
                        cout<<"修改选项为: 未就诊,就诊中,待回诊\n";
                        cout<<"输入b退出\n";
                        while(cin>>newhow)
                       { 
                            if(newhow==nowpatient->how)
                            {
                                cout<<"与旧状态一致,修改失败\n";
                                cout<<"请重新输入\n";
                            }else if(newhow=="未就诊"||newhow=="就诊中"||newhow=="待回诊")
                            {
                                nowpatient->how=newhow;
                                cout<<"修改成功,取消修改输入6\n";
                                break;
                            }else if(newhow=="b")
                            {
                                cout<<"==========请选择要修改:========\n";
                                cout<<"1.姓名     "<<"2.性别\n";
                                cout<<"3.年龄     "<<"4.前往科室\n";
                                cout<<"5.就诊状态      "<<"6.退出\n";
                                cout<<"==============================\n";
                                break;
                            }
                            else
                            {
                                cout<<"未有该状态\n";
                                cout<<"请重新输入\n";
                            }
                        }
                    }else if(cho2==6)
                    {
                        break;
                    }else
                    {
                        cout<<"错误指令\n";
                    }
                }
                break;
            }
        }
        if(!found){cout<<"未找到该人\n";}
    }else if(cho==3)
    {
        bool found=false;
        string patientnum;
        cout<<"请输入三位病号";
        cin>>patientnum;
        for(auto it=patient_list.begin();it!=patient_list.end();it++)
        {
            if((*it)->num==patientnum)
            {
                found=true;
                patient_list.erase(it);
                break;
            }
        }
        if(!found){cout<<"未找到此人"<<'\n';}
        else{cout<<"删除成功"<<'\n';}
    }
}
//挂号系统实现 +
void patient_appoint()
{
    cout<<"=====挂号系统======"<<'\n';
    cout<<"1.呼吸道科      "<<"2.皮肤科"<<'\n';
    cout<<"3.儿科      "<<'\n';
    cout<<"==================\n";
    while(true)
    {
            if(!(cin>>cho1))
            {
                cout<<"输入错误，请输入数字，且不要加任何东西\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
                continue;
            }
        if(cho1==1||cho1==2||cho1==3)
        {
            break;
        }else
        {
            cout<<"指令错误，请重新输入"<<'\n';
        }
    }
    if(cho1==1)
    {
        string name,gender,num;
        int age,which=000;
        cout<<"请输入您的姓名"<<'\n';
        cin>>name;
        cout<<"请输入您的性别"<<'\n';
        cin>>gender;
        cout<<"请输入您的三位病历号"<<'\n';
        while(cin>>num)
        {
            if(num.size()==3)
            {
                break;
            }else
            {
                cout<<"格式错误，请重新输入\n";
            }
        }
        cout<<"请输入您的年龄"<<'\n';
        while(true)
        {
            if(!(cin>>age)||age<0||age>200)
            {
                cout<<"输入错误，请输入正确数字，且不要加任何东西\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
                continue;
            }else
            {
                break;
            }
        }
        //寻找所对应科室中，病人最少的医生-----优化方向 1.维护一个有顺序的储存(或者二叉搜索树) 2.人数较少时直接输出科室
        int num_min=3000; //初始化最小值
        doctor* tagerdoctor=nullptr;
        if(doctor_list.empty()){cout<<"很抱歉,当前没有医生值班\n";return;}
        for(auto& doctornow:doctor_list)
        {
            if(doctornow.core!="呼吸道科")continue;
            if(num_min>doctornow.mypatientList.size())
            {
                num_min=doctornow.mypatientList.size();
                which=doctornow.roomNum;
                tagerdoctor=&doctornow;
            }
        }
        if(which==000){cout<<"很抱歉，当前科室没有医生值班\n";return;}
        patient* pa1=new patient (name,age,gender,num,which);
        //cout<<"地址"<<tagerdoctor<<'\n';
        cout<<"所分配房间"<<which<<'\n';
        cout<<"挂号成功，正在返回系统...."<<'\n';
        patient_list.push_back(pa1);
        tagerdoctor->mypatientList.push_back(pa1);
    }else if(cho1==2)
    {
        string name,gender,num;
        int age,which=000;
        cout<<"请输入您的姓名"<<'\n';
        cin>>name;
        cout<<"请输入您的性别"<<'\n';
        cin>>gender;
        cout<<"请输入您的病历号"<<'\n';
        while(cin>>num)
        {
            if(num.size()==3)
            {
                break;
            }else
            {
                cout<<"格式错误，请重新输入\n";
            }
        }
        cout<<"请输入您的年龄"<<'\n';
        while(true)
        {
            if(!(cin>>age)||age<0||age>200)
            {
                cout<<"输入错误，请输入正确数字，且不要加任何东西\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
                continue;
            }else
            {
                break;
            }
        }
        //寻找所对应科室中，病人最少的医生-----优化方向 1.维护一个有顺序的储存(或者二叉搜索树) 2.人数较少时直接输出科室
        int num_min=3000; //初始化最小值
        doctor* tagerdoctor=nullptr;
        if(doctor_list.empty()){cout<<"很抱歉,当前没有医生值班\n";return;}
        for(auto& doctornow:doctor_list)
        {
            if(doctornow.core!="皮肤科")continue;
            if(num_min>doctornow.mypatientList.size())
            {
                num_min=doctornow.mypatientList.size();
                which=doctornow.roomNum;
                tagerdoctor=&doctornow;
            }
        }
                if(which==000){cout<<"很抱歉，当前科室没有医生值班\n";return;}
        patient* pa1=new patient(name,age,gender,num,which);
        cout<<"所分配房间"<<which<<'\n';
        cout<<"挂号成功，正在返回系统...."<<'\n';
        patient_list.push_back(pa1);
        tagerdoctor->mypatientList.push_back(pa1);
    }else if(cho1==3)
    {
        string name,gender,num;
        int age,which=000;
        cout<<"请输入您的姓名"<<'\n';
        cin>>name;
        cout<<"请输入您的性别"<<'\n';
        cin>>gender;
        cout<<"请输入您的病历号"<<'\n';
        while(cin>>num)
        {
            if(num.size()==3)
            {
                break;
            }else
            {
                cout<<"格式错误，请重新输入\n";
            }
        }
        cout<<"请输入您的年龄"<<'\n';
        while(true)
        {
            if(!(cin>>age)||age<0||age>200)
            {
                cout<<"输入错误，请输入正确数字，且不要加任何东西\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
                continue;
            }else
            {
                break;
            }
        }
        //寻找所对应科室中，病人最少的医生-----优化方向 1.维护一个有顺序的储存(或者二叉搜索树) 2.人数较少时直接输出科室
        int num_min=3000; //初始化最小值
        doctor* tagerdoctor=nullptr;
        if(doctor_list.empty()){cout<<"很抱歉,当前没有医生值班\n";return;}
        for(auto& doctornow:doctor_list)
        {
            if(doctornow.core!="儿科")continue;
            if(num_min>doctornow.mypatientList.size())
            {
                num_min=doctornow.mypatientList.size();
                which=doctornow.roomNum;
                tagerdoctor=&doctornow;
            }
        }
        if(which==000){cout<<"很抱歉，当前科室没有医生值班\n";return;}
        patient* pa1=new patient(name,age,gender,num,which);
        cout<<"所分配房间"<<which<<'\n';
        cout<<"挂号成功，正在返回系统...."<<'\n';
        patient_list.push_back(pa1);
        tagerdoctor->mypatientList.push_back(pa1);
    }
}
//打印个人信息
void patient_print()
{
    bool found=false;
    string panum;
    patient p1;
    cout<<"您的病号是："<<'\n';
    while(cin>>panum)
        {
            if(panum.size()==3)
            {
                break;
            }else
            {
                cout<<"格式错误，请重新输入\n";
            }
        }
    for(auto nowpatient:patient_list)
    {
        if(nowpatient->num==panum)
        {
            p1=*nowpatient;
            found=true;
            break;
        }
    }
    if(!found){cout<<"未挂号|输入错误"<<'\n';}
    else{p1.print();}
};
//回诊系统
void patient_again()
{
    bool found=false;
    bool found1=false;
    string patientnum;
    cout<<"请输入病号\n";
    while(cin>>patientnum)
        {
            if(patientnum.size()==3)
            {
                break;
            }else
            {
                cout<<"格式错误，请重新输入\n";
            }
        }
    for(auto &nowpatient:patient_list)
    {
        patient* pa1=nowpatient;
        if(nowpatient->num==patientnum)
        {
            found=true;
            if(nowpatient->how=="待回诊")
            {
                for(auto &doctornow:doctor_list)
                {
                    if(doctornow.roomNum==nowpatient->whichRoom)
                    {
                        doctornow.mypatientList.push_back(pa1);
                        cout<<"回诊成功\n";
                    }
                }
            }else
            {
                cout<<"无需回诊，您当前状态是"<<nowpatient->how<<'\n';
            }
            break;
        }
    }
    if(!found){cout<<"未找到您的信息,请前往挂号\n";}
};