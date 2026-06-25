#include "student_ops.h"
#include "filehandler.h"
#include <iostream>
#include <sstream>

// ---- HELPERS ----

// Check if character is a digit
static bool isDigitChar(char c) {
    return c >= '0' && c <= '9';
}

// Manual string to double
static double strToDouble(const string& s) {
    double result = 0.0;
    double decimal = 0.0;
    double divisor = 1.0;
    bool pastDot = false;
    bool negative = false;
    int start = 0;

    if (!s.empty() && s[0] == '-') { negative = true; start = 1; }

    for (int i = start; i < (int)s.length(); i++) {
        if (s[i] == '.') {
            pastDot = true;
        } else if (isDigitChar(s[i])) {
            if (pastDot) {
                divisor *= 10.0;
                decimal += (s[i] - '0') / divisor;
            } else {
                result = result * 10 + (s[i] - '0');
            }
        }
    }

    result += decimal;
    if (negative) result = -result;
    return result;
}

// Manual int to string
static string intToStr(int n) {
    if (n == 0) return "0";
    string s = "";
    bool neg = false;
    if (n < 0) { neg = true; n = -n; }
    while (n > 0) {
        s = char('0' + n % 10) + s;
        n /= 10;
    }
    if (neg) s = "-" + s;
    return s;
}

// Manual double to string with 2 decimal places
static string doubleToStr(double val) {
    // Handle the integer part
    int intPart = (int)val;
    double fracPart = val - intPart;
    if (fracPart < 0) fracPart = -fracPart;

    // Round to 2 decimal places
    int frac = (int)(fracPart * 100 + 0.5);
    if (frac >= 100) { intPart++; frac -= 100; }

    string result = intToStr(intPart) + ".";
    if (frac < 10) result += "0";
    result += intToStr(frac);
    return result;
}

// ---- CONVERSION FUNCTIONS ----

Student rowToStudent(const vector<string>& row) {
    Student s;
    if (row.size() >= 6) {
        s.roll_no = row[0];
        s.name = row[1];
        s.department = row[2];
        s.semester = 0;
        for (int i = 0; i < (int)row[3].length(); i++) {
            if (isDigitChar(row[3][i])) s.semester = s.semester * 10 + (row[3][i] - '0');
        }
        s.cgpa = strToDouble(row[4]);
        s.status = row[5];
    }
    return s;
}

vector<string> studentToRow(const Student& s) {
    vector<string> row;
    row.push_back(s.roll_no);
    row.push_back(s.name);
    row.push_back(s.department);
    row.push_back(intToStr(s.semester));
    row.push_back(doubleToStr(s.cgpa));
    row.push_back(s.status);
    return row;
}

// ---- VALIDATE ROLL FORMAT: BSAI-YY-XXX ----
bool validateRoll(const string& roll) {
    // Must be exactly 11 characters: BSAI-YY-XXX
    if (roll.length() != 11) return false;

    // First 4 chars must be "BSAI"
    if (roll.substr(0, 4) != "BSAI") return false;

    // Position 4 must be '-'
    if (roll[4] != '-') return false;

    // Positions 5,6 must be digits (year)
    if (!isDigitChar(roll[5]) || !isDigitChar(roll[6])) return false;

    // Position 7 must be '-'
    if (roll[7] != '-') return false;

    // Positions 8,9,10 must be digits (number)
    if (!isDigitChar(roll[8]) || !isDigitChar(roll[9]) || !isDigitChar(roll[10])) return false;

    return true;
}

// ---- ADD STUDENT ----
bool addStudent() {
    string roll, name, dept;
    int sem;
    double cgpa;

    cout << "\n--- Add New Student ---\n";

    // Get and validate roll number
    cout << "Enter Roll Number (BSAI-YY-XXX): ";
    cin >> roll;

    if (!validateRoll(roll)) {
        cout << "Error: Invalid roll format. Must be BSAI-YY-XXX.\n";
        return false;
    }

    // Check for duplicate
    if (rowExists(STUDENTS_FILE, 0, roll)) {
        cout << "Error: Student with roll " << roll << " already exists.\n";
        return false;
    }

    // Get and validate name (no digits allowed)
    cin.ignore();
    cout << "Enter Name: ";
    getline(cin, name);

    for (int i = 0; i < (int)name.length(); i++) {
        if (isDigitChar(name[i])) {
            cout << "Error: Name cannot contain digits.\n";
            return false;
        }
    }
    if (name.empty()) {
        cout << "Error: Name cannot be empty.\n";
        return false;
    }

    // Get department
    cout << "Enter Department: ";
    getline(cin, dept);

    // Get semester
    cout << "Enter Semester: ";
    cin >> sem;
    if (sem < 1 || sem > 8) {
        cout << "Error: Semester must be between 1 and 8.\n";
        return false;
    }

    // Get and validate CGPA
    cout << "Enter CGPA (0.0 - 4.0): ";
    cin >> cgpa;
    if (cgpa < 0.0 || cgpa > 4.0) {
        cout << "Error: CGPA must be between 0.0 and 4.0.\n";
        return false;
    }

    // Build student and append
    Student s;
    s.roll_no = roll;
    s.name = name;
    s.department = dept;
    s.semester = sem;
    s.cgpa = cgpa;
    s.status = "active";

    appendTXT(STUDENTS_FILE, studentToRow(s));
    cout << "Student " << roll << " added successfully.\n";
    return true;
}

