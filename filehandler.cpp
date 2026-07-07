#include "filehandler.h"

vector<string> parseCSVLine(string line){
    vector<string> row; string field=""; bool inQuotes=false;
    for(int i=0;i<(int)line.length();i++){
        char c=line[i];
        if(c=='"') inQuotes=!inQuotes;
        else if(c==',' && !inQuotes){ row.push_back(field); field=""; }
        else field+=c;
    }
    row.push_back(field); return row;
}

string makeCSVLine(vector<string> row){
    string line="";
    for(int i=0;i<(int)row.size();i++){
        bool comma=false;
        for(int j=0;j<(int)row[i].length();j++) if(row[i][j]==',') comma=true;
        if(comma) line += "\"" + row[i] + "\""; else line += row[i];
        if(i!=(int)row.size()-1) line += ",";
    }
    return line;
}

vector<string> getHeader(string filename){
    ifstream file(filename.c_str()); string line; vector<string> header;
    if(file && getline(file,line)) header=parseCSVLine(line);
    file.close(); return header;
}

vector<vector<string> > readTXT(string filename){
    vector<vector<string> > rows; ifstream file(filename.c_str()); string line; bool first=true;
    if(!file){ cout<<"File open error: "<<filename<<endl; return rows; }
    while(getline(file,line)){
        if(first){ first=false; continue; }
        if(line.length()>0 && line[line.length()-1]=='\r') line=line.substr(0,line.length()-1);
        if(line.length()>0) rows.push_back(parseCSVLine(line));
    }
    file.close(); return rows;
}

void writeTXT(string filename, vector<string> header, vector<vector<string> > rows){
    ofstream file(filename.c_str());
    file<<makeCSVLine(header)<<endl;
    for(int i=0;i<(int)rows.size();i++) file<<makeCSVLine(rows[i])<<endl;
    file.close();
}

void appendTXT(string filename, vector<string> row){
    ofstream file(filename.c_str(), ios::app); file<<makeCSVLine(row)<<endl; file.close();
}

vector<string> findRow(string filename, int colIndex, string value){
    vector<vector<string> > rows=readTXT(filename); vector<string> empty;
    for(int i=0;i<(int)rows.size();i++) if(colIndex<(int)rows[i].size() && rows[i][colIndex]==value) return rows[i];
    return empty;
}

bool rowExists(string filename, int colIndex, string value){ return findRow(filename,colIndex,value).size()>0; }

void printRows(vector<string> header, vector<vector<string> > rows){
    for(int i=0;i<(int)header.size();i++) cout<<left<<setw(18)<<header[i]; cout<<endl;
    for(int i=0;i<(int)header.size()*18;i++) cout<<"-"; cout<<endl;
    for(int r=0;r<(int)rows.size();r++){ for(int c=0;c<(int)rows[r].size();c++) cout<<left<<setw(18)<<rows[r][c]; cout<<endl; }
}
