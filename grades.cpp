#include "grades.h"
#include "filehandler.h"
#include "student_ops.h"
#include "attendance.h"
#include <iostream>
#include <iomanip>

// ---- HELPERS ----

static int strToInt(const string& s) {
    int result = 0;
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= '0' && s[i] <= '9')
            result = result * 10 + (s[i] - '0');
    }
    return result;
}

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

static string doubleToStr(double val) {
    int intPart = (int)val;
    double fracPart = val - intPart;
    if (fracPart < 0) fracPart = -fracPart;
    int frac = (int)(fracPart * 100 + 0.5);
    if (frac >= 100) { intPart++; frac -= 100; }

    string result = "";
    if (intPart == 0) result = "0";
    else {
        int tmp = intPart;
        while (tmp > 0) { result = char('0' + tmp % 10) + result; tmp /= 10; }
    }
    result += ".";
    if (frac < 10) result += "0";
    if (frac == 0) result += "0";
    else {
        string fs = "";
        int tmp2 = frac;
        while (tmp2 > 0) { fs = char('0' + tmp2 % 10) + fs; tmp2 /= 10; }
        result += fs;
    }
    return result;
}

static string intToStr(int n) {
    if (n == 0) return "0";
    string s = "";
    while (n > 0) { s = char('0' + n % 10) + s; n /= 10; }
    return s;
}

// ---- BEST THREE OF FIVE ----
double bestThreeOfFive(double quizzes[], int count) {
    // Handle edge case: fewer than 3 quizzes
    if (count <= 0) return 0.0;
    if (count <= 3) {
        double sum = 0;
        for (int i = 0; i < count; i++) sum += quizzes[i];
        return sum / count;
    }

    // Make a copy so we don't modify the original
    double temp[5];
    for (int i = 0; i < count; i++) temp[i] = quizzes[i];

    // Find and exclude the two lowest values using a loop
    // Pass 1: find the lowest, mark it
    int excludeCount = count - 3; // number of values to exclude (2 for 5 quizzes)

    for (int e = 0; e < excludeCount; e++) {
        int minIdx = 0;
        for (int i = 1; i < count; i++) {
            if (temp[i] < temp[minIdx]) {
                minIdx = i;
            }
        }
        // "Remove" by setting to a very high value so it won't be picked again
        temp[minIdx] = 999999.0;
    }

    // Average the remaining (those not set to 999999)
    double sum = 0.0;
    int kept = 0;
    for (int i = 0; i < count; i++) {
        if (temp[i] < 999999.0) {
            sum += temp[i];
            kept++;
        }
    }

    return (kept > 0) ? sum / kept : 0.0;
}

// ---- COMPUTE WEIGHTED TOTAL ----
double computeWeightedTotal(double quizAvg, double asgAvg, double mid, double finalExam) {
    // Normalize: quizzes out of 10, assignments out of 10, mid out of 40, final out of 60
    // Convert all to percentages first, then apply weights
    double quizPct = (quizAvg / 10.0) * 100.0;
    double asgPct = (asgAvg / 10.0) * 100.0;
    double midPct = (mid / 40.0) * 100.0;
    double finalPct = (finalExam / 60.0) * 100.0;

    return quizPct * 0.10 + asgPct * 0.10 + midPct * 0.30 + finalPct * 0.50;
}

// ---- GET LETTER GRADE ----
string getLetterGrade(double score) {
    if (score >= 85.0) return "A";
    if (score >= 80.0) return "B+";
    if (score >= 70.0) return "B";
    if (score >= 65.0) return "C+";
    if (score >= 60.0) return "C";
    if (score >= 50.0) return "D";
    return "F";
}

// ---- GPA POINTS FOR A LETTER ----
double gradeToPoints(const string& grade) {
    if (grade == "A")  return 4.0;
    if (grade == "B+") return 3.5;
    if (grade == "B")  return 3.0;
    if (grade == "C+") return 2.5;
    if (grade == "C")  return 2.0;
    if (grade == "D")  return 1.0;
    return 0.0; // F
}

