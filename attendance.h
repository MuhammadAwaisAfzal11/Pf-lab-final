#ifndef ATTENDANCE_H
#define ATTENDANCE_H

// ================= REQUIRED LIBRARIES =================
#include <iostream>
#include <vector>
#include <string>

using namespace std;

// ================= PROJECT FILES =================
#include "filehandler.h"
#include "course_ops.h"

// ================= FUNCTION DECLARATIONS =================

// Mark attendance for a course
void markAttendance();

// Calculate attendance percentage of a student
double getAttendancePct(string roll, string courseCode);

// Get list of students with attendance less than 75%
vector<vector<string>> getShortageList();

// Undo last attendance session
bool undoLastSession();

// Print attendance sheet for a specific day
void printDailySheet();

#endif
