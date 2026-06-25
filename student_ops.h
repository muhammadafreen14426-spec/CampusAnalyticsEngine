#ifndef STUDENT_OPS_H
#define STUDENT_OPS_H

#include <string>
#include <vector>

using namespace std;

// File path constant
const string STUDENTS_FILE = "data/students.txt";

// Student struct
struct Student {
    string roll_no;
    string name;
    string department;
    int semester;
    double cgpa;
    string status;
};

// Convert a raw row (vector<string>) to a Student struct
Student rowToStudent(const vector<string>& row);

// Convert a Student struct back to a raw row
vector<string> studentToRow(const Student& s);

// Add a new student with full validation
// Returns true on success, false on validation failure
bool addStudent();

// Search by roll number, returns student details or empty struct
Student searchByRoll(const string& roll);

// Search by name substring, returns all matching students
vector<Student> searchByName(const string& nameQuery);

// Update a student field (not roll_no). fieldIndex: 1=name, 2=dept, 3=semester, 4=cgpa, 5=status
bool updateStudent(const string& roll, int fieldIndex, const string& newValue);

// Soft delete: sets status to "inactive"
bool softDelete(const string& roll);

// Returns all active students sorted by roll number (selection sort)
vector<Student> listActiveStudents();

// Validates roll format: BSAI-YY-XXX
bool validateRoll(const string& roll);

#endif
