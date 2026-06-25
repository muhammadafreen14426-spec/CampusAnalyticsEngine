#include "course_ops.h"
#include "filehandler.h"
#include "student_ops.h"
#include <iostream>

// File path for grades (needed for prerequisite check)
const string GRADES_FILE_PATH = "data/grades.txt";

// ---- HELPERS ----

static int strToInt(const string& s) {
    int result = 0;
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= '0' && s[i] <= '9')
            result = result * 10 + (s[i] - '0');
    }
    return result;
}

static string intToStr(int n) {
    if (n == 0) return "0";
    string s = "";
    while (n > 0) {
        s = char('0' + n % 10) + s;
        n /= 10;
    }
    return s;
}

// ---- CONVERT ROW TO COURSE ----
Course rowToCourse(const vector<string>& row) {
    Course c;
    if (row.size() >= 7) {
        c.course_code = row[0];
        c.course_name = row[1];
        c.credit_hours = strToInt(row[2]);
        c.instructor = row[3];
        c.capacity = strToInt(row[4]);
        c.enrolled = strToInt(row[5]);
        c.prerequisite = row[6];
    }
    return c;
}

// ---- COUNT ACTIVE ENROLLMENTS IN A COURSE ----
static int countEnrolled(const string& courseCode) {
    vector<vector<string>> enrollments = readTXT(ENROLLMENTS_FILE);
    int count = 0;
    for (int i = 0; i < (int)enrollments.size(); i++) {
        if (enrollments[i].size() >= 6) {
            // col 2 = course_code, col 5 = status
            if (enrollments[i][2] == courseCode && enrollments[i][5] == "active") {
                count++;
            }
        }
    }
    return count;
}

// ---- CHECK IF STUDENT ALREADY ENROLLED ----
static bool isAlreadyEnrolled(const string& roll, const string& courseCode, int semester) {
    vector<vector<string>> enrollments = readTXT(ENROLLMENTS_FILE);
    for (int i = 0; i < (int)enrollments.size(); i++) {
        if (enrollments[i].size() >= 6) {
            if (enrollments[i][1] == roll &&
                enrollments[i][2] == courseCode &&
                enrollments[i][3] == intToStr(semester) &&
                enrollments[i][5] == "active") {
                return true;
            }
        }
    }
    return false;
}

// ---- GET CREDIT LOAD ----
int getCreditLoad(const string& roll, int semester) {
    vector<vector<string>> enrollments = readTXT(ENROLLMENTS_FILE);
    vector<vector<string>> courses = readTXT(COURSES_FILE);
    int totalCredits = 0;

    for (int i = 0; i < (int)enrollments.size(); i++) {
        if (enrollments[i].size() >= 6) {
            if (enrollments[i][1] == roll &&
                enrollments[i][3] == intToStr(semester) &&
                enrollments[i][5] == "active") {
                // Find this course's credit hours
                string cCode = enrollments[i][2];
                for (int j = 0; j < (int)courses.size(); j++) {
                    if (courses[j].size() >= 3 && courses[j][0] == cCode) {
                        totalCredits += strToInt(courses[j][2]);
                        break;
                    }
                }
            }
        }
    }

    return totalCredits;
}

// ---- CHECK PREREQUISITE ----
bool checkPrerequisite(const string& roll, const string& courseCode) {
    // Find the course
    vector<string> courseRow = findRow(COURSES_FILE, 0, courseCode);
    if (courseRow.size() < 7) return false;

    string prereq = courseRow[6];

    // If no prerequisite, pass
    if (prereq == "NONE") return true;

    // Check grades file for a non-F grade in the prerequisite course
    vector<vector<string>> grades = readTXT(GRADES_FILE_PATH);
    for (int i = 0; i < (int)grades.size(); i++) {
        if (grades[i].size() >= 9) {
            // col 0 = roll, col 1 = course_code, col 8 = letter_grade
            if (grades[i][0] == roll && grades[i][1] == prereq) {
                if (grades[i][8] != "F") {
                    return true; // passed the prerequisite
                }
            }
        }
    }

    return false; // no passing grade found
}

