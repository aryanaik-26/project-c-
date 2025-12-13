/*
 * ============================================================================
 *          HOSTEL OUTING & LEAVE MANAGEMENT SYSTEM
 * ============================================================================
 * 
 * This is a beginner-friendly C++ console application that helps hostel
 * wardens manage student outing and leave requests digitally.
 * 
 * WHAT THIS PROGRAM DOES:
 * - Records student leave/outing details
 * - Stores all records in a file (so data is saved permanently)
 * - Allows searching for student records
 * - Tracks whether students have returned or not
 * 
 * CONCEPTS USED:
 * - Variables (to store data temporarily)
 * - Structures (to group related data together)
 * - Functions (to organize code into reusable blocks)
 * - If-else statements (for decision making)
 * - Loops (for repeating actions)
 * - File handling (to save and load data from files)
 * 
 * HOW TO RUN:
 * 1. Compile: g++ -o hostel_system main.cpp
 * 2. Run: ./hostel_system
 * 
 * ============================================================================
 */

// ============================================================================
// STEP 1: INCLUDE NECESSARY LIBRARIES
// ============================================================================
// Libraries are like toolboxes that give us ready-made functions to use

#include <iostream>   // For input (cin) and output (cout)
#include <fstream>    // For file operations (reading/writing files)
#include <string>     // For using text strings
#include <iomanip>    // For formatting output (making it look nice)
#include <limits>     // For handling input buffer

// This lets us use cout, cin, etc. without writing "std::" every time
using namespace std;

// ============================================================================
// STEP 2: DEFINE THE DATA STRUCTURE
// ============================================================================
// A structure is like a container that holds related information together
// Think of it as a form with multiple fields to fill

struct LeaveRecord {
    string studentName;      // Student's full name
    string rollNumber;       // Unique ID for each student
    string roomNumber;       // Hostel room number
    string dateOfLeave;      // When the student is leaving (DD/MM/YYYY)
    string timeOut;          // Time when student left (HH:MM)
    string expectedReturn;   // When student plans to return
    string purpose;          // Why the student is leaving
    bool hasReturned;        // true = returned, false = still out
};

// ============================================================================
// STEP 3: DEFINE THE FILE NAME FOR STORING DATA
// ============================================================================
// This is where all leave records will be saved
// The file acts like a digital register that keeps data even after program closes

const string DATA_FILE = "leave_records.txt";

// ============================================================================
// STEP 4: FUNCTION DECLARATIONS (PROTOTYPES)
// ============================================================================
// These tell the compiler what functions we'll define later
// Think of these as a table of contents for our program

void displayMenu();              // Shows the main menu options
void addLeaveRequest();          // Adds a new leave record
void viewAllRecords();           // Displays all leave records
void markStudentReturn();        // Updates return status
void searchRecord();             // Searches for a specific record
void displayHeader();            // Shows a nice header
void displayRecordDetails(LeaveRecord record, int recordNumber);  // Shows one record
void clearScreen();              // Clears the console screen
void pauseScreen();              // Waits for user to press Enter

// ============================================================================
// STEP 5: MAIN FUNCTION - WHERE THE PROGRAM STARTS
// ============================================================================

