# Student Management App

A command-line based Student Management Application built entirely in C++. This application uses Object-Oriented Programming (OOP) principles and implements file-based data persistence.

## Architecture

The project consists of three main parts:
- **`Student` Class (`include/Student.h`, `src/Student.cpp`)**: Represents the data model of a student, encapsulating attributes like ID, Name, Age, Department, and GPA. It provides helper methods to serialize/deserialize student records to/from string format.
- **`StudentManager` Class (`include/StudentManager.h`, `src/StudentManager.cpp`)**: Handles the core business logic, maintaining a collection of `Student` objects. It is responsible for all CRUD (Create, Read, Update, Delete) operations and file I/O for data persistence.
- **CLI / Entry Point (`src/main.cpp`)**: The main interface for the user, providing a menu loop that interprets user inputs and triggers corresponding operations via `StudentManager`.

The app writes its state to a plain text file (`data/students.txt`), loading it on startup and updating it immediately upon any data changes.

## Usage Guide

The application provides a menu with the following operations:
1. **Add Student**: Prompts for details to create a new student record. Ensures ID uniqueness.
2. **View All Students**: Displays a formatted list of all registered students.
3. **Search Student**: Allows you to find and view a specific student by their unique ID.
4. **Update Student**: Prompts for a student ID and allows modifying their details.
5. **Delete Student**: Removes a student record based on their ID.
6. **Exit**: Exits the application securely.

## How to Build and Run

### Prerequisites
- A modern C++ compiler (`g++` recommended).
- `make` utility.

### Build Instructions
Open a terminal in the project root directory (`studentmanager-cpp`) and run:
```bash
make
```
This will compile the source files inside the `src/` directory and place object files in the `build/` directory. An executable named `student_manager` will be generated in the root directory.

### Run Instructions
To start the application, simply execute the generated binary:
```bash
./student_manager
```

### Clean
To clean up the build files (object files and executable), run:
```bash
make clean
```
