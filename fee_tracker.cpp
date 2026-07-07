#include "fee_tracker.h"

// ================= DATE VALIDATION =================

// Check if 2 characters are digits
bool isTwoDigit(string s, int i) {
    return i + 1 < s.length() &&
           isdigit(s[i]) &&
           isdigit(s[i + 1]);
}

// Validate date format DD-MM-YYYY
bool validDate(string date) {
    return date.length() == 10 &&
           isTwoDigit(date, 0) &&
           date[2] == '-' &&
           isTwoDigit(date, 3) &&
           date[5] == '-' &&
           isTwoDigit(date, 6) &&
           isTwoDigit(date, 8);
}

// Convert 2-digit string to int
int toInt2(string s, int pos) {
    return (s[pos] - '0') * 10 + (s[pos + 1] - '0');
}

// Convert 4-digit string to int
int toInt4(string s, int pos) {
    return (s[pos] - '0') * 1000 +
           (s[pos + 1] - '0') * 100 +
           (s[pos + 2] - '0') * 10 +
           (s[pos + 3] - '0');
}

// Check leap year
bool isLeapYear(int year) {
    return (year % 400 == 0) ||
           (year % 4 == 0 && year % 100 != 0);
}

// ================= DATE CALCULATIONS =================

// Convert date to total days
int totalDays(string date) {
    if (!validDate(date)) return 0;

    int day = toInt2(date, 0);
    int month = toInt2(date, 3);
    int year = toInt4(date, 6);

    int monthDays[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    int total = 0;

    // Add days for years
    for (int y = 0; y < year; y++) {
        total += isLeapYear(y) ? 366 : 365;
    }

    // Add days for months
    for (int m = 1; m < month; m++) {
        total += monthDays[m - 1];
        if (m == 2 && isLeapYear(year)) total++;
    }

    total += day;
    return total;
}

// Difference between two dates
int daysBetween(string d1, string d2) {
    return totalDays(d2) - totalDays(d1);
}

// ================= LATE FINE =================
double computeLateFine(string roll, string semester) {
    vector<vector<string>> fees = readTXT("fees.txt");

    for (int i = 0; i < fees.size(); i++) {
        if (fees[i][1] == roll && fees[i][2] == semester) {

            double totalFee = atof(fees[i][3].c_str());
            int delayDays = daysBetween(fees[i][5], fees[i][6]);

            if (delayDays <= 0) return 0;

            int weeksLate = delayDays / 7;

            return totalFee * 0.02 * weeksLate; // 2% per week
        }
    }

    return 0;
}

// ================= RECORD PAYMENT =================
void recordPayment() {
    string roll, semester, amount, date, method;

    cout << "Enter Roll: ";
    cin >> roll;

    cout << "Enter Semester: ";
    cin >> semester;

    cout << "Enter Amount Paid: ";
    cin >> amount;

    cout << "Enter Payment Date (DD-MM-YYYY): ";
    cin >> date;

    cout << "Enter Payment Method: ";
    cin >> method;

    if (!validDate(date)) {
        cout << "❌ Invalid date format.\n";
        return;
    }

    vector<string> header = getHeader("fees.txt");
    vector<vector<string>> fees = readTXT("fees.txt");

    for (int i = 0; i < fees.size(); i++) {
        if (fees[i][1] == roll && fees[i][2] == semester) {

            fees[i][4] = amount;   // Paid amount
            fees[i][6] = date;     // Payment date
            fees[i][7] = method;   // Payment method

            double balance = atof(fees[i][3].c_str()) - atof(amount.c_str());
            fees[i][8] = (balance <= 0) ? "paid" : "partial";

            writeTXT("fees.txt", header, fees);

            cout << "✅ Payment recorded successfully.\n";
            return;
        }
    }

    cout << "Record not found.\n";
}

// ================= GENERATE RECEIPT =================
void generateReceipt() {
    string roll, semester;

    cout << "Enter Roll: ";
    cin >> roll;

    cout << "Enter Semester: ";
    cin >> semester;

    vector<vector<string>> fees = readTXT("fees.txt");

    for (int i = 0; i < fees.size(); i++) {
        if (fees[i][1] == roll && fees[i][2] == semester) {

            double total = atof(fees[i][3].c_str());
            double paid = atof(fees[i][4].c_str());
            double fine = computeLateFine(roll, semester);

            cout << setfill('=') << setw(45) << "=" << setfill(' ') << endl;

            cout << "          FEE RECEIPT\n";
            cout << "Roll: " << roll << "\n";
            cout << "Semester: " << semester << "\n\n";

            cout << "Total Fee : " << total << endl;
            cout << "Paid      : " << paid << endl;
            cout << "Late Fine : " << fine << endl;
            cout << "Balance   : " << (total + fine - paid) << endl;

            cout << setfill('=') << setw(45) << "=" << setfill(' ') << endl;

            return;
        }
    }

    cout << "Record not found.\n";
}

// ================= DEFAULTERS LIST =================
vector<vector<string>> getDefaulters() {
    vector<vector<string>> fees = readTXT("fees.txt");
    vector<vector<string>> defaulters;

    // Find unpaid students
    for (int i = 0; i < fees.size(); i++) {
        double total = atof(fees[i][3].c_str());
        double paid = atof(fees[i][4].c_str());

        if (total - paid > 0) {
            defaulters.push_back(fees[i]);
        }
    }

    // Sort by highest due (Bubble Sort)
    for (int i = 0; i < defaulters.size() - 1; i++) {
        for (int j = 0; j < defaulters.size() - i - 1; j++) {

            double due1 = atof(defaulters[j][3].c_str()) - atof(defaulters[j][4].c_str());
            double due2 = atof(defaulters[j + 1][3].c_str()) - atof(defaulters[j + 1][4].c_str());

            if (due1 < due2) {
                swap(defaulters[j], defaulters[j + 1]);
            }
        }
    }

    return defaulters;
}
