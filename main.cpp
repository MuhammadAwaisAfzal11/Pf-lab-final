#include <iostream>
#include "filehandler.h"
#include "student_ops.h"
#include "course_ops.h"
#include "attendance.h"
#include "grades.h"
#include "fee_tracker.h"
#include "reports.h"
using namespace std;

void studentMenu(){
    int ch; do{
        cout<<"\n--- Student Menu ---\n1 Add\n2 Search Roll\n3 Search Name\n4 Update\n5 Soft Delete\n6 List Active\n7 Search As You Type\n0 Back\nChoice: "; cin>>ch;
        if(ch==1) addStudent();
        else if(ch==2){ string r; cout<<"Roll: ";cin>>r; vector<string> row=searchByRoll(r); vector<vector<string> > rows; if(row.size()) rows.push_back(row); printRows(getHeader("students.txt"),rows); }
        else if(ch==3){ string n; cout<<"Name text: ";cin>>n; printRows(getHeader("students.txt"),searchByName(n)); }
        else if(ch==4) updateStudent();
        else if(ch==5) softDelete();
        else if(ch==6) printRows(getHeader("students.txt"),listActiveStudents());
        else if(ch==7) searchAsYouType();
    }while(ch!=0);
}
void courseMenu(){ int ch; do{ cout<<"\n--- Course Menu ---\n1 Enroll\n2 Drop\n3 Credit Load\n4 List Course Students\n0 Back\nChoice: ";cin>>ch; if(ch==1) enrollStudentMenu(); else if(ch==2) dropCourse(); else if(ch==3){ string r,s; cout<<"Roll: ";cin>>r; cout<<"Semester: ";cin>>s; cout<<"Credit Load: "<<getCreditLoad(r,s)<<endl; } else if(ch==4){ string c; cout<<"Course: ";cin>>c; printRows(getHeader("enrollments.txt"),listEnrolledStudents(c)); }}while(ch!=0); }
void attendanceMenu(){ int ch; do{ cout<<"\n--- Attendance Menu ---\n1 Mark\n2 Percentage\n3 Shortage List\n4 Undo Last Session\n5 Daily Sheet\n0 Back\nChoice: ";cin>>ch; if(ch==1) markAttendance(); else if(ch==2){ string r,c; cout<<"Roll: ";cin>>r; cout<<"Course: ";cin>>c; cout<<getAttendancePct(r,c)<<"%\n"; } else if(ch==3) printRows(getHeader("enrollments.txt"),getShortageList()); else if(ch==4) cout<<(undoLastSession()?"Undo done":"No backup")<<endl; else if(ch==5) printDailySheet(); }while(ch!=0); }
void gradesMenu(){ int ch; do{ cout<<"\n--- Grades Menu ---\n1 Enter Marks\n2 Compute GPA Demo\n0 Back\nChoice: ";cin>>ch; if(ch==1) enterMarks(); else if(ch==2){ string r,s; cout<<"Roll: ";cin>>r; cout<<"Semester: ";cin>>s; cout<<"GPA: "<<computeGPA(r,s)<<endl; }}while(ch!=0); }
void feesMenu(){ int ch; do{ cout<<"\n--- Fee Menu ---\n1 Record Payment\n2 Late Fine\n3 Receipt\n4 Defaulters\n0 Back\nChoice: ";cin>>ch; if(ch==1) recordPayment(); else if(ch==2){ string r,s; cout<<"Roll: ";cin>>r; cout<<"Semester: ";cin>>s; cout<<"Fine: "<<computeLateFine(r,s)<<endl; } else if(ch==3) generateReceipt(); else if(ch==4) printFeeDefaulters(); }while(ch!=0); }
void reportMenu(){ int ch; do{ cout<<"\n--- Reports Menu ---\n1 Merit List\n2 Attendance Defaulters\n3 Fee Defaulters\n4 Semester Result\n5 Department Summary\n6 Export Merit Report\n0 Back\nChoice: ";cin>>ch; if(ch==1) printMeritList(); else if(ch==2) printAttendanceDefaulters(); else if(ch==3) printFeeDefaulters(); else if(ch==4) printSemesterResult(); else if(ch==5) printDepartmentSummary(); else if(ch==6) exportReportToFile(); }while(ch!=0); }

int main(){
    int ch; do{
        cout<<"\n====== Campus Analytics Engine ======\n1 Students\n2 Courses\n3 Attendance\n4 Grades\n5 Fees\n6 Reports\n0 Exit\nChoice: "; cin>>ch;
        if(ch==1) studentMenu(); else if(ch==2) courseMenu(); else if(ch==3) attendanceMenu(); else if(ch==4) gradesMenu(); else if(ch==5) feesMenu(); else if(ch==6) reportMenu();
    }while(ch!=0);
    cout<<"Goodbye!\n"; return 0;
}