int main() {
    // Variable to store user's menu choice
    int choice;
    
    // Main program loop - keeps running until user chooses to exit
    // This is called a "do-while" loop - it runs at least once
    do {
        // Clear screen and show the menu
        clearScreen();
        displayHeader();
        displayMenu();
        
        // Ask user for their choice
        cout << "\n  Enter your choice (1-5): ";
        cin >> choice;
        
        // Clear the input buffer to prevent issues with getline later
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        // Use if-else to decide what to do based on user's choice
        // This is called "decision making" or "branching"
        
        if (choice == 1) {
            // User wants to add a new leave request
            addLeaveRequest();
        }
        else if (choice == 2) {
            // User wants to view all records
            viewAllRecords();
        }
        else if (choice == 3) {
            // User wants to mark a student as returned
            markStudentReturn();
        }
        else if (choice == 4) {
            // User wants to search for a record
            searchRecord();
        }
        else if (choice == 5) {
            // User wants to exit the program
            clearScreen();
            cout << "\n";
            cout << "  ╔════════════════════════════════════════════════════════════╗\n";
            cout << "  ║                                                            ║\n";
            cout << "  ║     Thank you for using the Hostel Leave Management        ║\n";
            cout << "  ║                      System!                               ║\n";
            cout << "  ║                                                            ║\n";
            cout << "  ║              All records have been saved.                  ║\n";
            cout << "  ║                                                            ║\n";
            cout << "  ╚════════════════════════════════════════════════════════════╝\n";
            cout << "\n";
        }
        else {
            // Invalid choice - show error message
            cout << "\n  [ERROR] Invalid choice! Please enter a number between 1 and 5.\n";
            pauseScreen();
        }
        
    } while (choice != 5);  // Keep looping until user chooses 5 (Exit)
    
    return 0;  // Program ends successfully
}

// ============================================================================
// STEP 6: FUNCTION DEFINITIONS
// ============================================================================

// ----------------------------------------------------------------------------
// Function: displayHeader
// Purpose: Shows a nice welcome header at the top of the screen
// ----------------------------------------------------------------------------
void displayHeader() {
    cout << "\n";
    cout << "  ╔════════════════════════════════════════════════════════════╗\n";
    cout << "  ║                                                            ║\n";
    cout << "  ║        HOSTEL OUTING & LEAVE MANAGEMENT SYSTEM             ║\n";
    cout << "  ║                                                            ║\n";
    cout << "  ║    Digitizing hostel leave management for efficiency       ║\n";
    cout << "  ║                                                            ║\n";
    cout << "  ╚════════════════════════════════════════════════════════════╝\n";
}

// ----------------------------------------------------------------------------
// Function: displayMenu
// Purpose: Shows the main menu with all available options
// ----------------------------------------------------------------------------
void displayMenu() {
    cout << "\n";
    cout << "  ┌────────────────────────────────────────────────────────────┐\n";
    cout << "  │                      MAIN MENU                             │\n";
    cout << "  ├────────────────────────────────────────────────────────────┤\n";
    cout << "  │                                                            │\n";
    cout << "  │    [1] Add New Leave / Outing Request                      │\n";
    cout << "  │                                                            │\n";
    cout << "  │    [2] View All Leave Records                              │\n";
    cout << "  │                                                            │\n";
    cout << "  │    [3] Mark Student Return (Incoming Entry)                │\n";
    cout << "  │                                                            │\n";
    cout << "  │    [4] Search Leave Record                                 │\n";
    cout << "  │                                                            │\n";
    cout << "  │    [5] Exit System                                         │\n";
    cout << "  │                                                            │\n";
    cout << "  └────────────────────────────────────────────────────────────┘\n";
}

