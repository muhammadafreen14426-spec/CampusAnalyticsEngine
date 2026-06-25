#include <iostream>
#include <iomanip>
#include <string>
#include <vector>

#include "filehandler.h"
#include "student_ops.h"
#include "course_ops.h"
#include "attendance.h"
#include "grades.h"
#include "fee_tracker.h"
#include "reports.h"

using namespace std;

// ---- DISPLAY HELPERS ----

void printMainMenu() {
    cout << "\n" << string(50, '=') << "\n";
    cout << "      CAMPUS ANALYTICS ENGINE\n";
    cout << string(50, '=') << "\n";
    cout << "  1. Student Management\n";
    cout << "  2. Course Management\n";
    cout << "  3. Attendance Management\n";
    cout << "  4. Grades Management\n";
    cout << "  5. Fee Management\n";
    cout << "  6. Reports\n";
    cout << "  0. Exit\n";
    cout << string(50, '-') << "\n";
    cout << "  Choice: ";
}

void printStudentMenu() {
    cout << "\n--- Student Management ---\n";
    cout << "  1. Add Student\n";
    cout << "  2. Search by Roll Number\n";
    cout << "  3. Search by Name\n";
    cout << "  4. Update Student\n";
    cout << "  5. Deactivate Student (Soft Delete)\n";
    cout << "  6. List All Active Students\n";
    cout << "  7. Search as You Type (Bonus)\n";
    cout << "  0. Back\n";
    cout << "  Choice: ";
}

void printCourseMenu() {
    cout << "\n--- Course Management ---\n";
    cout << "  1. Enroll Student in Course\n";
    cout << "  2. Drop Course\n";
    cout << "  3. View Credit Load\n";
    cout << "  4. Check Prerequisite\n";
    cout << "  5. List Enrolled Students in Course\n";
    cout << "  6. View All Courses\n";
    cout << "  0. Back\n";
    cout << "  Choice: ";
}

void printAttendanceMenu() {
    cout << "\n--- Attendance Management ---\n";
    cout << "  1. Mark Attendance\n";
    cout << "  2. View Attendance Percentage\n";
    cout << "  3. View Shortage List\n";
    cout << "  4. Undo Last Session\n";
    cout << "  5. Print Daily Sheet\n";
    cout << "  0. Back\n";
    cout << "  Choice: ";
}

void printGradesMenu() {
    cout << "\n--- Grades Management ---\n";
    cout << "  1. Enter Marks\n";
    cout << "  2. View Semester GPA\n";
    cout << "  3. View Class Statistics\n";
    cout << "  4. Apply Attendance Penalty\n";
    cout << "  0. Back\n";
    cout << "  Choice: ";
}

void printFeeMenu() {
    cout << "\n--- Fee Management ---\n";
    cout << "  1. Record Payment\n";
    cout << "  2. View Late Fine\n";
    cout << "  3. Generate Receipt\n";
    cout << "  4. View Fee Defaulters\n";
    cout << "  0. Back\n";
    cout << "  Choice: ";
}

void printReportsMenu() {
    cout << "\n--- Reports ---\n";
    cout << "  1. Merit List\n";
    cout << "  2. Attendance Defaulters\n";
    cout << "  3. Fee Defaulters\n";
    cout << "  4. Semester Result Sheet\n";
    cout << "  5. Department Summary\n";
    cout << "  6. Export Report to File\n";
    cout << "  0. Back\n";
    cout << "  Choice: ";
}

// ---- DISPLAY STUDENT INFO ----
void displayStudent(const Student& s) {
    if (s.roll_no.empty()) {
        cout << "  Student not found.\n";
        return;
    }
    cout << "\n  Roll: " << s.roll_no
         << " | Name: " << s.name
         << " | Dept: " << s.department
         << " | Sem: " << s.semester
         << " | CGPA: " << fixed << setprecision(2) << s.cgpa
         << " | Status: " << s.status << "\n";
}

