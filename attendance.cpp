#include "attendance.h"

// Backup data for undo feature
static vector<vector<string>> backupAttendance;
static bool hasBackup = false;

// ================= MARK ATTENDANCE =================
void markAttendance() {
    string course, date;

    cout << "Enter Course Code: ";
    cin >> course;

    cout << "Enter Date (DD-MM-YYYY): ";
    cin >> date;

    // Get enrolled students
    vector<vector<string>> students = listEnrolledStudents(course);

    // Backup old data
    backupAttendance = readTXT("attendance_log.txt");
    hasBackup = true;

    // Mark attendance for each student
    for (int i = 0; i < students.size(); i++) {
        char status;

        cout << "Status for " << students[i][1] << " (P/A/L): ";
        cin >> status;

        // Default = Absent
        if (status != 'P' && status != 'A' && status != 'L') {
            status = 'A';
        }

        // Store record
        vector<string> row;
        row.push_back("NEW" + students[i][1] + course); // ID
        row.push_back(students[i][1]);                  // Roll No
        row.push_back(course);                          // Course
        row.push_back(date);                            // Date
        row.push_back(string(1, status));               // Status

        appendTXT("attendance_log.txt", row);
    }

    cout << "✅ Attendance Saved Successfully!\n";
}

// ================= CALCULATE ATTENDANCE % =================
double getAttendancePct(string roll, string courseCode) {
    vector<vector<string>> data = readTXT("attendance_log.txt");

    double score = 0;
    double total = 0;

    for (int i = 0; i < data.size(); i++) {
        if (data[i][1] == roll && data[i][2] == courseCode) {
            total++;

            if (data[i][4] == "P") {
                score += 1;
            }
            else if (data[i][4] == "L") {
                score += 0.5;
            }
        }
    }

    if (total == 0) return 0;

    return (score / total) * 100.0;
}

// ================= SHORTAGE LIST (<75%) =================
vector<vector<string>> getShortageList() {
    vector<vector<string>> enrollments = readTXT("enrollments.txt");
    vector<vector<string>> shortageList;

    for (int i = 0; i < enrollments.size(); i++) {
        if (enrollments[i][5] == "active") {
            double pct = getAttendancePct(enrollments[i][1], enrollments[i][2]);

            if (pct < 75.0) {
                shortageList.push_back(enrollments[i]);
            }
        }
    }

    return shortageList;
}

// ================= UNDO LAST ATTENDANCE =================
bool undoLastSession() {
    if (!hasBackup) return false;

    writeTXT("attendance_log.txt",
             getHeader("attendance_log.txt"),
             backupAttendance);

    hasBackup = false;
    return true;
}

// ================= PRINT DAILY SHEET =================
void printDailySheet() {
    string course, date;

    cout << "Enter Course Code: ";
    cin >> course;

    cout << "Enter Date: ";
    cin >> date;

    vector<vector<string>> data = readTXT("attendance_log.txt");
    vector<vector<string>> filteredRows;

    for (int i = 0; i < data.size(); i++) {
        if (data[i][2] == course && data[i][3] == date) {
            filteredRows.push_back(data[i]);
        }
    }

    printRows(getHeader("attendance_log.txt"), filteredRows);
}