// ----------------------------------------------------------------------------
// Function: addLeaveRequest
// Purpose: Collects student information and saves it to file
// This demonstrates: Variables, Input/Output, File Writing
// ----------------------------------------------------------------------------
void addLeaveRequest() {
    clearScreen();
    
    // Create a new LeaveRecord variable to store all the information
    LeaveRecord newRecord;
    
    cout << "\n";
    cout << "  ╔════════════════════════════════════════════════════════════╗\n";
    cout << "  ║              ADD NEW LEAVE / OUTING REQUEST                ║\n";
    cout << "  ╚════════════════════════════════════════════════════════════╝\n";
    cout << "\n";
    cout << "  Please enter the following details:\n";
    cout << "  ───────────────────────────────────────────────────────────\n\n";
    
    // Collect student information using cin and getline
    // getline() is used for strings that might have spaces
    
    cout << "  Student Name      : ";
    getline(cin, newRecord.studentName);
    
    cout << "  Roll Number       : ";
    getline(cin, newRecord.rollNumber);
    
    cout << "  Room Number       : ";
    getline(cin, newRecord.roomNumber);
    
    cout << "  Date of Leave     : ";
    getline(cin, newRecord.dateOfLeave);
    
    cout << "  Time Out          : ";
    getline(cin, newRecord.timeOut);
    
    cout << "  Expected Return   : ";
    getline(cin, newRecord.expectedReturn);
    
    cout << "  Purpose of Leave  : ";
    getline(cin, newRecord.purpose);
    
    // Initially, the student has not returned yet
    newRecord.hasReturned = false;
    
    // ========================================================================
    // FILE HANDLING: Writing data to a file
    // ========================================================================
    // ofstream = Output File Stream (for writing to files)
    // ios::app = Append mode (adds to end of file, doesn't overwrite)
    
    ofstream outFile(DATA_FILE, ios::app);
    
    // Check if file opened successfully
    if (outFile.is_open()) {
        // Write all data to the file, separated by | character
        // This makes it easy to read the data back later
        outFile << newRecord.studentName << "|"
                << newRecord.rollNumber << "|"
                << newRecord.roomNumber << "|"
                << newRecord.dateOfLeave << "|"
                << newRecord.timeOut << "|"
                << newRecord.expectedReturn << "|"
                << newRecord.purpose << "|"
                << "0" << endl;  // 0 = not returned, 1 = returned
        
        // Close the file (important to save changes!)
        outFile.close();
        
        cout << "\n  ───────────────────────────────────────────────────────────\n";
        cout << "  [SUCCESS] Leave request has been recorded successfully!\n";
        cout << "  ───────────────────────────────────────────────────────────\n";
    }
    else {
        // File couldn't be opened - show error
        cout << "\n  [ERROR] Could not save the record. Please try again.\n";
    }
    
    pauseScreen();
}

// ----------------------------------------------------------------------------
// Function: viewAllRecords
// Purpose: Reads all records from file and displays them
// This demonstrates: File Reading, Loops, String parsing
// ----------------------------------------------------------------------------
void viewAllRecords() {
    clearScreen();
    
    cout << "\n";
    cout << "  ╔════════════════════════════════════════════════════════════╗\n";
    cout << "  ║                  ALL LEAVE RECORDS                         ║\n";
    cout << "  ╚════════════════════════════════════════════════════════════╝\n";
    
    // ========================================================================
    // FILE HANDLING: Reading data from a file
    // ========================================================================
    // ifstream = Input File Stream (for reading from files)
    
    ifstream inFile(DATA_FILE);
    
    // Check if file exists and can be opened
    if (!inFile.is_open()) {
        cout << "\n  [INFO] No records found. The record file is empty or doesn't exist.\n";
        cout << "         Add some leave requests first!\n";
        pauseScreen();
        return;
    }
    
    string line;
    int recordCount = 0;
    
    // Read the file line by line using a while loop
    while (getline(inFile, line)) {
        // Skip empty lines
        if (line.empty()) continue;
        
        recordCount++;
        
        // Parse the line to extract individual fields
        // We stored data separated by | character
        LeaveRecord record;
        
        // Find positions of each | separator
        size_t pos = 0;
        string token;
        int fieldIndex = 0;
        string tempLine = line;
        
        // Loop through each field separated by |
        while ((pos = tempLine.find("|")) != string::npos) {
            token = tempLine.substr(0, pos);
            
            // Assign each field to the appropriate variable
            if (fieldIndex == 0) record.studentName = token;
            else if (fieldIndex == 1) record.rollNumber = token;
            else if (fieldIndex == 2) record.roomNumber = token;
            else if (fieldIndex == 3) record.dateOfLeave = token;
            else if (fieldIndex == 4) record.timeOut = token;
            else if (fieldIndex == 5) record.expectedReturn = token;
            else if (fieldIndex == 6) record.purpose = token;
            
            tempLine.erase(0, pos + 1);
            fieldIndex++;
        }
        
        // Last field (return status) doesn't have | after it
        record.hasReturned = (tempLine == "1");
        
        // Display this record
        displayRecordDetails(record, recordCount);
    }
    
    // Close the file
    inFile.close();
    
    if (recordCount == 0) {
        cout << "\n  [INFO] No records found. Add some leave requests first!\n";
    }
    else {
        cout << "\n  ───────────────────────────────────────────────────────────\n";
        cout << "  Total Records: " << recordCount << "\n";
        cout << "  ───────────────────────────────────────────────────────────\n";
    }
    
    pauseScreen();
}