// ---- ENTER MARKS (INTERACTIVE) ----
void enterMarks(const string& roll, const string& courseCode, int semester) {
    // Verify student exists and is active
    Student s = searchByRoll(roll);
    if (s.roll_no.empty() || s.status != "active") {
        cout << "Error: Student not found or inactive.\n";
        return;
    }

    cout << "\n--- Enter Marks for " << roll << " in " << courseCode << " ---\n";

    // Quizzes (up to 5, each out of 10)
    int quizCount;
    cout << "How many quizzes (1-5)? ";
    cin >> quizCount;
    if (quizCount < 1) quizCount = 1;
    if (quizCount > 5) quizCount = 5;

    double quizzes[5];
    for (int i = 0; i < quizCount; i++) {
        do {
            cout << "  Quiz " << (i + 1) << " (0-10): ";
            cin >> quizzes[i];
            if (quizzes[i] < 0 || quizzes[i] > 10)
                cout << "  Invalid. Must be 0-10.\n";
        } while (quizzes[i] < 0 || quizzes[i] > 10);
    }

    double quizAvg = bestThreeOfFive(quizzes, quizCount);

    // Assignments (up to 5, each out of 10)
    int asgCount;
    cout << "How many assignments (1-5)? ";
    cin >> asgCount;
    if (asgCount < 1) asgCount = 1;
    if (asgCount > 5) asgCount = 5;

    double assignments[5];
    double asgSum = 0.0;
    for (int i = 0; i < asgCount; i++) {
        do {
            cout << "  Assignment " << (i + 1) << " (0-10): ";
            cin >> assignments[i];
            if (assignments[i] < 0 || assignments[i] > 10)
                cout << "  Invalid. Must be 0-10.\n";
        } while (assignments[i] < 0 || assignments[i] > 10);
        asgSum += assignments[i];
    }
    double asgAvg = asgSum / asgCount;

    // Midterm (out of 40)
    double mid;
    do {
        cout << "Midterm (0-40): ";
        cin >> mid;
        if (mid < 0 || mid > 40) cout << "  Invalid. Must be 0-40.\n";
    } while (mid < 0 || mid > 40);

    // Final (out of 60)
    double finalExam;
    do {
        cout << "Final (0-60): ";
        cin >> finalExam;
        if (finalExam < 0 || finalExam > 60) cout << "  Invalid. Must be 0-60.\n";
    } while (finalExam < 0 || finalExam > 60);

    // Compute results
    double weighted = computeWeightedTotal(quizAvg, asgAvg, mid, finalExam);
    string letter = getLetterGrade(weighted);

    // Check attendance penalty
    double attPct = getAttendancePct(roll, courseCode);
    if (attPct < 75.0) {
        cout << "  WARNING: Attendance is " << fixed << setprecision(1) << attPct
             << "% (< 75%). Grade overridden to F.\n";
        letter = "F";
    }

    cout << "\n  Quiz Avg: " << fixed << setprecision(2) << quizAvg
         << " | Assignment Avg: " << asgAvg
         << " | Mid: " << mid
         << " | Final: " << finalExam << "\n";
    cout << "  Weighted Total: " << weighted << " | Grade: " << letter << "\n";

    // Check if grade already exists — update or add
    vector<vector<string>> grades = readTXT(GRADES_FILE);
    string header = getHeader(GRADES_FILE);
    bool updated = false;

    for (int i = 0; i < (int)grades.size(); i++) {
        if (grades[i].size() >= 3 && grades[i][0] == roll && grades[i][1] == courseCode) {
            // Update existing
            grades[i][2] = intToStr(semester);
            grades[i][3] = doubleToStr(quizAvg);
            grades[i][4] = doubleToStr(asgAvg);
            grades[i][5] = doubleToStr(mid);
            grades[i][6] = doubleToStr(finalExam);
            grades[i][7] = doubleToStr(weighted);
            grades[i][8] = letter;
            updated = true;
            break;
        }
    }

    if (updated) {
        writeTXT(GRADES_FILE, header, grades);
    } else {
        // Append new
        vector<string> row;
        row.push_back(roll);
        row.push_back(courseCode);
        row.push_back(intToStr(semester));
        row.push_back(doubleToStr(quizAvg));
        row.push_back(doubleToStr(asgAvg));
        row.push_back(doubleToStr(mid));
        row.push_back(doubleToStr(finalExam));
        row.push_back(doubleToStr(weighted));
        row.push_back(letter);
        appendTXT(GRADES_FILE, row);
    }

    cout << "Marks saved.\n";
}

