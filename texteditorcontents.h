//
// Created by Elizabet Anna Katrina Isabella Marton on 26.12.2025.
//

#ifndef OWNTEXTEDITOR_TEXTEDITORCONTENTS_H
#define OWNTEXTEDITOR_TEXTEDITORCONTENTS_H

#include <vector>    // ← ADD THESE TWO LINES
#include <string>
#include <sstream>
using namespace std;

#endif //OWNTEXTEDITOR_TEXTEDITORCONTENTS_H
//ui
void mainmenu(vector<string>& savedfiles);
void exit();
void displaysavedfiles(vector<string>& savedfiles);
//void choosewhichfile(vector<string>& savedfiles);
void editfilemenu(vector<string>& savedfiles, string k);

//fileoperations
void readfile(string k);  // ← Match fileoperations.cpp
void createandeditnewfile(vector<string>& savedfiles);
void appendfile(vector<string>& savedfiles, string k);
void replaceline(vector<string>& savedfiles, string k);
void insertline(vector<string>& savedfiles, string k);
void deleteline(vector<string>& savedfiles, string k);
void fileanalysis(vector<string>& savedfiles, string k);