// ---- BONUS: SEARCH AS YOU TYPE ----
void searchAsYouType() {
    cout << "\n--- Search As You Type ---\n";
    cout << "Type characters to filter students (press '.' to stop):\n\n";

    string prefix = "";

    while (true) {
        // Read one character at a time
        char ch;
        cout << "Current filter: \"" << prefix << "\" > ";
        cin >> ch;

        if (ch == '.') break; // stop character

        prefix += ch;

        // Search all students whose name starts with this prefix (case-insensitive)
        vector<Student> active = listActiveStudents();
        int matchCount = 0;

        // Convert prefix to lowercase
        string prefixLower = "";
        for (int i = 0; i < (int)prefix.length(); i++) {
            char c = prefix[i];
            if (c >= 'A' && c <= 'Z') c = c + 32;
            prefixLower += c;
        }

        cout << "\n  Matching students:\n";
        for (int i = 0; i < (int)active.size(); i++) {
            // Get the first N characters of name (where N = prefix length)
            string nameLower = "";
            for (int j = 0; j < (int)active[i].name.length(); j++) {
                char c = active[i].name[j];
                if (c >= 'A' && c <= 'Z') c = c + 32;
                nameLower += c;
            }

            // Check if name starts with prefix using substr and length comparison
            if ((int)nameLower.length() >= (int)prefixLower.length()) {
                string namePrefix = nameLower.substr(0, prefixLower.length());
                if (namePrefix == prefixLower) {
                    cout << "    " << active[i].roll_no << " - " << active[i].name << "\n";
                    matchCount++;
                }
            }
        }

        if (matchCount == 0) {
            cout << "    No matches.\n";
        }
        cout << "  (" << matchCount << " results)\n\n";
    }
}

// ---- MODULE HANDLERS ----

void handleStudents() {
    int choice = -1;
    while (choice != 0) {
        printStudentMenu();
        cin >> choice;

        if (choice == 1) {
            addStudent();
        }
        else if (choice == 2) {
            string roll;
            cout << "Enter Roll Number: ";
            cin >> roll;
            Student s = searchByRoll(roll);
            displayStudent(s);
        }
        else if (choice == 3) {
            string name;
            cin.ignore();
            cout << "Enter name to search: ";
            getline(cin, name);
            vector<Student> results = searchByName(name);
            if (results.empty()) {
                cout << "  No students found matching \"" << name << "\".\n";
            } else {
                cout << "\n  Found " << results.size() << " result(s):\n";
                for (int i = 0; i < (int)results.size(); i++) {
                    displayStudent(results[i]);
                }
            }
        }
        else if (choice == 4) {
            string roll;
            int field;
            string value;
            cout << "Enter Roll Number: ";
            cin >> roll;
            cout << "Field to update (1=Name, 2=Dept, 3=Semester, 4=CGPA): ";
            cin >> field;
            cin.ignore();
            cout << "New value: ";
            getline(cin, value);
            updateStudent(roll, field, value);
        }
        else if (choice == 5) {
            string roll;
            cout << "Enter Roll Number to deactivate: ";
            cin >> roll;
            softDelete(roll);
        }
        else if (choice == 6) {
            vector<Student> active = listActiveStudents();
            cout << "\n  Active Students (" << active.size() << "):\n";
            cout << left << setw(15) << "  Roll" << setw(25) << "Name"
                 << setw(8) << "CGPA" << setw(10) << "Status" << "\n";
            cout << "  " << string(55, '-') << "\n";
            for (int i = 0; i < (int)active.size(); i++) {
                cout << "  " << left << setw(15) << active[i].roll_no
                     << setw(25) << active[i].name
                     << fixed << setprecision(2) << setw(8) << active[i].cgpa
                     << setw(10) << active[i].status << "\n";
            }
        }
        else if (choice == 7) {
            searchAsYouType();
        }
    }
}