// ---- ENROLL STUDENT ----
EnrollResult enrollStudent(const string& roll, const string& courseCode, int semester) {
    // 1. Check student is active
    Student s = searchByRoll(roll);
    if (s.roll_no.empty() || s.status != "active") {
        return ENROLL_STUDENT_INACTIVE;
    }

    // 2. Check course exists
    vector<string> courseRow = findRow(COURSES_FILE, 0, courseCode);
    if (courseRow.empty()) {
        return ENROLL_COURSE_NOT_FOUND;
    }
    Course c = rowToCourse(courseRow);

    // 3. Check seats available
    int currentEnrolled = countEnrolled(courseCode);
    if (currentEnrolled >= c.capacity) {
        return ENROLL_NO_SEATS;
    }

    // 4. Check not already enrolled
    if (isAlreadyEnrolled(roll, courseCode, semester)) {
        return ENROLL_ALREADY_ENROLLED;
    }

    // 5. Check credit load <= 21
    int currentLoad = getCreditLoad(roll, semester);
    if (currentLoad + c.credit_hours > 21) {
        return ENROLL_CREDIT_OVERLOAD;
    }

    // 6. Check prerequisite
    if (!checkPrerequisite(roll, courseCode)) {
        return ENROLL_PREREQ_NOT_MET;
    }

    // All checks passed — create enrollment
    string newID = generateNextID(ENROLLMENTS_FILE, "E", 4);
    // Get today's date placeholder (manual — no ctime)
    string today = "25-06-2026"; // placeholder date

    vector<string> newRow;
    newRow.push_back(newID);
    newRow.push_back(roll);
    newRow.push_back(courseCode);
    newRow.push_back(intToStr(semester));
    newRow.push_back(today);
    newRow.push_back("active");

    appendTXT(ENROLLMENTS_FILE, newRow);

    // Update enrolled count in courses.txt
    vector<vector<string>> allCourses = readTXT(COURSES_FILE);
    string courseHeader = getHeader(COURSES_FILE);
    for (int i = 0; i < (int)allCourses.size(); i++) {
        if (allCourses[i].size() >= 7 && allCourses[i][0] == courseCode) {
            int newCount = countEnrolled(courseCode);
            allCourses[i][5] = intToStr(newCount);
            break;
        }
    }
    writeTXT(COURSES_FILE, courseHeader, allCourses);

    return ENROLL_SUCCESS;
}

// ---- DROP COURSE ----
bool dropCourse(const string& roll, const string& courseCode, int semester) {
    // Check: no attendance rows exist for this student+course in this semester
    vector<vector<string>> attendance = readTXT("data/attendance_log.txt");
    for (int i = 0; i < (int)attendance.size(); i++) {
        if (attendance[i].size() >= 5) {
            if (attendance[i][1] == roll && attendance[i][2] == courseCode) {
                cout << "Error: Cannot drop — attendance records exist for this enrollment.\n";
                return false;
            }
        }
    }

    // Find and update enrollment status to "dropped"
    vector<vector<string>> enrollments = readTXT(ENROLLMENTS_FILE);
    string header = getHeader(ENROLLMENTS_FILE);
    bool found = false;

    for (int i = 0; i < (int)enrollments.size(); i++) {
        if (enrollments[i].size() >= 6) {
            if (enrollments[i][1] == roll &&
                enrollments[i][2] == courseCode &&
                enrollments[i][3] == intToStr(semester) &&
                enrollments[i][5] == "active") {
                enrollments[i][5] = "dropped";
                found = true;
                break;
            }
        }
    }

    if (!found) {
        cout << "Error: No active enrollment found.\n";
        return false;
    }

    writeTXT(ENROLLMENTS_FILE, header, enrollments);

    // Update enrolled count in courses.txt
    vector<vector<string>> allCourses = readTXT(COURSES_FILE);
    string courseHeader = getHeader(COURSES_FILE);
    for (int i = 0; i < (int)allCourses.size(); i++) {
        if (allCourses[i].size() >= 7 && allCourses[i][0] == courseCode) {
            int newCount = countEnrolled(courseCode);
            allCourses[i][5] = intToStr(newCount);
            break;
        }
    }
    writeTXT(COURSES_FILE, courseHeader, allCourses);

    cout << "Course " << courseCode << " dropped for student " << roll << ".\n";
    return true;
}

// ---- LIST ENROLLED STUDENTS IN A COURSE ----
vector<string> listEnrolledStudents(const string& courseCode) {
    vector<string> rolls;
    vector<vector<string>> enrollments = readTXT(ENROLLMENTS_FILE);

    for (int i = 0; i < (int)enrollments.size(); i++) {
        if (enrollments[i].size() >= 6) {
            if (enrollments[i][2] == courseCode && enrollments[i][5] == "active") {
                rolls.push_back(enrollments[i][1]);
            }
        }
    }

    return rolls;
}

// ---- RESULT TO STRING ----
string enrollResultToString(EnrollResult result) {
    if (result == ENROLL_SUCCESS)           return "Enrollment successful.";
    if (result == ENROLL_STUDENT_INACTIVE)  return "Error: Student is inactive or not found.";
    if (result == ENROLL_COURSE_NOT_FOUND)  return "Error: Course not found.";
    if (result == ENROLL_NO_SEATS)          return "Error: No seats available.";
    if (result == ENROLL_ALREADY_ENROLLED)  return "Error: Student already enrolled.";
    if (result == ENROLL_CREDIT_OVERLOAD)   return "Error: Credit load would exceed 21 hours.";
    if (result == ENROLL_PREREQ_NOT_MET)    return "Error: Prerequisite not met.";
    return "Unknown error.";
}
