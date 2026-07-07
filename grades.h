#ifndef GRADES_H
#define GRADES_H
#include "filehandler.h"
#include "student_ops.h"
#include "attendance.h"
struct Stats{ double highest; double lowest; double mean; double median; };
void enterMarks();
double bestThreeOfFive(double q[], int n);
double computeWeightedTotal(double quiz, double asgn, double mid, double final_);
string getLetterGrade(double total);
double gradePoint(string letter);
double computeGPA(string roll, string semester);
Stats computeClassState(vector<double> values);
string applyAttendancePenalty(string roll, string course, string grade);
#endif