// ---- SEARCH BY ROLL ----
Student searchByRoll(const string& roll) {
    vector<string> row = findRow(STUDENTS_FILE, 0, roll);
    if (row.empty()) {
        Student empty;
        empty.roll_no = "";
        return empty;
    }
    return rowToStudent(row);
}

// ---- SEARCH BY NAME (substring match) ----
vector<Student> searchByName(const string& nameQuery) {
    vector<Student> results;
    vector<vector<string>> rows = readTXT(STUDENTS_FILE);

    // Convert query to lowercase for case-insensitive search
    string queryLower = "";
    for (int i = 0; i < (int)nameQuery.length(); i++) {
        char c = nameQuery[i];
        if (c >= 'A' && c <= 'Z') c = c + 32;
        queryLower += c;
    }

    for (int i = 0; i < (int)rows.size(); i++) {
        if (rows[i].size() >= 6) {
            // Convert name to lowercase
            string nameLower = "";
            for (int j = 0; j < (int)rows[i][1].length(); j++) {
                char c = rows[i][1][j];
                if (c >= 'A' && c <= 'Z') c = c + 32;
                nameLower += c;
            }

            // Check if queryLower is a substring of nameLower
            bool found = false;
            for (int k = 0; k <= (int)nameLower.length() - (int)queryLower.length(); k++) {
                bool match = true;
                for (int m = 0; m < (int)queryLower.length(); m++) {
                    if (nameLower[k + m] != queryLower[m]) {
                        match = false;
                        break;
                    }
                }
                if (match) { found = true; break; }
            }

            if (found) {
                results.push_back(rowToStudent(rows[i]));
            }
        }
    }

    return results;
}

// ---- UPDATE STUDENT ----
bool updateStudent(const string& roll, int fieldIndex, const string& newValue) {
    vector<vector<string>> rows = readTXT(STUDENTS_FILE);
    string header = getHeader(STUDENTS_FILE);
    bool found = false;

    for (int i = 0; i < (int)rows.size(); i++) {
        if (rows[i].size() >= 6 && rows[i][0] == roll) {
            // Validate based on field
            if (fieldIndex == 1) { // name
                for (int j = 0; j < (int)newValue.length(); j++) {
                    if (isDigitChar(newValue[j])) {
                        cout << "Error: Name cannot contain digits.\n";
                        return false;
                    }
                }
            } else if (fieldIndex == 4) { // cgpa
                double val = strToDouble(newValue);
                if (val < 0.0 || val > 4.0) {
                    cout << "Error: CGPA must be between 0.0 and 4.0.\n";
                    return false;
                }
            }

            rows[i][fieldIndex] = newValue;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Error: Student " << roll << " not found.\n";
        return false;
    }

    writeTXT(STUDENTS_FILE, header, rows);
    cout << "Student " << roll << " updated successfully.\n";
    return true;
}

// ---- SOFT DELETE ----
bool softDelete(const string& roll) {
    return updateStudent(roll, 5, "inactive");
}

// ---- LIST ACTIVE STUDENTS (Selection Sort by roll) ----
vector<Student> listActiveStudents() {
    vector<vector<string>> rows = readTXT(STUDENTS_FILE);
    vector<Student> active;

    // Filter active only
    for (int i = 0; i < (int)rows.size(); i++) {
        if (rows[i].size() >= 6 && rows[i][5] == "active") {
            active.push_back(rowToStudent(rows[i]));
        }
    }

    // Selection sort by roll_no (string comparison)
    for (int i = 0; i < (int)active.size() - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < (int)active.size(); j++) {
            if (active[j].roll_no < active[minIdx].roll_no) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            // Swap
            Student temp = active[i];
            active[i] = active[minIdx];
            active[minIdx] = temp;
        }
    }

    return active;
}
