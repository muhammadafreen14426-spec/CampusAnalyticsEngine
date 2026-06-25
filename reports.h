#ifndef REPORTS_H
#define REPORTS_H

#include <string>

using namespace std;

// Print merit list: all active students sorted by CGPA descending
void printMeritList();

// Print students with attendance < 75% in any course
void printAttendanceDefaulters();

// Print fee defaulters with outstanding amount and weeks overdue
void printFeeDefaulters();

// Print full semester result sheet with grade, GPA, attendance status
void printSemesterResult(int semester);

// Group students by department, show count, avg CGPA, pass rate
void printDepartmentSummary();

// Export a chosen report to a .txt file using cout redirection
void exportReportToFile(int reportChoice);

#endif