// ----------------------------------------------------------------------------
// Function: displayRecordDetails
// Purpose: Displays a single record in a formatted way
// ----------------------------------------------------------------------------
void displayRecordDetails(LeaveRecord record, int recordNumber) {
    cout << "\n  ┌────────────────────────────────────────────────────────────┐\n";
    cout << "  │  RECORD #" << recordNumber << setw(50) << " │\n";
    cout << "  ├────────────────────────────────────────────────────────────┤\n";
    cout << "  │  Student Name    : " << left << setw(38) << record.studentName << " │\n";
    cout << "  │  Roll Number     : " << left << setw(38) << record.rollNumber << " │\n";
    cout << "  │  Room Number     : " << left << setw(38) << record.roomNumber << " │\n";
    cout << "  │  Date of Leave   : " << left << setw(38) << record.dateOfLeave << " │\n";
    cout << "  │  Time Out        : " << left << setw(38) << record.timeOut << " │\n";
    cout << "  │  Expected Return : " << left << setw(38) << record.expectedReturn << " │\n";
    cout << "  │  Purpose         : " << left << setw(38) << record.purpose << " │\n";
    cout << "  │  Status          : " << left << setw(38);
    
    if (record.hasReturned) {
        cout << "RETURNED (In Hostel)";
    } else {
        cout << "NOT RETURNED (Outside)";
    }
    cout << " │\n";
    cout << "  └────────────────────────────────────────────────────────────┘\n";
}

// ----------------------------------------------------------------------------
// Function: markStudentReturn
// Purpose: Updates a student's return status in the file
// This demonstrates: File Reading + Writing, Search, Update operations
// ----------------------------------------------------------------------------
void markStudentReturn() {
    clearScreen();
    
    cout << "\n";
    cout << "  ╔════════════════════════════════════════════════════════════╗\n";
    cout << "  ║              MARK STUDENT RETURN                           ║\n";
    cout << "  ╚════════════════════════════════════════════════════════════╝\n";
    cout << "\n";
    
    string searchRoll;
    cout << "  Enter Roll Number of returning student: ";
    getline(cin, searchRoll);
    
    // Read all records from file
    ifstream inFile(DATA_FILE);
    
    if (!inFile.is_open()) {
        cout << "\n  [ERROR] No records file found!\n";
        pauseScreen();
        return;
    }
    
    // We'll store all records in a temporary file, updating the one we find
    ofstream tempFile("temp_records.txt");
    
    string line;
    bool found = false;
    
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        
        // Check if this line contains the roll number we're looking for
        size_t rollPos = line.find("|");
        if (rollPos != string::npos) {
            size_t secondPipe = line.find("|", rollPos + 1);
            string recordRoll = line.substr(rollPos + 1, secondPipe - rollPos - 1);
            
            if (recordRoll == searchRoll) {
                // Found the student! Update their status to "returned"
                found = true;
                
                // Replace the last character (0) with (1) to mark as returned
                if (line.back() == '0') {
                    line.back() = '1';
                    cout << "\n  [SUCCESS] Student marked as RETURNED!\n";
                }
                else {
                    cout << "\n  [INFO] This student was already marked as returned.\n";
                }
            }
        }
        
        // Write the line (modified or not) to temp file
        tempFile << line << endl;
    }
    
    inFile.close();
    tempFile.close();
    
    if (!found) {
        cout << "\n  [ERROR] No record found with Roll Number: " << searchRoll << "\n";
        // Delete the temp file since we don't need it
        remove("temp_records.txt");
    }
    else {
        // Replace original file with temp file
        remove(DATA_FILE.c_str());
        rename("temp_records.txt", DATA_FILE.c_str());
    }
    
    pauseScreen();
}

