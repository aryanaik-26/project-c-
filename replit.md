# Hostel Outing & Leave Management System

## Overview
A beginner-friendly C++ console application designed to digitize the process of managing student outings and leave requests in hostels. This system replaces manual leave letters and registers with a digital solution.

## Project Structure
- `main.cpp` - Core C++ program with all backend logic
- `leave_records.txt` - Data storage file (auto-created on first use)
- `index.html` - Visual documentation and UI mockup
- `style.css` - Styling for documentation page

## How to Run

### Compile and Run the C++ Program
```bash
g++ -o hostel_system main.cpp
./hostel_system
```

### View the Documentation
Open `index.html` in a browser to see:
- UI visualization of how the system would look as a web app
- Detailed explanation of how backend logic works
- Code structure breakdown
- Step-by-step running instructions

## Features
1. **Add Leave Request** - Record student outing details
2. **View All Records** - Display all leave records
3. **Mark Student Return** - Update return status
4. **Search Records** - Find records by name or roll number
5. **Data Persistence** - All records saved to file

## C++ Concepts Used
- Variables and Data Types
- Structures (struct)
- Functions
- If-else statements
- Loops (while, do-while)
- File handling (ifstream, ofstream)
- String manipulation

## Data Format
Records are stored in `leave_records.txt` with this format:
```
Name|RollNumber|RoomNumber|DateOfLeave|TimeOut|ExpectedReturn|Purpose|ReturnStatus
```
Where ReturnStatus: 0 = Not returned, 1 = Returned

## Recent Changes
- Initial project setup (December 2024)
- Created main.cpp with full leave management functionality
- Added HTML/CSS documentation for visual representation
- Configured for Replit environment
