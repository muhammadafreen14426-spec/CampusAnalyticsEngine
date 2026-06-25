#include "reports.h"
#include "filehandler.h"
#include "student_ops.h"
#include "grades.h"
#include "attendance.h"
#include "fee_tracker.h"
#include "course_ops.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>

// ---- HELPERS ----
static double strToDouble(const string& s) {
    double result = 0.0, decimal = 0.0, divisor = 1.0;
    bool pastDot = false;
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] == '.') pastDot = true;
        else if (s[i] >= '0' && s[i] <= '9') {
            if (pastDot) { divisor *= 10.0; decimal += (s[i] - '0') / divisor; }
            else { result = result * 10 + (s[i] - '0'); }
        }
    }
    return result + decimal;
}

static int strToInt(const string& s) {
    int result = 0;
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= '0' && s[i] <= '9')
            result = result * 10 + (s[i] - '0');
    }
    return result;
}

// ---- MERIT LIST ----
void printMeritList() {
    vector<Student> active = listActiveStudents();

    // Selection sort by CGPA descending
    for (int i = 0; i < (int)active.size() - 1; i++) {
        int maxIdx = i;
        for (int j = i + 1; j < (int)active.size(); j++) {
            if (active[j].cgpa > active[maxIdx].cgpa) {
                maxIdx = j;
            }
        }
        if (maxIdx != i) {
            Student temp = active[i];
            active[i] = active[maxIdx];
            active[maxIdx] = temp;
        }
    }

    cout << "\n" << string(70, '=') << "\n";
    cout << "                      MERIT LIST\n";
    cout << string(70, '=') << "\n";
    cout << left << setw(6) << "Rank"
         << setw(15) << "Roll No"
         << setw(25) << "Name"
         << setw(10) << "CGPA"
         << setw(14) << "Department" << "\n";
    cout << string(70, '-') << "\n";

    for (int i = 0; i < (int)active.size(); i++) {
        cout << left << setw(6) << (i + 1)
             << setw(15) << active[i].roll_no
             << setw(25) << active[i].name
             << fixed << setprecision(2) << setw(10) << active[i].cgpa
             << setw(14) << active[i].department << "\n";
    }
    cout << string(70, '=') << "\n";
    cout << "Total: " << active.size() << " students\n\n";
}

// ---- ATTENDANCE DEFAULTERS ----
void printAttendanceDefaulters() {
    vector<Student> active = listActiveStudents();
    vector<vector<string>> courses = readTXT("data/courses.txt");

    cout << "\n" << string(75, '=') << "\n";
    cout << "                  ATTENDANCE DEFAULTERS (< 75%)\n";
    cout << string(75, '=') << "\n";
    cout << left << setw(15) << "Roll No"
         << setw(22) << "Name"
         << setw(12) << "Course"
         << setw(12) << "Attendance" << "\n";
    cout << string(75, '-') << "\n";

    int count = 0;
    for (int i = 0; i < (int)active.size(); i++) {
        for (int j = 0; j < (int)courses.size(); j++) {
            if (courses[j].size() >= 1) {
                string cCode = courses[j][0];
                double pct = getAttendancePct(active[i].roll_no, cCode);

                // Only show if they have attendance records AND below 75%
                vector<vector<string>> attRecs = readTXT("data/attendance_log.txt");
                bool hasRecords = false;
                for (int k = 0; k < (int)attRecs.size(); k++) {
                    if (attRecs[k].size() >= 5 && attRecs[k][1] == active[i].roll_no && attRecs[k][2] == cCode) {
                        hasRecords = true;
                        break;
                    }
                }

                if (hasRecords && pct < 75.0) {
                    cout << left << setw(15) << active[i].roll_no
                         << setw(22) << active[i].name
                         << setw(12) << cCode
                         << fixed << setprecision(1) << setw(12) << pct << "%\n";
                    count++;
                }
            }
        }
    }

    if (count == 0) cout << "  No attendance defaulters found.\n";
    cout << string(75, '=') << "\n";
    cout << "Total: " << count << " records\n\n";
}

// ---- FEE DEFAULTERS ----
void printFeeDefaulters() {
    vector<FeeRecord> defaulters = getDefaulters();

    cout << "\n" << string(75, '=') << "\n";
    cout << "                     FEE DEFAULTERS\n";
    cout << string(75, '=') << "\n";
    cout << left << setw(15) << "Roll No"
         << setw(22) << "Name"
         << setw(15) << "Outstanding"
         << setw(12) << "Due Date"
         << setw(10) << "Status" << "\n";
    cout << string(75, '-') << "\n";

    for (int i = 0; i < (int)defaulters.size(); i++) {
        double balance = defaulters[i].total_fee - defaulters[i].amount_paid;
        Student s = searchByRoll(defaulters[i].roll_no);
        string name = s.roll_no.empty() ? "Unknown" : s.name;

        cout << left << setw(15) << defaulters[i].roll_no
             << setw(22) << name
             << fixed << setprecision(2) << setw(15) << balance
             << setw(12) << defaulters[i].due_date
             << setw(10) << defaulters[i].status << "\n";
    }

    if (defaulters.empty()) cout << "  No fee defaulters found.\n";
    cout << string(75, '=') << "\n";
    cout << "Total: " << defaulters.size() << " defaulters\n\n";
}

