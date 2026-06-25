#include "filehandler.h"
#include <fstream>
#include <iostream>
#include <sstream>

// ---- CSV LINE PARSER (character loop, no getline split) ----
// Handles quoted fields like "Khan, Ahmed" where commas are inside quotes
static vector<string> parseLine(const string& line) {
    vector<string> fields;
    string current = "";
    bool inQuotes = false;

    for (int i = 0; i < (int)line.length(); i++) {
        char c = line[i];

        if (c == '"') {
            inQuotes = !inQuotes;       // toggle quote mode
        } else if (c == ',' && !inQuotes) {
            fields.push_back(current);   // field complete
            current = "";
        } else if (c == '\r') {
            // skip carriage return (Windows line endings)
        } else {
            current += c;               // build field character by character
        }
    }
    fields.push_back(current);           // push last field
    return fields;
}

// ---- BUILD OUTPUT LINE ----
// Wraps fields containing commas in quotes
static string buildLine(const vector<string>& row) {
    string line = "";
    for (int i = 0; i < (int)row.size(); i++) {
        if (i > 0) line += ",";

        // Check if field contains a comma -> wrap in quotes
        bool hasComma = false;
        for (int j = 0; j < (int)row[i].length(); j++) {
            if (row[i][j] == ',') { hasComma = true; break; }
        }

        if (hasComma) {
            line += "\"" + row[i] + "\"";
        } else {
            line += row[i];
        }
    }
    return line;
}

// ---- READ ENTIRE FILE (skip header) ----
vector<vector<string>> readTXT(const string& filename) {
    vector<vector<string>> rows;
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Error: Cannot open file " << filename << endl;
        return rows;
    }

    string line;
    bool isHeader = true;

    while (getline(file, line)) {
        // Remove trailing \r if present (Windows files)
        if (!line.empty() && line[line.length() - 1] == '\r') {
            line = line.substr(0, line.length() - 1);
        }

        if (line.empty()) continue;

        if (isHeader) {
            isHeader = false;   // skip first line (header)
            continue;
        }

        vector<string> fields = parseLine(line);
        rows.push_back(fields);
    }

    file.close();
    return rows;
}

// ---- OVERWRITE FILE ----
void writeTXT(const string& filename, const string& header, const vector<vector<string>>& rows) {
    ofstream file(filename);

    if (!file.is_open()) {
        cout << "Error: Cannot open file " << filename << " for writing." << endl;
        return;
    }

    file << header << "\n";
    for (int i = 0; i < (int)rows.size(); i++) {
        file << buildLine(rows[i]) << "\n";
    }

    file.close();
}

// ---- APPEND SINGLE ROW ----
void appendTXT(const string& filename, const vector<string>& row) {
    ofstream file(filename, ios::app);

    if (!file.is_open()) {
        cout << "Error: Cannot open file " << filename << " for appending." << endl;
        return;
    }

    file << buildLine(row) << "\n";
    file.close();
}

// ---- FIND ROW BY COLUMN VALUE ----
vector<string> findRow(const string& filename, int colIndex, const string& value) {
    vector<vector<string>> rows = readTXT(filename);

    for (int i = 0; i < (int)rows.size(); i++) {
        if (colIndex < (int)rows[i].size()) {
            if (rows[i][colIndex] == value) {
                return rows[i];
            }
        }
    }

    return vector<string>(); // empty = not found
}

// ---- CHECK IF ROW EXISTS ----
bool rowExists(const string& filename, int colIndex, const string& value) {
    vector<string> row = findRow(filename, colIndex, value);
    return !row.empty();
}

// ---- GET HEADER LINE ----
string getHeader(const string& filename) {
    ifstream file(filename);
    string header = "";

    if (file.is_open()) {
        getline(file, header);
        // Remove trailing \r
        if (!header.empty() && header[header.length() - 1] == '\r') {
            header = header.substr(0, header.length() - 1);
        }
        file.close();
    }

    return header;
}

// ---- GENERATE NEXT AUTO-INCREMENT ID ----
// Scans file for the highest numeric part of IDs with given prefix, returns next
string generateNextID(const string& filename, const string& prefix, int width) {
    vector<vector<string>> rows = readTXT(filename);
    int maxNum = 0;

    for (int i = 0; i < (int)rows.size(); i++) {
        if (!rows[i].empty()) {
            string id = rows[i][0]; // ID is always first column
            // Extract numeric part after prefix
            if (id.length() > prefix.length()) {
                string numStr = id.substr(prefix.length());
                int num = 0;
                // Manual string to int (no stoi for safety)
                for (int j = 0; j < (int)numStr.length(); j++) {
                    if (numStr[j] >= '0' && numStr[j] <= '9') {
                        num = num * 10 + (numStr[j] - '0');
                    }
                }
                if (num > maxNum) maxNum = num;
            }
        }
    }

    maxNum++;

    // Format with leading zeros to match width
    string numStr = "";
    int temp = maxNum;
    while (temp > 0) {
        numStr = char('0' + temp % 10) + numStr;
        temp /= 10;
    }
    while ((int)numStr.length() < width) {
        numStr = "0" + numStr;
    }

    return prefix + numStr;
}
