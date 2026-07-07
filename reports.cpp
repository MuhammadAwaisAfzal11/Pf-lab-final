#include "reports.h"

// ================= MERIT LIST =================
void printMeritList() {
    vector<vector<string>> students = listActiveStudents();

    // Sort by CGPA (Descending)
    for (int i = 0; i < students.size() - 1; i++) {
        for (int j = i + 1; j < students.size(); j++) {

            if (atof(students[j][4].c_str()) > atof(students[i][4].c_str())) {
                swap(students[i], students[j]);
            }
        }
    }

    // Print Header
    cout << left
         << setw(8)  << "Rank"
         << setw(15) << "Roll"
         << setw(25) << "Name"
         << setw(10) << "CGPA"
         << endl;

    // Print Data
    for (int i = 0; i < students.size(); i++) {
        cout << left
             << setw(8)  << i + 1
             << setw(15) << students[i][0]
             << setw(25) << students[i][1]
             << setw(10) << students[i][4]
             << endl;
    }
}

// ================= ATTENDANCE DEFAULTERS =================
void printAttendanceDefaulters() {
    vector<vector<string>> shortageList = getShortageList();

    cout << left
         << setw(15) << "Roll"
         << setw(12) << "Course"
         << setw(12) << "Percent"
         << endl;

    for (int i = 0; i < shortageList.size(); i++) {
        cout << left
             << setw(15) << shortageList[i][1]
             << setw(12) << shortageList[i][2]
             << setw(12) << getAttendancePct(shortageList[i][1], shortageList[i][2])
             << endl;
    }
}

// ================= FEE DEFAULTERS =================
void printFeeDefaulters() {
    printRows(getHeader("fees.txt"), getDefaulters());
}

// ================= SEMESTER RESULT =================
void printSemesterResult() {
    string semester;

    cout << "Enter Semester: ";
    cin >> semester;

    vector<vector<string>> students = listActiveStudents();

    cout << left
         << setw(15) << "Roll"
         << setw(25) << "Name"
         << setw(10) << "CGPA"
         << setw(15) << "Attendance"
         << endl;

    for (int i = 0; i < students.size(); i++) {
        cout << left
             << setw(15) << students[i][0]
             << setw(25) << students[i][1]
             << setw(10) << students[i][4]
             << setw(15) << "See module"
             << endl;
    }
}

// ================= DEPARTMENT SUMMARY =================
void printDepartmentSummary() {
    vector<vector<string>> students = listActiveStudents();

    vector<string> departments;
    vector<int> counts;
    vector<double> cgpaSums;

    // Group data
    for (int i = 0; i < students.size(); i++) {

        int index = -1;

        for (int j = 0; j < departments.size(); j++) {
            if (departments[j] == students[i][2]) {
                index = j;
                break;
            }
        }

        if (index == -1) {
            departments.push_back(students[i][2]);
            counts.push_back(1);
            cgpaSums.push_back(atof(students[i][4].c_str()));
        }
        else {
            counts[index]++;
            cgpaSums[index] += atof(students[i][4].c_str());
        }
    }

    // Print summary
    cout << left
         << setw(30) << "Department"
         << setw(10) << "Count"
         << setw(10) << "Avg CGPA"
         << endl;

    for (int i = 0; i < departments.size(); i++) {
        cout << left
             << setw(30) << departments[i]
             << setw(10) << counts[i]
             << setw(10) << (cgpaSums[i] / counts[i])
             << endl;
    }
}

// ================= EXPORT REPORT =================
void exportReportToFile() {
    ofstream file("exported_report.txt");

    // Redirect output to file
    streambuf* oldBuffer = cout.rdbuf(file.rdbuf());

    printMeritList();

    // Restore output
    cout.rdbuf(oldBuffer);

    file.close();

    cout << "✅ Merit list exported to exported_report.txt\n";
}
