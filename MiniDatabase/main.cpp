

#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <cctype>

using namespace std;

// Store all records in one database
vector<map<string, string>> database;


// FUNCTION 1: Insert a new record
void insertRecord(string line) {

    stringstream ss(line);
    string command;
    string token;

    ss >> command;

    map<string, string> record;

    // Read every key=value pair
    while (ss >> token) {

        size_t pos = token.find('=');

        if (pos == string::npos) {
            cout << "Error: Invalid format. Use key=value.\n";
            return;
        }

        string key = token.substr(0, pos);
        string value = token.substr(pos + 1);

        if (key.empty() || value.empty()) {
            cout << "Error: Key and value cannot be empty.\n";
            return;
        }

        if (record.find(key) != record.end()) {
            cout << "Error: Duplicate key: " << key << "\n";
            return;
        }

        record[key] = value;
    }

    if (record.empty()) {
        cout << "Error: No record data provided.\n";
        return;
    }

    database.push_back(record);

    cout << "Record inserted successfully!\n";
}


// FUNCTION 2: Display all records
void selectAll() {

    if (database.empty()) {
        cout << "Database is empty.\n";
        return;
    }

    // Find all unique column names
    vector<string> columns;

    for (const auto& record : database) {

        for (const auto& field : record) {

            if (find(columns.begin(), columns.end(),
                     field.first) == columns.end()) {

                columns.push_back(field.first);
            }
        }
    }

    // Calculate column widths
    vector<int> widths(columns.size(), 10);

    for (size_t i = 0; i < columns.size(); i++) {

        widths[i] = max(widths[i],
                        static_cast<int>(columns[i].length()));

        for (const auto& record : database) {

            auto it = record.find(columns[i]);

            if (it != record.end()) {
                widths[i] = max(
                    widths[i],
                    static_cast<int>(it->second.length())
                );
            }
        }

        widths[i] += 2;
    }

    // Print table header
    cout << "\n";

    for (int width : widths) {
        cout << "+" << string(width, '-');
    }

    cout << "+\n";

    for (size_t i = 0; i < columns.size(); i++) {

        cout << "|" << left
             << setw(widths[i]) << columns[i];
    }

    cout << "|\n";

    for (int width : widths) {
        cout << "+" << string(width, '-');
    }

    cout << "+\n";

    // Print all records
    for (const auto& record : database) {

        for (size_t i = 0; i < columns.size(); i++) {

            auto it = record.find(columns[i]);

            string value = "";

            if (it != record.end()) {
                value = it->second;
            }

            cout << "|" << left
                 << setw(widths[i]) << value;
        }

        cout << "|\n";
    }

    // Print bottom border
    for (int width : widths) {
        cout << "+" << string(width, '-');
    }

    cout << "+\n\n";
}


// FUNCTION 3: Display available commands
void help() {

    cout << "\n========== HELP ==========\n";

    cout << "1. INSERT key=value key=value\n";
    cout << "   Example: INSERT name=Asha age=21\n\n";

    cout << "2. SELECT ALL\n";
    cout << "   Displays all stored records.\n\n";

    cout << "3. HELP\n";
    cout << "   Displays available commands.\n\n";

    cout << "4. QUIT\n";
    cout << "   Exits the database.\n";

    cout << "==========================\n\n";
}


// FUNCTION 4: Main program
int main() {

    string line;

    cout << "================================\n";
    cout << "     MINI DATABASE SYSTEM\n";
    cout << "================================\n";

    cout << "Type HELP to see available commands.\n\n";

    while (true) {

        cout << "DB > ";

        if (!getline(cin, line)) {
            cout << "\nGoodbye!\n";
            break;
        }

        // Ignore empty commands
        if (line.find_first_not_of(" \t") == string::npos) {
            cout << "Error: Empty command.\n";
            continue;
        }

        stringstream ss(line);
        string command;

        ss >> command;

        // Convert command to uppercase
        transform(command.begin(), command.end(),
                  command.begin(),
                  [](unsigned char c) {
                      return static_cast<char>(toupper(c));
                  });

        // INSERT command
        if (command == "INSERT") {

            insertRecord(line);

        }

        // SELECT ALL command
        else if (command == "SELECT") {

            string option;
            ss >> option;

            transform(option.begin(), option.end(),
                      option.begin(),
                      [](unsigned char c) {
                          return static_cast<char>(toupper(c));
                      });

            if (option == "ALL" && !(ss >> ws).eof()) {
                cout << "Error: Unexpected extra input after SELECT ALL.\n";
            }
            else if (option == "ALL") {
                selectAll();
            }
            else {
                cout << "Error: Use SELECT ALL.\n";
            }

        }

        // HELP command
        else if (command == "HELP") {

            string extra;

            if (ss >> extra) {
                cout << "Error: HELP does not accept extra arguments.\n";
            }
            else {
                help();
            }

        }

        // QUIT command
        else if (command == "QUIT") {

            string extra;

            if (ss >> extra) {
                cout << "Error: QUIT does not accept extra arguments.\n";
            }
            else {
                cout << "Goodbye! Database closed.\n";
                break;
            }

        }

        // Unknown command
        else {

            cout << "Error: Unknown command.\n";
            cout << "Type HELP to see available commands.\n";

        }
    }

    return 0;
}
