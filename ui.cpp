//
// Created by Elizabet Anna Katrina Isabella Marton on 26.12.2025.
//
#include "texteditorcontents.h"
#include <fstream>
#include <iostream>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

/*void clearscreen(){
    cout << "\033[2J\033[1;1H";
}*/

void mainmenu(vector<string>& savedfiles){
    system("clear");
    cout<<"WELCOME."<<endl;
    cout<<">[1]open file"<<endl<<">[2]New File"<<endl<<">[3]EXIT"<<endl;
    int menuchoice=0;
    cin>>menuchoice;
    cin.ignore();
    if (menuchoice == 1){
        displaysavedfiles(savedfiles);
    }
    if (menuchoice == 2)
    {
        createandeditnewfile( savedfiles);
    }
    else if (menuchoice == 3) exit();
    while (menuchoice <= 0 || menuchoice > 3){
        cout<<"Invalid choice"<<endl;
        cin>>menuchoice;
        cin.ignore();
    };
}

void displaysavedfiles(vector<string>& savedfiles){
    system("clear");
    cout<<"Choose file: "<<endl;
    if (savedfiles.size() == 0){
        cout<<">[1]New file"<<endl<<">[2]EXIT"<<endl;
        int temp;
        cin>>temp;
        cin.ignore();
        if (temp == 1)
        {
            createandeditnewfile( savedfiles);
        }
        else if (temp == 2) mainmenu(savedfiles);
    }
    else{
        for (int i = 0; i < savedfiles.size(); i++){
            cout<<">["<<i+1<<"]"<<savedfiles[i].substr(16)<<endl;
        }
        cout<<">["<<savedfiles.size()+1<<"]EXIT"<<endl;
        int temp=0;
        cin>>temp;
        cin.ignore();
        if (temp == savedfiles.size()+1){
            mainmenu(savedfiles);
        }
        else{
            readfile(savedfiles[temp-1]);
            editfilemenu(savedfiles, savedfiles[temp-1]);
        }
    }
}

void exit(){
    system("clear");
    cout<<"GOODBYE."<<endl;
    exit(0);
}

void editfilemenu(vector<string>& savedfiles, string k){
    int menuchoice=0;
    system("clear");
    cout<<"File menu of FILE: "<<k<<endl;
    readfile(k);
    cout<<endl<<">[1]analysis"<<endl<<">[2]append file"<<endl<<">[3]replace line"<<endl<<">[4]insert line"<<endl<<">[5]delete line"<<endl<<">[6]EXIT"<<endl;
    cin>>menuchoice;
    cin.ignore();
    if (menuchoice == 1)
    {
        fileanalysis(savedfiles, k);
    }
    if (menuchoice == 2){
        system("clear");
        appendfile(savedfiles,k);
    }
    else if (menuchoice == 3)
    {
        system("clear");
        replaceline(savedfiles, k);
    }
    else if (menuchoice == 4)
    {
        system("clear");
        insertline(savedfiles, k);
    }
    else if (menuchoice == 5)
    {
        deleteline(savedfiles, k);
    }
    else if (menuchoice == 6)mainmenu(savedfiles);
    while (menuchoice <= 0 || menuchoice > 6){
        cout<<"Invalid choice"<<endl;
        cin>>menuchoice;
        cin.ignore();
    };
}