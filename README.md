# 🚆 Train Seat Reservation System

<p align="center">
  <b>A File-Based Railway Reservation Application Developed in C++</b>
  <br>
  <i>Programming Fundamentals | 1st Semester Project</i>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Language-C++-blue?style=for-the-badge&logo=cplusplus">
  <img src="https://img.shields.io/badge/Platform-Windows-0078D6?style=for-the-badge&logo=windows">
  <img src="https://img.shields.io/badge/Storage-File%20Handling-green?style=for-the-badge">
  <img src="https://img.shields.io/badge/Project-Console%20Based-orange?style=for-the-badge">
</p>

---

## 📌 Introduction

The **Train Seat Reservation System** is a menu-driven, console-based application developed using C++.

The system is designed to manage basic railway reservation operations by providing separate interfaces for administrators and passengers.

Instead of handling every operation manually, the application allows passengers to create accounts, explore available trains, reserve seats, cancel bookings, and communicate with the administration.

Administrators can manage train information, monitor passenger activity, and view messages submitted by passengers.

One of the main objectives of this project is to demonstrate how fundamental programming concepts and file handling can be combined to develop a practical management system.

The application uses text files to store information permanently, allowing important records to remain available even after the program is closed.

## 🎯 Project Objectives

- Develop a practical application using C++ Programming Fundamentals.
- Implement separate Admin and Passenger interfaces.
- Understand how file handling works in real applications.
- Store and retrieve records using external text files.
- Manage train information and passenger reservations.
- Apply validation to prevent invalid operations.
- Understand how multiple functions work together in a complete system.
- Maintain records of important system activities.

---

# ✨ System Features

## 1. 👨‍💼 Administrator Panel

The Administrator Panel provides administrative access to the railway reservation system.

### Admin Login
- Provides a separate login interface for the administrator.
- Allows access to administrative operations.

### Train Management
- Add new trains to the system.
- Enter train information such as train number, name, source, destination, available seats, and fare.
- View existing train records.
- Store train information permanently using file handling.

### Passenger Communication
- View messages submitted by passengers.
- Access passenger feedback and communication records.

### System Monitoring
- Maintain processing logs of system activities.
- Keep track of important operations performed within the application.

## 2. 👤 Passenger Panel

Passengers can access the reservation system through their own accounts.

### Passenger Registration
- Create a new passenger account.
- Enter the required account information.
- Save registration details in a text file.
- Prevent duplicate usernames.

### Passenger Login
- Access the system using registered credentials.
- Verify account information before providing access to passenger features.

### View Available Trains
- Display available train information.
- Explore train details before making a reservation.
- Check seat availability and ticket fares.

### Search Trains
- Search for trains using the available train information.
- Find relevant train records before booking.

### Book Train Seats
- Select a train for reservation.
- Enter the required number of seats.
- Check whether the requested seats are available.
- Calculate the total ticket fare.
- Save booking information permanently.
- Automatically decrease available seats after a successful booking.

### View Bookings
- Access passenger booking records.
- Check reservation information and booking status.

### Cancel Booking
- Cancel an existing active reservation.
- Update the booking status to Cancelled.
- Restore the cancelled seats to the train's available seat count.
- Update the related records through file handling.

### Send Messages
- Allow passengers to send messages or feedback to the administration.
- Store messages for administrative review.

---

# 🔄 How the Reservation System Works

The application follows a simple reservation workflow.

### Step 1: Account Access
The user opens the application and selects the appropriate interface.

- Administrator selects Admin Login.
- New passengers can register.
- Existing passengers can log in.

### Step 2: Train Selection
Passengers can view available trains and explore their information.

Train records include details such as:

- Train Number
- Train Name
- Source
- Destination
- Available Seats
- Ticket Fare

### Step 3: Seat Reservation

When a passenger requests a reservation, the system:

1. Checks whether the selected train exists.
2. Checks whether the requested seat quantity is valid.
3. Verifies available seat capacity.
4. Calculates the total fare.
5. Saves the booking record.
6. Updates the available seat count.

**Fare Calculation:**

Total Fare = Number of Seats × Price Per Seat

### Step 4: Booking Cancellation

When a passenger cancels an active booking:

1. The system identifies the relevant booking.
2. Checks its booking status.
3. Updates its status to Cancelled.
4. Restores the previously reserved seats.

cat > README.md <<'EOF'
# 🚆 Train Seat Reservation System

<p align="center">
  <b>A File-Based Railway Reservation Application Developed in C++</b>
  <br>
  <i>Programming Fundamentals | 1st Semester Project</i>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Language-C++-blue?style=for-the-badge&logo=cplusplus">
  <img src="https://img.shields.io/badge/Platform-Windows-0078D6?style=for-the-badge&logo=windows">
  <img src="https://img.shields.io/badge/Storage-File%20Handling-green?style=for-the-badge">
  <img src="https://img.shields.io/badge/Project-Console%20Based-orange?style=for-the-badge">
