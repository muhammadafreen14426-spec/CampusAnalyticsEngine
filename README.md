# Campus Analytics Engine

A multi-file, menu-driven data analytics system for a fictional university campus. Built using only fundamental C++ programming constructs — no OOP, no STL algorithms, no `<ctime>`.

## Features

- **Student Management**: Add, search (by roll/name), update, soft-delete students with roll format validation (BSAI-YY-XXX)
- **Course Management**: Enroll/drop courses with prerequisite checking, seat availability, and credit load validation (max 21 hours)
- **Attendance Tracking**: Mark P/A/L attendance, compute percentages, flag <75% shortage, undo last session
- **Grade Management**: Enter quiz/assignment/mid/final marks, best-3-of-5 quizzes, weighted totals, letter grades, semester GPA, class statistics
- **Fee Tracking**: Record payments, compute late fines (2% per week, manual date arithmetic), generate formatted receipts
- **Reports**: Merit list, attendance defaulters, fee defaulters, semester results, department summary, export to file
- **Bonus**: Search-as-you-type with prefix matching

## How to Compile

### Using g++ (Command Line)
```bash
g++ -o campus main.cpp filehandler.cpp student_ops.cpp course_ops.cpp attendance.cpp grades.cpp fee_tracker.cpp reports.cpp
```

### Using VS Code
1. Open the project folder in VS Code
2. Use the integrated terminal to run the compile command above
3. Run with `./campus` (Linux/Mac) or `campus.exe` (Windows)

## How to Run

```bash
./campus
```

The program presents a 3-level nested menu:
1. **Level 1**: Choose a module (Students, Courses, Attendance, Grades, Fees, Reports)
2. **Level 2**: Choose an operation within the module
3. **Level 3**: Enter data as prompted

## File Structure

### Source Files (8 modules)
| File | Purpose |
|------|---------|
| `main.cpp` | Entry point, 3-level menu system |
| `filehandler.h/.cpp` | All TXT file read/write operations |
| `student_ops.h/.cpp` | Student CRUD with roll validation |
| `course_ops.h/.cpp` | Enrollment with prerequisite/capacity checks |
| `attendance.h/.cpp` | Attendance marking, percentage, undo |
| `grades.h/.cpp` | Marks entry, GPA calculation, class stats |
| `fee_tracker.h/.cpp` | Payments, late fines, receipt generation |
| `reports.h/.cpp` | Formatted reports and file export |

### Data Files (5 files in `/data`)
| File | Contents |
|------|----------|
| `students.txt` | Student records (roll, name, department, semester, CGPA, status) |
| `courses.txt` | Course catalog (code, name, credits, instructor, capacity, enrolled, prerequisite) |
| `enrollments.txt` | Student-course enrollments |
| `attendance_log.txt` | Attendance records (P/A/L per session) |
| `fees.txt` | Fee transactions and payment status |

## PF Concepts Used

- File I/O (ifstream, ofstream)
- Structs (no classes)
- Vectors and arrays
- Nested loops
- Selection sort and bubble sort (manual, no algorithm library)
- String operations (substr, character-by-character parsing)
- Enum types
- Functions across multiple files
- Manual date arithmetic (no ctime)
- Input validation
- Formatted output (iomanip)

## Sample Run

```
==================================================
      CAMPUS ANALYTICS ENGINE
==================================================
  1. Student Management
  2. Course Management
  3. Attendance Management
  4. Grades Management
  5. Fee Management
  6. Reports
  0. Exit
--------------------------------------------------
  Choice: 1

--- Student Management ---
  1. Add Student
  2. Search by Roll Number
  ...
```
