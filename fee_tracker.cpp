#include "fee_tracker.h"
#include "filehandler.h"
#include "student_ops.h"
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
    else { int t = intPart; while (t > 0) { result = char('0' + t % 10) + result; t /= 10; } }
    result += ".";
    if (frac < 10) result += "0";
    if (frac == 0) result += "0";
    else { string fs = ""; int t2 = frac; while (t2 > 0) { fs = char('0' + t2 % 10) + fs; t2 /= 10; } result += fs; }
    return result;
}

// ---- CONVERT ROW TO FEE RECORD ----
FeeRecord rowToFee(const vector<string>& row) {
    FeeRecord f;
    if (row.size() >= 9) {
        f.fee_id = row[0];
        f.roll_no = row[1];
        f.semester = strToInt(row[2]);
        f.total_fee = strToDouble(row[3]);
        f.amount_paid = strToDouble(row[4]);
        f.due_date = row[5];
        f.payment_date = row[6];
        f.payment_method = row[7];
        f.status = row[8];
    }
    return f;
}

// ---- VALIDATE DATE FORMAT DD-MM-YYYY ----
bool validateDate(const string& date) {
    if (date.length() != 10) return false;

    // Check format: DD-MM-YYYY
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) {
            if (date[i] != '-') return false;
        } else {
            if (date[i] < '0' || date[i] > '9') return false;
        }
    }

    int day = (date[0] - '0') * 10 + (date[1] - '0');
    int month = (date[3] - '0') * 10 + (date[4] - '0');

    if (month < 1 || month > 12) return false;
    if (day < 1 || day > 31) return false;

    return true;
}

// ---- IS LEAP YEAR ----
static bool isLeapYear(int year) {
    if (year % 400 == 0) return true;
    if (year % 100 == 0) return false;
    if (year % 4 == 0) return true;
    return false;
}