</p>

---

## 📌 Introduction

The **Train Seat Reservation System** is a menu-driven, console-based application developed using C++.

The system is designed to manage basic railway reservation operations by providing separate interfaces for administrators and passengers.

Instead of handling every operation manually, the application allows passengers to create accounts, explore available trains, reserve seats, cancel bookings, and communicate with the administration.

Administrators can manage train information, monitor passenger activity, and view messages submitted by passengers.

One of the main objectives of this project is to demonstrate how fundamental programming concepts and file handling can be combined to develop a practical management system.

The application uses text files to store information permanently, allowing important records to remain available even after the program is closed.

## 🎯 Project Objectives

- Develop a practical application using C++ Programming Fundamentals.
- Implement separate Admin and Passenger interfaces.
- Understand how file handling works in real applications.
- Store and retrieve records using external text files.
- Manage train information and passenger reservations.
- Apply validation to prevent invalid operations.
- Understand how multiple functions work together in a complete system.
- Maintain records of important system activities.

---

# ✨ System Features

## 1. 👨‍💼 Administrator Panel

The Administrator Panel provides administrative access to the railway reservation system.

### Admin Login
- Provides a separate login interface for the administrator.
- Allows access to administrative operations.

### Train Management
- Add new trains to the system.
- Enter train information such as train number, name, source, destination, available seats, and fare.
- View existing train records.
- Store train information permanently using file handling.

### Passenger Communication
- View messages submitted by passengers.
- Access passenger feedback and communication records.

### System Monitoring
- Maintain processing logs of system activities.
- Keep track of important operations performed within the application.

## 2. 👤 Passenger Panel

Passengers can access the reservation system through their own accounts.

### Passenger Registration
- Create a new passenger account.
- Enter the required account information.
- Save registration details in a text file.
- Prevent duplicate usernames.

### Passenger Login
- Access the system using registered credentials.
- Verify account information before providing access to passenger features.

### View Available Trains
- Display available train information.
- Explore train details before making a reservation.
- Check seat availability and ticket fares.

### Search Trains
- Search for trains using the available train information.
- Find relevant train records before booking.

### Book Train Seats
- Select a train for reservation.
- Enter the required number of seats.
- Check whether the requested seats are available.
- Calculate the total ticket fare.
- Save booking information permanently.
- Automatically decrease available seats after a successful booking.

### View Bookings
- Access passenger booking records.
- Check reservation information and booking status.

### Cancel Booking
- Cancel an existing active reservation.
- Update the booking status to Cancelled.
- Restore the cancelled seats to the train's available seat count.
- Update the related records through file handling.

### Send Messages
- Allow passengers to send messages or feedback to the administration.
- Store messages for administrative review.

---

# 🔄 How the Reservation System Works

The application follows a simple reservation workflow.

### Step 1: Account Access
The user opens the application and selects the appropriate interface.

- Administrator selects Admin Login.
- New passengers can register.
- Existing passengers can log in.

### Step 2: Train Selection
Passengers can view available trains and explore their information.

Train records include details such as:

- Train Number
- Train Name
- Source
- Destination
- Available Seats
- Ticket Fare

### Step 3: Seat Reservation

When a passenger requests a reservation, the system:

1. Checks whether the selected train exists.
2. Checks whether the requested seat quantity is valid.
3. Verifies available seat capacity.
4. Calculates the total fare.
5. Saves the booking record.
6. Updates the available seat count.

**Fare Calculation:**

Total Fare = Number of Seats × Price Per Seat

### Step 4: Booking Cancellation

When a passenger cancels an active booking:

1. The system identifies the relevant booking.
2. Checks its booking status.
3. Updates its status to Cancelled.
4. Restores the previously reserved seats.
5. Updates the train information.

This helps maintain accurate seat availability.

### Step 5: Data Storage

All important operations are managed through file handling.

The application saves records in external text files so that information can be retrieved during future program executions.

---

# 🗂️ Project Structure

The project uses separate files to organize source code and application data.

| File | Description |
|---|---|
| `UnderStand.cpp` | Main C++ source code containing the application logic and functions. |
| `users.txt` | Stores passenger account information. |
| `admin.txt` | Stores administrator-related data, where used by the application. |
| `trains.txt` | Stores train information, fares, and seat availability. |
| `bookings.txt` | Stores passenger reservation records and booking statuses. |
| `messages.txt` | Stores messages and feedback submitted by passengers. |
| `processing_log.txt` | Maintains records of important processing activities. |
| `UnderStand.exe` | Compiled executable application. |

**Important:** The data files and compiled executable are excluded from the GitHub repository through `.gitignore`. They are used locally by the application.

