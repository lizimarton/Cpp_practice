#include "texteditorcontents.h"
#include <fstream>
#include <iostream>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

vector<string> savedfiles;

int main(){
    system("mkdir -p files_in_editor");
    mainmenu(savedfiles);
}