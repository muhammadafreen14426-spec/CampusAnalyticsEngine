#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <string>
#include <vector>

using namespace std;

// Reads a TXT/CSV file, skips the header row, returns all data rows
// Each row is a vector<string> of fields parsed character-by-character
vector<vector<string>> readTXT(const string& filename);

// Overwrites the file: writes header row, then all data rows
// Fields containing commas are wrapped in quotes
void writeTXT(const string& filename, const string& header, const vector<vector<string>>& rows);

// Appends a single row to the end of the file without loading it all
void appendTXT(const string& filename, const vector<string>& row);

// Linear search: finds the first row where column at colIndex matches value
// Returns the matching row, or an empty vector if not found
vector<string> findRow(const string& filename, int colIndex, const string& value);

// Returns true if ANY row in the file has a matching value at colIndex
bool rowExists(const string& filename, int colIndex, const string& value);

// Helper: reads just the header line of a file (first line)
string getHeader(const string& filename);

// Helper: generates the next ID given a prefix and the file
// e.g., prefix="L", file has L01276 -> returns "L01277"
string generateNextID(const string& filename, const string& prefix, int width);

#endif
