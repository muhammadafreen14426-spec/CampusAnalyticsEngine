#ifndef FEE_TRACKER_H
#define FEE_TRACKER_H

#include <string>
#include <vector>

using namespace std;

const string FEES_FILE = "data/fees.txt";

struct FeeRecord {
    string fee_id;
    string roll_no;
    int semester;
    double total_fee;
    double amount_paid;
    string due_date;
    string payment_date;
    string payment_method;
    string status;
};

// Convert raw row to FeeRecord
FeeRecord rowToFee(const vector<string>& row);

// Record a payment for a student
bool recordPayment(const string& roll, double amount, const string& paymentDate, const string& method);

// Compute late fine: 2% of total_fee per complete week overdue
double computeLateFine(const string& roll, int semester);

// Calculate days between two DD-MM-YYYY dates (manual, no ctime)
int daysBetween(const string& date1, const string& date2);

// Generate formatted receipt
void generateReceipt(const string& roll, int semester);

// Get all students with outstanding balance past due date, sorted by amount (bubble sort)
vector<FeeRecord> getDefaulters();

// Validate DD-MM-YYYY date format using string checks
bool validateDate(const string& date);

#endif