---

# 💾 File Handling System

File handling is one of the most important parts of this project.

The application uses C++ file handling to store, retrieve, update, and maintain records.

### Libraries Used

| Library | Purpose |
|---|---|
| `<iostream>` | Input and output operations using cin and cout. |
| `<fstream>` | Reading from and writing to files. |
| `<string>` | Working with text and string operations. |
| `<cstdio>` | File operations such as remove and rename. |
| `<conio.h>` | Console character input handling. |
| `<windows.h>` | Windows console operations and cursor control. |

### File Opening Modes

The application uses different file modes according to the operation.

| Mode | Purpose |
|---|---|
| `ios::in` | Read existing data from a file. |
| `ios::out` | Write data to a file. |
| `ios::app` | Add new data without removing existing records. |

These operations help maintain passenger accounts, train records, reservations, messages, and processing logs.

---

# 🧠 Programming Concepts Implemented

This project demonstrates the practical use of the following C++ concepts:

### 1. Variables and Data Types
Used to store passenger details, train information, fares, seat quantities, and other values.

### 2. Conditional Statements
Used to make decisions based on login credentials, menu choices, available seats, and booking conditions.

### 3. Loops
Used to repeat menus, process records, and allow users to perform multiple operations.

### 4. Functions
The application is divided into separate functions to organize different operations and make the code easier to understand and maintain.

### 5. Arrays
Arrays are used to temporarily store and process multiple records.

### 6. Parallel Arrays
Related information is maintained in separate arrays using corresponding indexes.

### 7. String Handling
Used to process names, usernames, passwords, train information, and messages.

### 8. File Handling
Used to save and retrieve information from external text files.

### 9. Input Validation
Used to check user input and prevent invalid operations.

### 10. Pass by Reference
Used where functions need to modify values passed from another function.

---

# 🛡️ Validation and Data Management

The system includes checks to improve the reliability of its operations.

Some important validation scenarios include:

- Checking login credentials.
- Preventing duplicate usernames.
- Checking whether a train number exists.
- Preventing invalid seat quantities.
- Checking available seat capacity before booking.
- Preventing cancellation of an already cancelled booking.
- Checking whether a passenger has a valid booking.
- Handling invalid menu selections and input.

These checks help prevent incorrect records and unnecessary processing.

---

# 🖥️ Technologies and Tools

| Technology | Usage |
|---|---|
| C++ | Application development |
| Visual Studio Code | Code editing |
| MinGW / GCC | C++ compilation |
| Git | Version control |
| GitHub | Source code hosting |
| Git Bash | Git commands and repository management |
| Windows Console | Application interface |

---

# ⚙️ Installation and Execution

Follow these instructions to run the project on your computer.

### Requirements

- Windows operating system.
- C++ compiler (MinGW/GCC).
- Git installed on your computer.

### 1. Clone the Repository

```bash
git clone https://github.com/YOUR_USERNAME/Business-File-Project.git
```

### 2. Open the Project Folder

```bash
cd Business-File-Project
```

### 3. Compile the Source Code

```bash
g++ UnderStand.cpp -o UnderStand.exe
```

### 4. Run the Application

```bash
./UnderStand.exe
```

**Note:** This project uses Windows-specific console libraries such as `windows.h` and `conio.h`. Therefore, it is designed for a Windows environment with a compatible compiler.

The application creates or uses its required data files during execution. The repository does not include private or local application data files.

---

# 📈 Future Improvements

The project provides a foundation that can be extended with additional functionality.

Possible future improvements include:

- More advanced train searching and filtering.
- Improved graphical user interface.
- Automatic booking ID generation.
- More detailed passenger booking history.
- Additional administrative controls.
- Improved security and password protection.
- Better reporting and reservation summaries.
- Database integration for larger-scale data management.

---

# 🎓 Project Learning Outcomes

Developing this application provided practical experience in turning programming concepts into a working application.

Through this project, I explored:

- How to divide a large problem into smaller functions.
- How to manage multiple types of records using arrays.
- How to store data permanently using file handling.
- How to connect different operations within one application.
- How to validate input and handle different situations.
- How to use Git and GitHub to manage and publish source code.

The project represents the practical application of Programming Fundamentals in a real-world-inspired scenario.

---

# 📌 Project Information

| Detail | Information |
|---|---|
| Project Name | Train Seat Reservation System |
| Language | C++ |
| Project Type | Console-Based Application |
| Academic Level | 1st Semester |
| Subject | Programming Fundamentals |
| Data Storage | Text File Handling |
| Platform | Windows |

---

<p align="center">
  <b>🚆 TRAIN SEAT RESERVATION SYSTEM</b>
  <br><br>
  <i>From Programming Fundamentals to Practical Application.</i>
  <br>
  <b>Built with C++ ❤️</b>
</p>

