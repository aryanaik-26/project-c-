# Hostel Outing & Leave Management System

## Overview
A complete web-based Hostel Leave Management System with a Python Flask backend and interactive HTML/CSS/JavaScript frontend. This system allows hostel wardens to digitally manage student outing and leave requests.

## Project Structure
- `app.py` - Python Flask backend with REST API endpoints
- `index.html` - Interactive frontend with JavaScript
- `style.css` - Modern dark-theme styling
- `leave_records.json` - Data storage (auto-created on first use)
- `main.cpp` - C++ console version (for reference)

## Features
1. **Add Leave Request** - Record student outing details with all required fields
2. **View All Records** - Display all leave records with statistics
3. **Search Records** - Find records by roll number
4. **Mark Student Return** - Update return status when students come back
5. **Delete Records** - Remove outdated records
6. **Data Persistence** - All records saved to JSON file

## Technology Stack
- **Backend:** Python Flask
- **Frontend:** HTML5, CSS3, JavaScript (Vanilla)
- **Data Storage:** JSON file
- **No external dependencies** beyond Flask

## API Endpoints
- `GET /` - Serve the main HTML page
- `GET /api/records` - Get all leave records
- `POST /api/records` - Add a new leave record
- `GET /api/records/search?q=&type=roll` - Search records
- `PUT /api/records/<roll>/return` - Mark student as returned
- `DELETE /api/records/<roll>` - Delete a record

## How to Run
The application runs automatically when you click Run. The Flask server serves the website on port 5000.

## Data Format
Records are stored in `leave_records.json` with this structure:
```json
{
  "id": 1,
  "studentName": "Rahul Sharma",
  "rollNumber": "CS2024001",
  "roomNumber": "A-204",
  "dateOfLeave": "2024-12-15",
  "timeOut": "09:30",
  "expectedReturn": "2024-12-17T18:00",
  "purpose": "Family function",
  "hasReturned": false,
  "createdAt": "2024-12-14T10:30:00"
}
```

## Recent Changes
- Converted from console C++ to web-based Flask application (December 2024)
- Added interactive frontend with JavaScript API calls
- Implemented full CRUD operations via REST API
- Added statistics dashboard and search functionality
