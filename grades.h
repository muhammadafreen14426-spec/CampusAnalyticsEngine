#ifndef GRADES_H
#define GRADES_H

#include <string>
#include <vector>

using namespace std;

const string GRADES_FILE = "data/grades.txt";

// Class statistics struct
struct ClassStats {
    double highest;
    double lowest;
    double mean;
    double median;
};

// Enter marks for a student in a course (interactive)
void enterMarks(const string& roll, const string& courseCode, int semester);

// Find and return the average of the best 3 out of up to 5 quiz marks
// Uses a loop to find the two lowest — no sort allowed
double bestThreeOfFive(double quizzes[], int count);

// Compute weighted total: quiz*0.10 + assignment*0.10 + mid*0.30 + final*0.50
double computeWeightedTotal(double quizAvg, double asgAvg, double mid, double finalExam);

// Map numeric score to letter grade
string getLetterGrade(double score);

// Compute semester GPA (credit-weighted average)
double computeGPA(const string& roll, int semester);

// Compute class statistics for a course (highest, lowest, mean, median)
ClassStats computeClassStats(const string& courseCode);

// Override grade to F if attendance < 75%
void applyAttendancePenalty(const string& roll, const string& courseCode);

// Get GPA points for a letter grade
double gradeToPoints(const string& grade);

#endif