// ---- CONVERT DD-MM-YYYY TO TOTAL DAYS FROM REFERENCE ----
// Counts total days from a reference point (year 0) for comparison
static int dateToDays(const string& date) {
    // Parse DD-MM-YYYY
    int day = (date[0] - '0') * 10 + (date[1] - '0');
    int month = (date[3] - '0') * 10 + (date[4] - '0');
    int year = (date[6] - '0') * 1000 + (date[7] - '0') * 100
             + (date[8] - '0') * 10 + (date[9] - '0');

    // Month lengths
    int monthDays[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // Count days from all complete years
    int total = 0;
    for (int y = 1; y < year; y++) {
        total += isLeapYear(y) ? 366 : 365;
    }

    // Add days from complete months in current year
    for (int m = 0; m < month - 1; m++) {
        total += monthDays[m];
        if (m == 1 && isLeapYear(year)) total += 1; // Feb in leap year
    }

    // Add remaining days
    total += day;

    return total;
}

// ---- DAYS BETWEEN TWO DATES ----
int daysBetween(const string& date1, const string& date2) {
    // Handle invalid/placeholder dates
    if (date1 == "00-00-0000" || date2 == "00-00-0000") return 0;

    int days1 = dateToDays(date1);
    int days2 = dateToDays(date2);

    int diff = days2 - days1;
    if (diff < 0) diff = -diff; // absolute value

    return diff;
}

// ---- RECORD PAYMENT ----
bool recordPayment(const string& roll, double amount, const string& paymentDate, const string& method) {
    if (!validateDate(paymentDate)) {
        cout << "Error: Invalid date format. Use DD-MM-YYYY.\n";
        return false;
    }

    vector<vector<string>> fees = readTXT(FEES_FILE);
    string header = getHeader(FEES_FILE);
    bool found = false;

    for (int i = 0; i < (int)fees.size(); i++) {
        if (fees[i].size() >= 9 && fees[i][1] == roll) {
            double totalFee = strToDouble(fees[i][3]);
            double currentPaid = strToDouble(fees[i][4]);
            double newPaid = currentPaid + amount;

            fees[i][4] = doubleToStr(newPaid);
            fees[i][6] = paymentDate;
            fees[i][7] = method;

            // Update status
            if (newPaid >= totalFee) {
                // Check if paid late
                string dueDate = fees[i][5];
                if (dueDate != "00-00-0000") {
                    int dueDays = dateToDays(dueDate);
                    int paidDays = dateToDays(paymentDate);
                    if (paidDays > dueDays) {
                        fees[i][8] = "paid_late";
                    } else {
                        fees[i][8] = "paid";
                    }
                } else {
                    fees[i][8] = "paid";
                }
            } else {
                fees[i][8] = "partial";
            }

            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Error: No fee record found for " << roll << ".\n";
        return false;
    }

    writeTXT(FEES_FILE, header, fees);
    cout << "Payment of " << fixed << setprecision(2) << amount << " recorded for " << roll << ".\n";
    return true;
}

// ---- COMPUTE LATE FINE ----
double computeLateFine(const string& roll, int semester) {
    vector<vector<string>> fees = readTXT(FEES_FILE);

    for (int i = 0; i < (int)fees.size(); i++) {
        if (fees[i].size() >= 9 && fees[i][1] == roll && strToInt(fees[i][2]) == semester) {
            string dueDate = fees[i][5];
            string paidDate = fees[i][6];
            double totalFee = strToDouble(fees[i][3]);

            // If not paid yet (00-00-0000), compute fine from due_date to "today"
            // For this project, we use the paid date if available
            if (paidDate == "00-00-0000") {
                // Still unpaid — fine accumulates (use a reference "today" date)
                // Using 25-06-2026 as current date
                int daysLate = daysBetween(dueDate, "25-06-2026");
                int completeWeeks = daysLate / 7;
                return totalFee * 0.02 * completeWeeks;
            }

            // Check if paid after due date
            int dueDays = dateToDays(dueDate);
            int paidDays = dateToDays(paidDate);

            if (paidDays <= dueDays) return 0.0; // paid on time

            int daysLate = paidDays - dueDays;
            int completeWeeks = daysLate / 7;

            return totalFee * 0.02 * completeWeeks; // 2% per complete week
        }
    }

    return 0.0;
}

// ---- GENERATE RECEIPT ----
void generateReceipt(const string& roll, int semester) {
    vector<vector<string>> fees = readTXT(FEES_FILE);

    for (int i = 0; i < (int)fees.size(); i++) {
        if (fees[i].size() >= 9 && fees[i][1] == roll && strToInt(fees[i][2]) == semester) {
            FeeRecord f = rowToFee(fees[i]);
            Student s = searchByRoll(roll);
            double lateFine = computeLateFine(roll, semester);
            double balance = f.total_fee + lateFine - f.amount_paid;
            if (balance < 0) balance = 0;

            cout << "\n" << string(50, '=') << "\n";
            cout << "           CAMPUS ANALYTICS ENGINE\n";
            cout << "              FEE RECEIPT\n";
            cout << string(50, '=') << "\n";
            cout << left << setw(20) << "  Fee ID:" << f.fee_id << "\n";
            cout << left << setw(20) << "  Roll No:" << f.roll_no << "\n";
            cout << left << setw(20) << "  Name:" << (s.roll_no.empty() ? "N/A" : s.name) << "\n";
            cout << left << setw(20) << "  Semester:" << f.semester << "\n";
            cout << string(50, '-') << "\n";
            cout << left << setw(30) << "  Tuition Fee:" << right << setw(15) << fixed << setprecision(2) << f.total_fee << "\n";
            if (lateFine > 0) {
                cout << left << setw(30) << "  Late Fine:" << right << setw(15) << lateFine << "\n";
            }
            cout << string(50, '-') << "\n";
            cout << left << setw(30) << "  Total Due:" << right << setw(15) << f.total_fee + lateFine << "\n";
            cout << left << setw(30) << "  Amount Paid:" << right << setw(15) << f.amount_paid << "\n";
            cout << left << setw(30) << "  Balance:" << right << setw(15) << balance << "\n";
            cout << string(50, '-') << "\n";
            cout << left << setw(20) << "  Due Date:" << f.due_date << "\n";
            cout << left << setw(20) << "  Paid Date:" << f.payment_date << "\n";
            cout << left << setw(20) << "  Method:" << f.payment_method << "\n";
            cout << left << setw(20) << "  Status:" << f.status << "\n";
            cout << string(50, '=') << "\n\n";
            return;
        }
    }

    cout << "No fee record found for " << roll << " in semester " << semester << ".\n";
}

// ---- GET DEFAULTERS ----
vector<FeeRecord> getDefaulters() {
    vector<vector<string>> fees = readTXT(FEES_FILE);
    vector<FeeRecord> defaulters;

    for (int i = 0; i < (int)fees.size(); i++) {
        if (fees[i].size() >= 9) {
            FeeRecord f = rowToFee(fees[i]);
            double balance = f.total_fee - f.amount_paid;

            if (balance > 0) {
                // Check if past due date
                // For unpaid (00-00-0000 payment date), they are definitely overdue
                if (f.payment_date == "00-00-0000" || f.status == "unpaid" || f.status == "partial") {
                    defaulters.push_back(f);
                }
            }
        }
    }

    // Bubble sort by outstanding amount (descending)
    for (int i = 0; i < (int)defaulters.size() - 1; i++) {
        for (int j = 0; j < (int)defaulters.size() - 1 - i; j++) {
            double bal1 = defaulters[j].total_fee - defaulters[j].amount_paid;
            double bal2 = defaulters[j + 1].total_fee - defaulters[j + 1].amount_paid;
            if (bal2 > bal1) {
                // Swap
                FeeRecord temp = defaulters[j];
                defaulters[j] = defaulters[j + 1];
                defaulters[j + 1] = temp;
            }
        }
    }

    return defaulters;
}
