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
fstream file;


void readfile(string k){
    file.open(k,ios::in);
    if (file.is_open())
    {
        string line;
        while (getline(file,line))
        {
            cout<<line<<endl;
        }
        file.close();
    }
    else cout<<"file could not be opened"<<endl;
}


void createandeditnewfile(vector<string>& savedfiles){
    system ("clear");
    string k;
    cout<<"FILE NAME: ";
    getline(cin,k);
    k="files_in_editor/"+k;
    savedfiles.push_back(k);
    cout<<endl<<"type '*QUIT*' to exit editor"<<endl;
    file.open(k,ios::out);
    if (file.is_open())
    {
        vector<string> lines;
        string line;
        while (getline(cin,line) && line!="*QUIT*")
        {
            lines.push_back(line);
        }
        for (int i = 0; i < lines.size(); i++)
            file<<lines[i]<<endl;
        file.close();
        cout<<endl<<"FILE CLOSED"<<endl;
        cout<<"EXIT TO MAIN MENU?"<<endl<<">[1]edit file menu"<<endl<<">[2]exit to main menu"<<endl;
        int choice;
        cin>>choice;
        if (choice == 1) editfilemenu(savedfiles,k);
        else if (choice == 2) mainmenu(savedfiles);
    }
}

void vectorintofile(string k)
{
    file.open(k,ios::out);
    if (file.is_open())
    {
        vector<string> lines;
        for (int i = 0; i < lines.size(); i++)
            file<<lines[i]<<endl;
        file.close();
    }
    else cout<<"file could not be saved"<<endl;
}


void appendfile(vector<string>& savedfiles, string k){
    system("clear");
    cout<<"appending FILE: "<<k<<endl;
    readfile(k);
    cout<<endl<<"type what you want to add:"<<endl;
    file.open(k,ios::app);
    if (file.is_open())
    {
        string line;
        while (getline(cin,line) && line!="*QUIT*")
        {
            file<<line<<endl;
        }
        file.close();
        cout<<"FILE NAME: "<<k<<" appended"<<endl;
        readfile(k);
        editfilemenu(savedfiles, k);
    }
    else {cout<<"file could not be opened"<<endl; editfilemenu(savedfiles, k);}
}

void replaceline(vector<string>& savedfiles, string k){
    system("clear");
    cout<<"replacing line in: "<<k<<endl;
    readfile(k);
    while (true){
        cout<<endl<<"give line index to replace.. (or '*QUIT*') "<<endl;
        string j; string newline;
        getline(cin,j);
        if (j == "*QUIT*") editfilemenu(savedfiles, k);

        int jnum = stoi(j);

        cout<<"type newline.. (or '*QUIT*')"<<endl;
        getline(cin,newline);
        if (newline == "*QUIT*")editfilemenu(savedfiles, k);
        else{
            file.open(k,ios::in);
            if (file.is_open()){
                vector<string> lines;
                string line;
                while (getline(file,line)) lines.push_back(line);
                file.close();

                lines.erase(lines.begin()+jnum);
                lines.insert(lines.begin()+jnum,newline);

                file.open(k,ios::out);
                if (file.is_open()){
                    for (int i = 0; i < lines.size(); i++)
                        file<<lines[i]<<endl;
                    file.close();
                    cout<<endl<<"file closed"<<endl<<endl;
                    cout<<"FILE NAME: "<<k<<endl;
                    readfile(k);
                }
                else cout<<"file could not be saved"<<endl;

            }
            else cout<<"file could not be opened"<<endl;




        }
    }
}

void insertline(vector<string>& savedfiles, string k)
{
    system("clear");
    readfile(k);
    cout<<endl<<"where do you want to insert a line? [index] (or '*QUIT*')"<<endl;
    vector<string> lines;
    string j; string newline;
    getline(cin,j);

    if (j == "*QUIT*") editfilemenu(savedfiles, k);

    int jnum = stoi(j);
    cout<<"type newline.. (or '*QUIT*')"<<endl;
    getline(cin,newline);

    if (newline == "*QUIT*")editfilemenu(savedfiles, k);

    file.open(k,ios::in);
    if (file.is_open()){
        vector<string> lines;
        string line;
        while (getline(file,line)) lines.push_back(line);
        file.close();
        lines.insert(lines.begin()+jnum,newline);
        file.open(k,ios::out);
        if (file.is_open())
        {
            for (int i = 0; i < lines.size(); i++)
                file<<lines[i]<<endl;
            file.close();
            cout<<"FILE NAME: "<<k<<" updated"<<endl;
            readfile(k);
            editfilemenu(savedfiles, k);
        }
    }
    else {cout<<"file could not be opened"<<endl; editfilemenu(savedfiles, k);}
}

