#ifndef FILEHANDLER_H
#define FILEHANDLER_H
#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <string>
using namespace std;

vector<string> parseCSVLine(string line);
string makeCSVLine(vector<string> row);
vector<string> getHeader(string filename);
vector<vector<string> > readTXT(string filename);
void writeTXT(string filename, vector<string> header, vector<vector<string> > rows);
void appendTXT(string filename, vector<string> row);
vector<string> findRow(string filename, int colIndex, string value);
bool rowExists(string filename, int colIndex, string value);
void printRows(vector<string> header, vector<vector<string> > rows);

#endif
