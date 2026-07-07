#ifndef COURSE_OPS_H
#define COURSE_OPS_H
#include "filehandler.h"
#include "student_ops.h"
enum EnrollResult { ENROLL_SUCCESS, STUDENT_INACTIVE, COURSE_NOT_FOUND, COURSE_FULL, ALREADY_ENROLLED, CREDIT_LIMIT_EXCEEDED, PREREQ_NOT_PASSED };
string enrollResultMessage(EnrollResult r);
EnrollResult enrollStudent(string roll, string course, string semester);
void enrollStudentMenu();
void dropCourse();
int courseCredits(string course);
int getCreditLoad(string roll, string semester);
bool checkPrerequisite(string roll, string courseCode);
vector<vector<string> > listEnrolledStudents(string courseCode);
#endif