void deleteline(vector<string>& savedfiles, string k)
{
    system("clear");
    readfile(k);
    cout<<endl<<"which line do you want to delete? [index] (or '*QUIT*')"<<endl;
    vector<string> lines;
    string j;
    getline(cin,j);
    cout<<"Are you sure you want to delete line["<<j<<"]? (y/n)"<<endl;
    string YorN;
    cin>>YorN;
    cin.ignore();
    if (YorN == "y")
    {
        if (j == "*QUIT*") editfilemenu(savedfiles, k);
        int jnum = stoi(j);
        file.open(k,ios::in);
        if (file.is_open()){
            vector<string> lines;
            string line;
            while (getline(file,line)) lines.push_back(line);
            file.close();
            lines.erase(lines.begin()+jnum);
            file.open(k,ios::out);
            if (file.is_open())
            {
                for (int i = 0; i < lines.size(); i++)
                    file<<lines[i]<<endl;
                file.close();
                cout<<"FILE NAME: "<<k<<" updated"<<endl;
                readfile(k);
                editfilemenu(savedfiles, k);
            }
        }
        else {cout<<"file could not be opened"<<endl; editfilemenu(savedfiles, k);}

    }
    else if (YorN == "*QUIT*") editfilemenu(savedfiles, k);
    else deleteline(savedfiles, k);
}

void fileanalysis(vector<string>& savedfiles, string k)
{
    system("clear");
    cout<<"Analysis menu of FILE: "<<k<<endl;
    readfile(k);
    cout<<">[1]character count"<<endl<<">[2]word count"<<endl<<">[3]line count"<<endl<<">[4]specific word counter"<<endl<<">[5]exit analysis"<<endl;
    int menuchoice;
    cin>>menuchoice;
    cin.ignore();
    vector<string> lines;
    file.open(k,ios::in);
    if (file.is_open())
    {
        string line;
        while (getline(file, line))
        {
            lines.push_back(line);
        }
        file.close();
    }

    vector<char> totalchar;

    if (menuchoice == 1){
        totalchar.clear();
        for (int i = 0; i < lines.size(); i++){
            for (int j = 0; j < lines[i].size(); j++) totalchar.push_back(lines[i][j]);
        }
        system("clear");
        cout<<"FILE: "<<k<<endl;
        readfile(k);
        cout<<endl<<"CHARACTER COUNT: "<<totalchar.size()<<endl;
        cout<<endl<<">[1]exit to analysis menu"<<endl;
        int temp;
        cin>>temp;
        cin.ignore();
        if (temp == 1) fileanalysis(savedfiles, k);
    };
    if (menuchoice == 2)
    {
        int wordcount= 0;
        system("clear");
        for (int i = 0; i < lines.size(); i++)
        {
            istringstream iss(lines[i]);
            string word;
            while (iss >> word) wordcount++;
        }

        cout<<"FILE: "<<k<<endl;
        readfile(k);
        cout<<endl<<"WORD COUNT: "<<wordcount<<endl;
        cout<<endl<<">[1]exit to analysis menu"<<endl;
        int temp;
        cin>>temp;
        cin.ignore();
        if (temp == 1) fileanalysis(savedfiles, k);
    };
    if (menuchoice == 3){
        system("clear");
        cout<<"FILE: "<<k<<endl;
        readfile(k);
        cout<<endl<<"LINE COUNT: "<<lines.size()<<endl;
        cout<<endl<<">[1]exit to analysis menu"<<endl;
        int temp;
        cin>>temp;
        cin.ignore();
        if (temp == 1) fileanalysis(savedfiles, k);
    };
    word_count_start:
    if (menuchoice == 4)
    {
        system("clear");
        totalchar.clear();
        for (int i = 0; i < lines.size(); i++){
            for (int j = 0; j < lines[i].size(); j++) totalchar.push_back(lines[i][j]);
        }
        cout<<"FILE: "<<k<<endl;
        readfile(k);
        cout<<endl<<"Type word to count occurences"<<endl;
        int wordcounter = 0;
        string word;
        cin>>word;
        cin.ignore();

        for (int i = 0; i+word.size()<= totalchar.size(); i++){
            bool match = true;
            for (int j=0; j<word.size(); j++){
                if (totalchar[i+j] != word[j])
                {
                    match = false;
                    break;
                }
            }
            if (match) wordcounter++;
        }
        system("clear");
        cout<<"FILE: "<<k<<endl;
        readfile(k);
        cout<<endl<<word<<" COUNTER: "<<wordcounter<<endl;
        cout<<endl<<">[1]count another word"<<endl<<">[2]exit to analysis menu"<<endl;
        int temp;
        cin>>temp;
        cin.ignore();
        if (temp ==1) goto word_count_start;
        if (temp == 2) fileanalysis(savedfiles, k);
    };
    if (menuchoice == 5) editfilemenu(savedfiles, k);
}



