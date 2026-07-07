#ifndef FEE_TRACKER_H
#define FEE_TRACKER_H
#include "filehandler.h"
#include "student_ops.h"
bool validDate(string d);
void recordPayment();
double computeLateFine(string roll, string semester);
int daysBetween(string d1, string d2);
void generateReceipt();
vector<vector<string> > getDefaulters();
#endif
