#include "attendance.h"
#include "filehandler.h"
#include "course_ops.h"
#include <iostream>
#include <iomanip>

// Backup for undo functionality
static vector<vector<string>> attendanceBackup;
static bool backupExists = false;

// ---- MARK ATTENDANCE ----
void markAttendance(const string& courseCode, const string& date) {
    // Get enrolled students
    vector<string> enrolled = listEnrolledStudents(courseCode);

    if (enrolled.empty()) {
        cout << "No students enrolled in " << courseCode << ".\n";
        return;
    }

    // Save backup of current attendance data BEFORE adding new records
    attendanceBackup = readTXT(ATTENDANCE_FILE);
    backupExists = true;

    cout << "\n--- Mark Attendance for " << courseCode << " on " << date << " ---\n";
    cout << "Enter P (Present), A (Absent), or L (Late) for each student:\n\n";

    for (int i = 0; i < (int)enrolled.size(); i++) {
        string status = "";
        bool valid = false;

        while (!valid) {
            cout << enrolled[i] << ": ";
            cin >> status;

            // Convert to uppercase
            if (status.length() == 1) {
                if (status[0] >= 'a' && status[0] <= 'z') {
                    status[0] = status[0] - 32;
                }
            }

            if (status == "P" || status == "A" || status == "L") {
                valid = true;
            } else {
                cout << "  Invalid. Enter P, A, or L.\n";
            }
        }

        // Generate ID and append record
        string newID = generateNextID(ATTENDANCE_FILE, "L", 5);
        vector<string> row;
        row.push_back(newID);
        row.push_back(enrolled[i]);
        row.push_back(courseCode);
        row.push_back(date);
        row.push_back(status);

        appendTXT(ATTENDANCE_FILE, row);
    }

    cout << "\nAttendance marked successfully for " << enrolled.size() << " students.\n";
}

// ---- GET ATTENDANCE PERCENTAGE ----
double getAttendancePct(const string& roll, const string& courseCode) {
    vector<vector<string>> records = readTXT(ATTENDANCE_FILE);

    int totalSessions = 0;
    double effectivePresent = 0.0;

    for (int i = 0; i < (int)records.size(); i++) {
        if (records[i].size() >= 5) {
            // col 1 = roll, col 2 = course_code, col 4 = status
            if (records[i][1] == roll && records[i][2] == courseCode) {
                totalSessions++;

                if (records[i][4] == "P") {
                    effectivePresent += 1.0;
                } else if (records[i][4] == "L") {
                    effectivePresent += 0.5;
                }
                // A = 0, no addition
            }
        }
    }

    if (totalSessions == 0) return 100.0; // no sessions = no shortage

    return (effectivePresent / totalSessions) * 100.0;
}

// ---- GET SHORTAGE LIST ----
vector<string> getShortageList(const string& courseCode) {
    vector<string> shortage;
    vector<string> enrolled = listEnrolledStudents(courseCode);

    for (int i = 0; i < (int)enrolled.size(); i++) {
        double pct = getAttendancePct(enrolled[i], courseCode);
        if (pct < 75.0) {
            shortage.push_back(enrolled[i]);
        }
    }

    return shortage;
}

// ---- UNDO LAST SESSION ----
bool undoLastSession() {
    if (!backupExists) {
        cout << "Error: No backup exists. Cannot undo.\n";
        return false;
    }

    // Restore from backup
    string header = getHeader(ATTENDANCE_FILE);
    writeTXT(ATTENDANCE_FILE, header, attendanceBackup);

    backupExists = false;
    cout << "Last attendance session undone successfully.\n";
    return true;
}

// ---- PRINT DAILY SHEET ----
void printDailySheet(const string& courseCode, const string& date) {
    vector<vector<string>> records = readTXT(ATTENDANCE_FILE);

    cout << "\n" << string(55, '=') << "\n";
    cout << "  Attendance Sheet: " << courseCode << " | Date: " << date << "\n";
    cout << string(55, '=') << "\n";
    cout << left << setw(18) << "Roll No"
         << setw(25) << "Name"
         << setw(10) << "Status" << "\n";
    cout << string(55, '-') << "\n";

    int count = 0;
    for (int i = 0; i < (int)records.size(); i++) {
        if (records[i].size() >= 5) {
            if (records[i][2] == courseCode && records[i][3] == date) {
                string roll = records[i][1];

                // Get student name
                vector<string> studentRow = findRow("data/students.txt", 0, roll);
                string name = (studentRow.size() >= 2) ? studentRow[1] : "Unknown";

                string status = records[i][4];
                string statusLabel = "";
                if (status == "P") statusLabel = "Present";
                else if (status == "A") statusLabel = "Absent";
                else if (status == "L") statusLabel = "Late";

                cout << left << setw(18) << roll
                     << setw(25) << name
                     << setw(10) << statusLabel << "\n";
                count++;
            }
        }
    }

    if (count == 0) {
        cout << "  No attendance records found for this date.\n";
    }
    cout << string(55, '=') << "\n";
    cout << "  Total: " << count << " records\n\n";
}
