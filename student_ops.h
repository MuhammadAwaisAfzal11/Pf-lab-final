#ifndef STUDENT_OPS_H
#define STUDENT_OPS_H
#include "filehandler.h"
bool validRoll(string roll);
bool validName(string name);
void addStudent();
vector<string> searchByRoll(string roll);
vector<vector<string> > searchByName(string name);
void updateStudent();
void softDelete();
vector<vector<string> > listActiveStudents();
void searchAsYouType();
#endif
