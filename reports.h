#ifndef REPORTS_H
#define REPORTS_H
#include "grades.h"
#include "attendance.h"
#include "fee_tracker.h"
void printMeritList();
void printAttendanceDefaulters();
void printFeeDefaulters();
void printSemesterResult();
void printDepartmentSummary();
void exportReportToFile();
#endif