void handleCourses() {
    int choice = -1;
    while (choice != 0) {
        printCourseMenu();
        cin >> choice;

        if (choice == 1) {
            string roll, code;
            int sem;
            cout << "Enter Roll Number: ";
            cin >> roll;
            cout << "Enter Course Code: ";
            cin >> code;
            cout << "Enter Semester: ";
            cin >> sem;
            EnrollResult result = enrollStudent(roll, code, sem);
            cout << enrollResultToString(result) << "\n";
        }
        else if (choice == 2) {
            string roll, code;
            int sem;
            cout << "Enter Roll Number: ";
            cin >> roll;
            cout << "Enter Course Code: ";
            cin >> code;
            cout << "Enter Semester: ";
            cin >> sem;
            dropCourse(roll, code, sem);
        }
        else if (choice == 3) {
            string roll;
            int sem;
            cout << "Enter Roll Number: ";
            cin >> roll;
            cout << "Enter Semester: ";
            cin >> sem;
            cout << "Credit Load: " << getCreditLoad(roll, sem) << " hours\n";
        }
        else if (choice == 4) {
            string roll, code;
            cout << "Enter Roll Number: ";
            cin >> roll;
            cout << "Enter Course Code: ";
            cin >> code;
            bool met = checkPrerequisite(roll, code);
            cout << "Prerequisite " << (met ? "MET" : "NOT MET") << "\n";
        }
        else if (choice == 5) {
            string code;
            cout << "Enter Course Code: ";
            cin >> code;
            vector<string> enrolled = listEnrolledStudents(code);
            cout << "\n  Enrolled in " << code << " (" << enrolled.size() << " students):\n";
            for (int i = 0; i < (int)enrolled.size(); i++) {
                Student s = searchByRoll(enrolled[i]);
                cout << "    " << enrolled[i] << " - " << s.name << "\n";
            }
        }
        else if (choice == 6) {
            vector<vector<string>> courses = readTXT("data/courses.txt");
            cout << "\n" << left << setw(10) << "Code" << setw(32) << "Course Name"
                 << setw(8) << "Cr.Hr" << setw(10) << "Capacity"
                 << setw(10) << "Enrolled" << setw(10) << "Prereq" << "\n";
            cout << string(80, '-') << "\n";
            for (int i = 0; i < (int)courses.size(); i++) {
                if (courses[i].size() >= 7) {
                    cout << left << setw(10) << courses[i][0]
                         << setw(32) << courses[i][1]
                         << setw(8) << courses[i][2]
                         << setw(10) << courses[i][4]
                         << setw(10) << courses[i][5]
                         << setw(10) << courses[i][6] << "\n";
                }
            }
        }
    }
}

void handleAttendance() {
    int choice = -1;
    while (choice != 0) {
        printAttendanceMenu();
        cin >> choice;

        if (choice == 1) {
            string code, date;
            cout << "Enter Course Code: ";
            cin >> code;
            cout << "Enter Date (DD-MM-YYYY): ";
            cin >> date;
            markAttendance(code, date);
        }
        else if (choice == 2) {
            string roll, code;
            cout << "Enter Roll Number: ";
            cin >> roll;
            cout << "Enter Course Code: ";
            cin >> code;
            double pct = getAttendancePct(roll, code);
            cout << "Attendance: " << fixed << setprecision(1) << pct << "%\n";
        }
        else if (choice == 3) {
            string code;
            cout << "Enter Course Code: ";
            cin >> code;
            vector<string> shortage = getShortageList(code);
            cout << "\n  Students below 75% in " << code << ":\n";
            if (shortage.empty()) cout << "    None.\n";
            for (int i = 0; i < (int)shortage.size(); i++) {
                Student s = searchByRoll(shortage[i]);
                double pct = getAttendancePct(shortage[i], code);
                cout << "    " << shortage[i] << " - " << s.name
                     << " (" << fixed << setprecision(1) << pct << "%)\n";
            }
        }
        else if (choice == 4) {
            undoLastSession();
        }
        else if (choice == 5) {
            string code, date;
            cout << "Enter Course Code: ";
            cin >> code;
            cout << "Enter Date (DD-MM-YYYY): ";
            cin >> date;
            printDailySheet(code, date);
        }
    }
}

