#ifndef COURSE_OPS_H
#define COURSE_OPS_H

#include <string>
#include <vector>

using namespace std;

const string COURSES_FILE = "data/courses.txt";
const string ENROLLMENTS_FILE = "data/enrollments.txt";

// Enrollment result enum
enum EnrollResult {
    ENROLL_SUCCESS,
    ENROLL_STUDENT_INACTIVE,
    ENROLL_COURSE_NOT_FOUND,
    ENROLL_NO_SEATS,
    ENROLL_ALREADY_ENROLLED,
    ENROLL_CREDIT_OVERLOAD,
    ENROLL_PREREQ_NOT_MET
};

struct Course {
    string course_code;
    string course_name;
    int credit_hours;
    string instructor;
    int capacity;
    int enrolled;
    string prerequisite;
};

struct Enrollment {
    string enrollment_id;
    string roll_no;
    string course_code;
    int semester;
    string enrollment_date;
    string status;
};

// Convert raw row to Course struct
Course rowToCourse(const vector<string>& row);

// Enroll a student in a course with all prerequisite/capacity/credit checks
EnrollResult enrollStudent(const string& roll, const string& courseCode, int semester);

// Drop a course (only if no attendance exists for this student+course+semester)
bool dropCourse(const string& roll, const string& courseCode, int semester);

// Sum credit hours of all active enrollments for a student in a given semester
int getCreditLoad(const string& roll, int semester);

// Check if student has passed the prerequisite for a course (non-F grade)
bool checkPrerequisite(const string& roll, const string& courseCode);

// Get all actively enrolled students in a course
vector<string> listEnrolledStudents(const string& courseCode);

// Get enrollment result as readable string
string enrollResultToString(EnrollResult result);

#endif
