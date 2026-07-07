#include "course_ops.h"

// ================= RESULT MESSAGE =================
string enrollResultMessage(EnrollResult r) {
    if (r == ENROLL_SUCCESS) return "Enrollment successful";
    if (r == STUDENT_INACTIVE) return "Student not found or inactive";
    if (r == COURSE_NOT_FOUND) return "Course not found";
    if (r == COURSE_FULL) return "Course seats full";
    if (r == ALREADY_ENROLLED) return "Student already enrolled";
    if (r == CREDIT_LIMIT_EXCEEDED) return "Credit load exceeds 21 hours";
    return "Prerequisite not passed";
}

// ================= COUNT ENROLLED STUDENTS =================
int enrolledCount(string course) {
    vector<vector<string>> data = readTXT("enrollments.txt");
    int count = 0;

    for (int i = 0; i < data.size(); i++) {
        if (data[i][2] == course && data[i][5] == "active") {
            count++;
        }
    }

    return count;
}

// ================= GET COURSE CREDITS =================
int courseCredits(string course) {
    vector<string> courseData = findRow("courses.txt", 0, course);

    if (courseData.size() > 2) {
        return atoi(courseData[2].c_str());
    }

    return 0;
}

// ================= TOTAL CREDIT LOAD =================
int getCreditLoad(string roll, string semester) {
    vector<vector<string>> data = readTXT("enrollments.txt");
    int totalCredits = 0;

    for (int i = 0; i < data.size(); i++) {
        if (data[i][1] == roll &&
            data[i][3] == semester &&
            data[i][5] == "active") {

            totalCredits += courseCredits(data[i][2]);
        }
    }

    return totalCredits;
}

// ================= CHECK PREREQUISITE =================
bool checkPrerequisite(string roll, string courseCode) {
    vector<string> courseData = findRow("courses.txt", 0, courseCode);

    if (courseData.size() < 7) return false;

    string prerequisite = courseData[6];

    if (prerequisite == "NONE") return true;

    vector<vector<string>> enrollments = readTXT("enrollments.txt");

    for (int i = 0; i < enrollments.size(); i++) {
        if (enrollments[i][1] == roll &&
            enrollments[i][2] == prerequisite &&
            enrollments[i][5] == "active") {

            return true;
        }
    }

    return false;
}

// ================= ENROLL STUDENT =================
EnrollResult enrollStudent(string roll, string course, string semester) {

    // Check student
    vector<string> student = searchByRoll(roll);
    if (student.size() == 0 || student[5] != "active") {
        return STUDENT_INACTIVE;
    }

    // Check course
    vector<string> courseData = findRow("courses.txt", 0, course);
    if (courseData.size() == 0) {
        return COURSE_NOT_FOUND;
    }

    // Check capacity
    int capacity = atoi(courseData[4].c_str());
    if (enrolledCount(course) >= capacity) {
        return COURSE_FULL;
    }

    // Check already enrolled
    vector<vector<string>> enrollments = readTXT("enrollments.txt");
    for (int i = 0; i < enrollments.size(); i++) {
        if (enrollments[i][1] == roll &&
            enrollments[i][2] == course &&
            enrollments[i][3] == semester &&
            enrollments[i][5] == "active") {

            return ALREADY_ENROLLED;
        }
    }

    // Check credit limit
    if (getCreditLoad(roll, semester) + atoi(courseData[2].c_str()) > 21) {
        return CREDIT_LIMIT_EXCEEDED;
    }

    // Check prerequisite
    if (!checkPrerequisite(roll, course)) {
        return PREREQ_NOT_PASSED;
    }

    // Add enrollment
    vector<string> row;
    row.push_back("E" + roll.substr(5,2) + roll.substr(8,2) + course);
    row.push_back(roll);
    row.push_back(course);
    row.push_back(semester);
    row.push_back("01-01-2026");
    row.push_back("active");

    appendTXT("enrollments.txt", row);

    return ENROLL_SUCCESS;
}

// ================= ENROLL MENU =================
void enrollStudentMenu() {
    string roll, course, semester;

    cout << "Enter Roll: ";
    cin >> roll;

    cout << "Enter Course Code: ";
    cin >> course;

    cout << "Enter Semester: ";
    cin >> semester;

    EnrollResult result = enrollStudent(roll, course, semester);
    cout << enrollResultMessage(result) << endl;
}

// ================= DROP COURSE =================
void dropCourse() {
    string roll, course, semester;

    cout << "Enter Roll: ";
    cin >> roll;

    cout << "Enter Course: ";
    cin >> course;

    cout << "Enter Semester: ";
    cin >> semester;

    // Check attendance exists
    vector<vector<string>> attendance = readTXT("attendance_log.txt");

    for (int i = 0; i < attendance.size(); i++) {
        if (attendance[i][1] == roll && attendance[i][2] == course) {
            cout << "❌ Cannot drop. Attendance already exists.\n";
            return;
        }
    }

    // Update enrollment
    vector<string> header = getHeader("enrollments.txt");
    vector<vector<string>> enrollments = readTXT("enrollments.txt");

    for (int i = 0; i < enrollments.size(); i++) {
        if (enrollments[i][1] == roll &&
            enrollments[i][2] == course &&
            enrollments[i][3] == semester) {

            enrollments[i][5] = "dropped";

            writeTXT("enrollments.txt", header, enrollments);
            cout << "✅ Course dropped successfully.\n";
            return;
        }
    }

    cout << "Enrollment not found.\n";
}

// ================= LIST ENROLLED STUDENTS =================
vector<vector<string>> listEnrolledStudents(string courseCode) {
    vector<vector<string>> enrollments = readTXT("enrollments.txt");
    vector<vector<string>> result;

    for (int i = 0; i < enrollments.size(); i++) {
        if (enrollments[i][2] == courseCode &&
            enrollments[i][5] == "active") {

            result.push_back(enrollments[i]);
        }
    }

    return result;
}