void handleGrades() {
    int choice = -1;
    while (choice != 0) {
        printGradesMenu();
        cin >> choice;

        if (choice == 1) {
            string roll, code;
            int sem;
            cout << "Enter Roll Number: ";
            cin >> roll;
            cout << "Enter Course Code: ";
            cin >> code;
            cout << "Enter Semester: ";
            cin >> sem;
            enterMarks(roll, code, sem);
        }
        else if (choice == 2) {
            string roll;
            int sem;
            cout << "Enter Roll Number: ";
            cin >> roll;
            cout << "Enter Semester: ";
            cin >> sem;
            double gpa = computeGPA(roll, sem);
            cout << "Semester GPA: " << fixed << setprecision(2) << gpa << "\n";
        }
        else if (choice == 3) {
            string code;
            cout << "Enter Course Code: ";
            cin >> code;
            ClassStats stats = computeClassStats(code);
            cout << "\n  Class Stats for " << code << ":\n";
            cout << "    Highest: " << fixed << setprecision(2) << stats.highest << "\n";
            cout << "    Lowest:  " << stats.lowest << "\n";
            cout << "    Mean:    " << stats.mean << "\n";
            cout << "    Median:  " << stats.median << "\n";
        }
        else if (choice == 4) {
            string roll, code;
            cout << "Enter Roll Number: ";
            cin >> roll;
            cout << "Enter Course Code: ";
            cin >> code;
            applyAttendancePenalty(roll, code);
            cout << "Penalty check applied.\n";
        }
    }
}

void handleFees() {
    int choice = -1;
    while (choice != 0) {
        printFeeMenu();
        cin >> choice;

        if (choice == 1) {
            string roll, date, method;
            double amount;
            cout << "Enter Roll Number: ";
            cin >> roll;
            cout << "Enter Amount: ";
            cin >> amount;
            cout << "Enter Payment Date (DD-MM-YYYY): ";
            cin >> date;
            cin.ignore();
            cout << "Enter Payment Method (Cash/Online/Bank): ";
            getline(cin, method);
            recordPayment(roll, amount, date, method);
        }
        else if (choice == 2) {
            string roll;
            int sem;
            cout << "Enter Roll Number: ";
            cin >> roll;
            cout << "Enter Semester: ";
            cin >> sem;
            double fine = computeLateFine(roll, sem);
            cout << "Late Fine: " << fixed << setprecision(2) << fine << "\n";
        }
        else if (choice == 3) {
            string roll;
            int sem;
            cout << "Enter Roll Number: ";
            cin >> roll;
            cout << "Enter Semester: ";
            cin >> sem;
            generateReceipt(roll, sem);
        }
        else if (choice == 4) {
            printFeeDefaulters();
        }
    }
}

void handleReports() {
    int choice = -1;
    while (choice != 0) {
        printReportsMenu();
        cin >> choice;

        if (choice == 1) printMeritList();
        else if (choice == 2) printAttendanceDefaulters();
        else if (choice == 3) printFeeDefaulters();
        else if (choice == 4) {
            int sem;
            cout << "Enter Semester: ";
            cin >> sem;
            printSemesterResult(sem);
        }
        else if (choice == 5) printDepartmentSummary();
        else if (choice == 6) {
            int reportNum;
            cout << "Export which report? (1-5): ";
            cin >> reportNum;
            exportReportToFile(reportNum);
        }
    }
}

// ---- MAIN ----
int main() {
    int choice = -1;

    while (choice != 0) {
        printMainMenu();
        cin >> choice;

        switch (choice) {
            case 1: handleStudents(); break;
            case 2: handleCourses(); break;
            case 3: handleAttendance(); break;
            case 4: handleGrades(); break;
            case 5: handleFees(); break;
            case 6: handleReports(); break;
            case 0: cout << "\nExiting. Goodbye!\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}
