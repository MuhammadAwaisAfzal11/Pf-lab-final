#include "student_ops.h"

bool isDigitChar(char c){ return c>='0' && c<='9'; }

bool validRoll(string roll){
    if(roll.length()!=10) return false;
    if(roll.substr(0,5)!="BSAI-") return false;
    if(!isDigitChar(roll[5]) || !isDigitChar(roll[6]) || roll[7]!='-' || !isDigitChar(roll[8]) || !isDigitChar(roll[9])) return false;
    return true;
}

bool validName(string name){
    if(name.length()==0) return false;
    for(int i=0;i<(int)name.length();i++) if(isDigitChar(name[i])) return false;
    return true;
}

void addStudent(){
    string roll,name,dept,sem,cgpa;
    cout<<"Enter roll BSAI-YY-XX: "; cin>>roll;
    if(!validRoll(roll)){ cout<<"Invalid roll format.\n"; return; }
    if(rowExists("students.txt",0,roll)){ cout<<"Duplicate roll number.\n"; return; }
    cin.ignore(); cout<<"Enter name: "; getline(cin,name);
    if(!validName(name)){ cout<<"Invalid name.\n"; return; }
    cout<<"Enter department: "; getline(cin,dept);
    cout<<"Enter semester: "; getline(cin,sem);
    cout<<"Enter CGPA: "; getline(cin,cgpa);
    double g=atof(cgpa.c_str()); if(g<0.0 || g>4.0){ cout<<"Invalid CGPA.\n"; return; }
    vector<string> row; row.push_back(roll); row.push_back(name); row.push_back(dept); row.push_back(sem); row.push_back(cgpa); row.push_back("active");
    appendTXT("students.txt",row); cout<<"Student added.\n";
}

vector<string> searchByRoll(string roll){ return findRow("students.txt",0,roll); }

vector<vector<string> > searchByName(string name){
    vector<vector<string> > rows=readTXT("students.txt"), ans;
    for(int i=0;i<(int)rows.size();i++) if(rows[i].size()>1 && rows[i][1].find(name)!=string::npos) ans.push_back(rows[i]);
    return ans;
}

void updateStudent(){
    string roll; cout<<"Enter roll to update: "; cin>>roll;
    vector<string> header=getHeader("students.txt"); vector<vector<string> > rows=readTXT("students.txt"); int index=-1;
    for(int i=0;i<(int)rows.size();i++) if(rows[i][0]==roll) index=i;
    if(index==-1){ cout<<"Student not found.\n"; return; }
    cout<<"Field: 1 Name, 2 Department, 3 Semester, 4 CGPA, 5 Status: "; int f; cin>>f; cin.ignore();
    if(f<1 || f>5){ cout<<"Invalid field.\n"; return; }
    string val; cout<<"Enter new value: "; getline(cin,val);
    rows[index][f]=val; writeTXT("students.txt",header,rows); cout<<"Student updated.\n";
}

void softDelete(){
    string roll; cout<<"Enter roll to soft delete: "; cin>>roll;
    vector<string> header=getHeader("students.txt"); vector<vector<string> > rows=readTXT("students.txt");
    for(int i=0;i<(int)rows.size();i++) if(rows[i][0]==roll){ rows[i][5]="inactive"; writeTXT("students.txt",header,rows); cout<<"Student set inactive.\n"; return; }
    cout<<"Student not found.\n";
}

vector<vector<string> > listActiveStudents(){
    vector<vector<string> > rows=readTXT("students.txt"), active;
    for(int i=0;i<(int)rows.size();i++) if(rows[i].size()>5 && rows[i][5]=="active") active.push_back(rows[i]);
    for(int i=0;i<(int)active.size()-1;i++){
        int min=i; for(int j=i+1;j<(int)active.size();j++) if(active[j][0]<active[min][0]) min=j;
        if(min!=i){ vector<string> t=active[i]; active[i]=active[min]; active[min]=t; }
    }
    return active;
}

void searchAsYouType(){
    string prefix=""; char ch;
    cout<<"Type characters to filter names. Enter # to stop.\n";
    while(true){
        cout<<"Current prefix ["<<prefix<<"] next char: "; cin>>ch;
        if(ch=='#') break; prefix+=ch;
        vector<vector<string> > rows=readTXT("students.txt"), found;
        for(int i=0;i<(int)rows.size();i++) if(rows[i].size()>1 && rows[i][1].length()>=prefix.length() && rows[i][1].substr(0,prefix.length())==prefix) found.push_back(rows[i]);
        printRows(getHeader("students.txt"),found);
    }
}