// ---- SEMESTER RESULT ----
void printSemesterResult(int semester) {
    vector<Student> active = listActiveStudents();
    vector<vector<string>> grades = readTXT("data/grades.txt");

    cout << "\n" << string(85, '=') << "\n";
    cout << "                    SEMESTER " << semester << " RESULT SHEET\n";
    cout << string(85, '=') << "\n";
    cout << left << setw(15) << "Roll No"
         << setw(20) << "Name"
         << setw(10) << "Course"
         << setw(10) << "Grade"
         << setw(10) << "GPA"
         << setw(12) << "Att. Status" << "\n";
    cout << string(85, '-') << "\n";

    for (int i = 0; i < (int)active.size(); i++) {
        bool hasGrades = false;

        for (int j = 0; j < (int)grades.size(); j++) {
            if (grades[j].size() >= 9 &&
                grades[j][0] == active[i].roll_no &&
                strToInt(grades[j][2]) == semester) {

                double attPct = getAttendancePct(active[i].roll_no, grades[j][1]);
                string attStatus = (attPct >= 75.0) ? "OK" : "SHORT";

                cout << left << setw(15) << active[i].roll_no
                     << setw(20) << active[i].name
                     << setw(10) << grades[j][1]
                     << setw(10) << grades[j][8]
                     << fixed << setprecision(2) << setw(10) << computeGPA(active[i].roll_no, semester)
                     << setw(12) << attStatus << "\n";
                hasGrades = true;
            }
        }

        if (!hasGrades) {
            cout << left << setw(15) << active[i].roll_no
                 << setw(20) << active[i].name
                 << setw(10) << "---"
                 << setw(10) << "N/A"
                 << setw(10) << "N/A"
                 << setw(12) << "---" << "\n";
        }
    }
    cout << string(85, '=') << "\n\n";
}

// ---- DEPARTMENT SUMMARY ----
void printDepartmentSummary() {
    vector<vector<string>> students = readTXT("data/students.txt");

    // Collect unique departments using parallel arrays
    string depts[50];
    int deptCount[50];
    double deptCGPAsum[50];
    int deptPassCount[50]; // students with CGPA > 0
    int numDepts = 0;

    for (int i = 0; i < 50; i++) {
        depts[i] = "";
        deptCount[i] = 0;
        deptCGPAsum[i] = 0;
        deptPassCount[i] = 0;
    }

    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].size() >= 6 && students[i][5] == "active") {
            string dept = students[i][2];
            double cgpa = strToDouble(students[i][4]);

            // Find or add department
            int idx = -1;
            for (int j = 0; j < numDepts; j++) {
                if (depts[j] == dept) { idx = j; break; }
            }
            if (idx == -1) {
                idx = numDepts;
                depts[numDepts] = dept;
                numDepts++;
            }

            deptCount[idx]++;
            deptCGPAsum[idx] += cgpa;
            if (cgpa >= 2.0) deptPassCount[idx]++; // pass = CGPA >= 2.0
        }
    }

    cout << "\n" << string(70, '=') << "\n";
    cout << "                   DEPARTMENT SUMMARY\n";
    cout << string(70, '=') << "\n";
    cout << left << setw(30) << "Department"
         << setw(10) << "Count"
         << setw(12) << "Avg CGPA"
         << setw(12) << "Pass Rate" << "\n";
    cout << string(70, '-') << "\n";

    for (int i = 0; i < numDepts; i++) {
        double avgCGPA = (deptCount[i] > 0) ? deptCGPAsum[i] / deptCount[i] : 0.0;
        double passRate = (deptCount[i] > 0) ? (double)deptPassCount[i] / deptCount[i] * 100.0 : 0.0;

        cout << left << setw(30) << depts[i]
             << setw(10) << deptCount[i]
             << fixed << setprecision(2) << setw(12) << avgCGPA
             << fixed << setprecision(1) << setw(12) << passRate << "%\n";
    }

    cout << string(70, '=') << "\n\n";
}

// ---- EXPORT REPORT TO FILE ----
void exportReportToFile(int reportChoice) {
    string filename = "data/report_output.txt";

    ofstream outFile(filename);
    if (!outFile.is_open()) {
        cout << "Error: Cannot create report file.\n";
        return;
    }

    // Save original cout buffer
    streambuf* originalCout = cout.rdbuf();

    // Redirect cout to file
    cout.rdbuf(outFile.rdbuf());

    // Run the selected report
    switch (reportChoice) {
        case 1: printMeritList(); break;
        case 2: printAttendanceDefaulters(); break;
        case 3: printFeeDefaulters(); break;
        case 4: printSemesterResult(2); break;  // default semester 2
        case 5: printDepartmentSummary(); break;
        default: cout << "Invalid report choice.\n";
    }

    // Restore cout
    cout.rdbuf(originalCout);

    outFile.close();
    cout << "Report exported to " << filename << "\n";
}
