#ifndef ATTENDANCE_H
#define ATTENDANCE_H

#include <string>
#include <vector>

using namespace std;

const string ATTENDANCE_FILE = "data/attendance_log.txt";

struct AttendanceRecord {
    string log_id;
    string roll_no;
    string course_code;
    string session_date;
    string status; // P, A, L
};

// Mark attendance for all enrolled students in a course for a given date
// Saves a backup before writing for undo capability
void markAttendance(const string& courseCode, const string& date);

// Compute attendance percentage for a student in a course
// Formula: (present + 0.5 * late) / totalSessions * 100.0
double getAttendancePct(const string& roll, const string& courseCode);

// Get students with attendance < 75% in a given course
vector<string> getShortageList(const string& courseCode);

// Undo the last attendance session (restore from backup)
bool undoLastSession();

// Print formatted daily attendance sheet for a given course and date
void printDailySheet(const string& courseCode, const string& date);

#endif