/*

void createandopenfile()
{
    file.open("test.txt",ios::out);

    if (file.is_open())
    {
        file<<"hiya first file"<<endl;
        file<<"line 2 in fstream lolol"<<endl;
        file.close();
        cout<<"file created and edited"<<endl;
    }
    else
    {
        cout<<"could not open file"<<endl;
    }
}
void readfile()
{
    file.open("test.txt",ios::in);
    if (file.is_open())
    {
        string line;
        while (getline(file,line))
        {
            cout<<line<<endl;
        }
        file.close();
    }
}
void addtoendoffile()
{
    file.open("test.txt",ios::app);
    if (file.is_open())
    {
        file<<"hiya second reopening"<<endl;
        file<<"does this still work??"<<endl;
        file.close();
        cout<<"file edited and closed"<<endl;
    }
}
void editlinewithvector()
{
    file.open("test.txt",ios::in);
    if (file.is_open())
    {
        string line;
        while (getline(file, line))
        {
            lines.push_back(line);
        }
        file.close();
        for (int i = 0; i < lines.size(); i++)
        {
            if (lines[i] == "line 2 in fstream lolol")
            {
                lines[i]="line 2 updated";
                break;
            }
        }
    }
}
void readvectorintofile()
{
    file.open("test.txt",ios::out);
    if (file.is_open())
    {
        for (int i = 0; i < lines.size(); i++)
            file<<lines[i]<<endl;
        file.close();
        cout<<"file reedited and closed"<<endl;
    }
}
void linecount()
{
    cout<<endl<<"lines in text.txt: "<<lines.size()<<endl;
}
void charcount()
{
    for (int i = 0; i < lines.size(); i++)
    {
        for (int j = 0; j < lines[i].size(); j++)
            totalchar.push_back(lines[i][j]);
    }

    for (int i = 0; i < totalchar.size(); i++)
    {
        cout<<totalchar[i];
    }
    cout<<endl;
    cout<<"total characters: "<<totalchar.size()<<endl;
}
void hiyacount(){
    int hiyacounter = 0;

    for (int i = 0; i < totalchar.size(); i++)
    {
        if (totalchar[i] == 'h'&&totalchar[i+1] == 'i'&&totalchar[i+2] == 'y'&&totalchar[i+3] == 'a')
        {
            hiyacounter++;
        }
    }

    cout<<"hiya counter: "<<hiyacounter<<endl;
}
void vectorsurgery()
{
    lines.erase(lines.begin()+1);
    lines.insert(lines.begin()+2,"newline 3!!");
}
void userreplaceline()
{
    while (true)
    {
        cout<<endl<<"give line index to replace.. (or 'quit') "<<endl;
        string j; string newline;
        getline(cin,j);
        if (j == "quit")
        {
            cout<<endl<<"EXITING.."<<endl<<endl;
            break;
        }
        int jnum = stoi(j);

        cout<<"type newline.. "<<endl;
        getline(cin,newline);
        if (newline != "quit")
        {
            lines.erase(lines.begin()+jnum);
            lines.insert(lines.begin()+jnum,newline);
            file.open("test.txt",ios::out);
            if (file.is_open())
            {
                for (int i = 0; i < lines.size(); i++)
                    file<<lines[i]<<endl;
                file.close();
                cout<<endl<<"file edited and closed"<<endl<<endl;

                file.open("test.txt",ios::in);
                if (file.is_open())
                {
                    string line;
                    while (getline(file,line))
                    {
                        cout<<line<<endl;
                    }
                    file.close();
                }
            }
        }
    }
}
void backupfile()
 */