// ----------------------------------------------------------------------------
// Function: searchRecord
// Purpose: Search for a record by name or roll number
// This demonstrates: Searching algorithms, String comparison
// ----------------------------------------------------------------------------
void searchRecord() {
    clearScreen();
    
    cout << "\n";
    cout << "  ╔════════════════════════════════════════════════════════════╗\n";
    cout << "  ║                   SEARCH RECORDS                           ║\n";
    cout << "  ╚════════════════════════════════════════════════════════════╝\n";
    cout << "\n";
    cout << "  Search by:\n";
    cout << "  [1] Student Name\n";
    cout << "  [2] Roll Number\n";
    cout << "\n  Enter choice (1 or 2): ";
    
    int searchChoice;
    cin >> searchChoice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    
    string searchTerm;
    cout << "  Enter search term: ";
    getline(cin, searchTerm);
    
    // Open and read the file
    ifstream inFile(DATA_FILE);
    
    if (!inFile.is_open()) {
        cout << "\n  [ERROR] No records file found!\n";
        pauseScreen();
        return;
    }
    
    string line;
    int recordCount = 0;
    int foundCount = 0;
    
    cout << "\n  ───────────────────────────────────────────────────────────\n";
    cout << "  SEARCH RESULTS:\n";
    cout << "  ───────────────────────────────────────────────────────────\n";
    
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        
        recordCount++;
        
        // Parse the line
        LeaveRecord record;
        size_t pos = 0;
        string token;
        int fieldIndex = 0;
        string tempLine = line;
        
        while ((pos = tempLine.find("|")) != string::npos) {
            token = tempLine.substr(0, pos);
            
            if (fieldIndex == 0) record.studentName = token;
            else if (fieldIndex == 1) record.rollNumber = token;
            else if (fieldIndex == 2) record.roomNumber = token;
            else if (fieldIndex == 3) record.dateOfLeave = token;
            else if (fieldIndex == 4) record.timeOut = token;
            else if (fieldIndex == 5) record.expectedReturn = token;
            else if (fieldIndex == 6) record.purpose = token;
            
            tempLine.erase(0, pos + 1);
            fieldIndex++;
        }
        record.hasReturned = (tempLine == "1");
        
        // Check if this record matches the search
        bool matches = false;
        
        if (searchChoice == 1) {
            // Search by name (case-sensitive partial match)
            if (record.studentName.find(searchTerm) != string::npos) {
                matches = true;
            }
        }
        else if (searchChoice == 2) {
            // Search by roll number (exact match)
            if (record.rollNumber == searchTerm) {
                matches = true;
            }
        }
        
        if (matches) {
            foundCount++;
            displayRecordDetails(record, recordCount);
        }
    }
    
    inFile.close();
    
    if (foundCount == 0) {
        cout << "\n  [INFO] No records found matching your search.\n";
    }
    else {
        cout << "\n  ───────────────────────────────────────────────────────────\n";
        cout << "  Found " << foundCount << " matching record(s).\n";
        cout << "  ───────────────────────────────────────────────────────────\n";
    }
    
    pauseScreen();
}

// ----------------------------------------------------------------------------
// Function: clearScreen
// Purpose: Clears the console screen for a cleaner display
// ----------------------------------------------------------------------------
void clearScreen() {
    // Print many newlines to "clear" the screen
    // This works on all systems without system-specific commands
    cout << "\033[2J\033[1;1H";
}

// ----------------------------------------------------------------------------
// Function: pauseScreen
// Purpose: Waits for the user to press Enter before continuing
// ----------------------------------------------------------------------------
void pauseScreen() {
    cout << "\n  Press Enter to continue...";
    cin.get();
}