// ---- COMPUTE GPA ----
double computeGPA(const string& roll, int semester) {
    vector<vector<string>> grades = readTXT(GRADES_FILE);
    vector<vector<string>> courses = readTXT("data/courses.txt");

    double totalPoints = 0.0;
    int totalCredits = 0;

    for (int i = 0; i < (int)grades.size(); i++) {
        if (grades[i].size() >= 9) {
            if (grades[i][0] == roll && strToInt(grades[i][2]) == semester) {
                string cCode = grades[i][1];
                string letter = grades[i][8];
                double points = gradeToPoints(letter);

                // Find credit hours for this course
                int credits = 0;
                for (int j = 0; j < (int)courses.size(); j++) {
                    if (courses[j].size() >= 3 && courses[j][0] == cCode) {
                        credits = strToInt(courses[j][2]);
                        break;
                    }
                }

                totalPoints += points * credits;
                totalCredits += credits;
            }
        }
    }

    if (totalCredits == 0) return 0.0;
    return totalPoints / totalCredits;
}

// ---- COMPUTE CLASS STATS ----
ClassStats computeClassStats(const string& courseCode) {
    vector<vector<string>> grades = readTXT(GRADES_FILE);
    ClassStats stats;
    stats.highest = 0; stats.lowest = 100; stats.mean = 0; stats.median = 0;

    // Collect all weighted totals for this course
    double scores[500]; // max students
    int count = 0;

    for (int i = 0; i < (int)grades.size(); i++) {
        if (grades[i].size() >= 8 && grades[i][1] == courseCode) {
            double score = strToDouble(grades[i][7]);
            scores[count] = score;
            count++;
        }
    }

    if (count == 0) return stats;

    // Highest and lowest
    stats.highest = scores[0];
    stats.lowest = scores[0];
    double sum = 0;

    for (int i = 0; i < count; i++) {
        if (scores[i] > stats.highest) stats.highest = scores[i];
        if (scores[i] < stats.lowest) stats.lowest = scores[i];
        sum += scores[i];
    }

    // Mean
    stats.mean = sum / count;

    // Median — need to sort using bubble sort (no algorithm library)
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (scores[j] > scores[j + 1]) {
                double temp = scores[j];
                scores[j] = scores[j + 1];
                scores[j + 1] = temp;
            }
        }
    }

    if (count % 2 == 0) {
        stats.median = (scores[count / 2 - 1] + scores[count / 2]) / 2.0;
    } else {
        stats.median = scores[count / 2];
    }

    return stats;
}

// ---- APPLY ATTENDANCE PENALTY ----
void applyAttendancePenalty(const string& roll, const string& courseCode) {
    double pct = getAttendancePct(roll, courseCode);
    if (pct >= 75.0) return; // no penalty needed

    // Override grade to F in grades file
    vector<vector<string>> grades = readTXT(GRADES_FILE);
    string header = getHeader(GRADES_FILE);

    for (int i = 0; i < (int)grades.size(); i++) {
        if (grades[i].size() >= 9 && grades[i][0] == roll && grades[i][1] == courseCode) {
            grades[i][8] = "F"; // override letter grade
            break;
        }
    }

    writeTXT(GRADES_FILE, header, grades);
}
