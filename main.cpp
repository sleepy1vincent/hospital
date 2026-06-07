#include <vector>
#include<iostream>
#include<chrono>
#include<fstream>
#include<thread>
#include <windows.h>
#include "include/doctor.h"
#include "include/patient.h"
#include "include/global.h"
using namespace std;

void wrongorder()
{
    cout<<"指令错误,请重新输入"<<'\n';
}
void saveData() {
    ofstream doctorFile("doctor_data.txt");
    if(!doctorFile) {
        cout << "错误：无法保存数据！\n";
        return;
    }
    for(auto& d : doctor_list) {
        doctorFile << d.name << "|"
                << d.age << "|"
                << d.gender << "|"
                << d.person_num << "|"
                << d.core << "|"
                << d.roomNum << "\n";
    }
        cout << "数据保存成功，共保存 " << doctor_list.size() << " 位医生\n";
        doctorFile.close();
}
void loadData() {
    ifstream doctorinFile("doctor_data.txt");
    if(!doctorinFile) {
        cout << "未找到保存的数据，将创建新数据文件\n";
        return;
    }
      string line;
    while(getline(doctorinFile, line)) {
        if(line.empty()) continue;
        stringstream ss(line);
        string name, gender, core;
        int age, person_num, roomNum;
        getline(ss, name, '|');
        ss >> age; ss.ignore();
        getline(ss, gender, '|');
        ss >> person_num; ss.ignore();
        getline(ss, core, '|');
        ss >> roomNum;
        doctor_list.push_back(doctor(name, age, gender, person_num, core, roomNum));
    }
    doctorinFile.close();
    cout << "数据加载完成，共加载 " << doctor_list.size() << " 位医生\n";
}
string charge_password="123456";
int cho,cho2;
void manage_change()
{
    string oldPassword,newPassword;
    cout<<"请再次输入旧密码"<<'\n';
    cin>>oldPassword;
    if(oldPassword==charge_password)
    {
        cout<<"请输入新密码:"<<"\n";
        cin>>newPassword;
        charge_password=newPassword;
        cout<<"修改成功\n";
    }else
    {
        cout<<"密码错误"<<'\n';
        return;
    }
}
int main() 
{
    patient* pa1=new patient("章",19,"男","101",1001,"未就诊");
    patient_list.push_back(pa1);
    SetConsoleOutputCP(CP_UTF8);  
    SetConsoleCP(CP_UTF8);
    loadData();        
    while(true)
    {
        cout<<"\n======**xx医院系统**======="<<"\n";
        cout<<"1.病人界面        "<<"2.医生界面"<<'\n';
        cout<<"3.管理员界面      "<<"4.退出系统"<<'\n';
        cout<<"=========================="<<'\n';
        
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
            }
            else
            {
                wrongorder();
            }
        }
        
        if(cho==1)
        {
            cout<<"==========================\n";
            cout<<"1.我要挂号       "<<"2.我要查看"<<'\n';
            cout<<"3.我要回诊       "<<'\n';
            cout<<"=========================="<<'\n';
            while(true)
            {
                if(!(cin>>cho2))
                {
                    cout<<"输入错误，请输入数字，且不要加任何东西\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(),'\n');
                    continue;
                }
                if(cho2==1||cho2==2||cho2==3)
                {
                    break;
                }
                else
                {
                    wrongorder();
                }
            }
            if(cho2==1){patient_appoint();}
            else if(cho2==3){patient_again();}
            else if(cho2==2){patient_print();}
        }
        else if(cho==2)
        {
            int chance1 =3;
            string temp;
            doctor* tempdc1=nullptr;
            cout<<"请输入你的三位医号:";
            while(chance1>1)
            {
                if(!(cin>>cho))
                {
                    cout<<"输入错误，请输入数字，且不要加任何东西\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(),'\n');
                    chance1--;
                    continue;
                }
                if(cho<100 || cho>999)
                {
                    chance1--;
                    cout<<"医号格式不正确,请再次尝试,剩余机会:"<<chance1<<'\n';
                }
                else if(doctor_check(cho,temp,tempdc1))
                {
                    if(tempdc1==nullptr) cout<<"医生信息登录错误\n";
                    cout<<"欢迎您,"<<temp<<"医生\n";
                    doctor_internal(tempdc1);
                    break;  // 成功后退出循环
                }
                else
                {
                    chance1--;
                    cout<<"医号输入错误，请再次输入，剩余机会"<<chance1<<'\n';
                }
            }
        }
        else if(cho==3)
        {
            int chance1=3;
            string word;
            cout<<"请输入管理员密码:";
            //进入管理员
            while(cin>>word&&chance1>1)
            {
                if(word==charge_password)
                {
                    cout<<"======管理员界面======="<<'\n';
                    cout<<"1.病人管理界面      "<<"2.医生管理界面      "<<'\n';
                    cout<<"3.修改管理员密码     "<<'\n';
                    cout<<"======================="<<'\n';
                   
                        if(!(cin>>cho2))
                        {
                            cout<<"输入错误，请输入数字，且不要加任何东西\n";
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(),'\n');
                            continue;
                        }
                        if(cho2==1||cho2==2||cho2==3)
                        {
                            break;
                        }
                        else
                        {
                            wrongorder();
                        }
                }
                else
                {
                    chance1--;
                    cout<<"密码错误，剩余机会:"<<chance1<<'\n';
                    if(chance1>0)
                    {
                        cout<<"请重新输入:";
                    }
                }
            }
            //选择系统进入
            if(cho2==1)
            {
                patient_manage();
            }else if(cho2==2)
            {
                doctor_manage();
            }else if(cho2==3)
            {
                manage_change();
            }else
            {
                continue;
            }
        }else if(cho==4)
        {
            int chance2=3;
            string nowpassword;
            cout<<"请输入管理员密码:"<<'\n';
            while(cin>>nowpassword&&chance2>1)
            {
                if(nowpassword==charge_password)
                {
                    cout<<"正在退出.......";
                    saveData();
                    this_thread::sleep_for(chrono::seconds(1));
                    cout<<"再见";
                    return 0;
                }else
                {
                    chance2--;
                    cout<<"密码错误,剩余次数"<<chance2<<'\n';
                }
            }
        }
    }
    saveData();
    return 0;
}