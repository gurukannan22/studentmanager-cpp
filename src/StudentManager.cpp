#include "../include/StudentManager.h"
#include <iostream>
#include <fstream>
#include <limits>
#include <algorithm>

StudentManager::StudentManager(const std::string& filename) : dataFile(filename) {
    loadFromFile();
}

StudentManager::~StudentManager() {
    saveToFile();
}

int StudentManager::findStudentIndex(int id) const {
    for (size_t i = 0; i < students.size(); ++i) {
        if (students[i].getId() == id) {
            return i;
        }
    }
    return -1;
}

void StudentManager::addStudent() {
    int id, age;
    std::string name, department;
    double gpa;

    std::cout << "\n--- Add New Student ---\n";
    std::cout << "Enter ID: ";
    std::cin >> id;
    
    if (findStudentIndex(id) != -1) {
        std::cout << "Error: Student with ID " << id << " already exists!\n";
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    std::cout << "Enter Name: ";
    std::getline(std::cin, name);
    
    std::cout << "Enter Age: ";
    std::cin >> age;
    
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    std::cout << "Enter Department: ";
    std::getline(std::cin, department);
    
    std::cout << "Enter GPA: ";
    std::cin >> gpa;

    students.emplace_back(id, name, age, department, gpa);
    std::cout << "Student added successfully!\n";
    saveToFile(); // Save immediately
}

void StudentManager::viewAllStudents() const {
    std::cout << "\n--- All Students ---\n";
    if (students.empty()) {
        std::cout << "No students found.\n";
        return;
    }

    for (const auto& student : students) {
        student.display();
    }
}

void StudentManager::searchStudent() const {
    int id;
    std::cout << "\n--- Search Student ---\n";
    std::cout << "Enter ID to search: ";
    std::cin >> id;

    int index = findStudentIndex(id);
    if (index != -1) {
        std::cout << "Student Found:\n";
        students[index].display();
    } else {
        std::cout << "Student not found!\n";
    }
}

void StudentManager::updateStudent() {
    int id;
    std::cout << "\n--- Update Student ---\n";
    std::cout << "Enter ID of student to update: ";
    std::cin >> id;

    int index = findStudentIndex(id);
    if (index == -1) {
        std::cout << "Student not found!\n";
        return;
    }

    std::cout << "Current Details:\n";
    students[index].display();

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    std::string name, department;
    int age;
    double gpa;

    std::cout << "Enter New Name: ";
    std::getline(std::cin, name);
    
    std::cout << "Enter New Age: ";
    std::cin >> age;
    
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    std::cout << "Enter New Department: ";
    std::getline(std::cin, department);
    
    std::cout << "Enter New GPA: ";
    std::cin >> gpa;

    students[index].setName(name);
    students[index].setAge(age);
    students[index].setDepartment(department);
    students[index].setGpa(gpa);

    std::cout << "Student updated successfully!\n";
    saveToFile();
}

void StudentManager::deleteStudent() {
    int id;
    std::cout << "\n--- Delete Student ---\n";
    std::cout << "Enter ID of student to delete: ";
    std::cin >> id;

    int index = findStudentIndex(id);
    if (index != -1) {
        students.erase(students.begin() + index);
        std::cout << "Student deleted successfully!\n";
        saveToFile();
    } else {
        std::cout << "Student not found!\n";
    }
}

void StudentManager::loadFromFile() {
    std::ifstream file(dataFile);
    if (!file.is_open()) {
        // It's okay if file doesn't exist initially
        return;
    }

    std::string line;
    students.clear();
    while (std::getline(file, line)) {
        if (!line.empty()) {
            try {
                students.push_back(Student::fromFileString(line));
            } catch (...) {
                std::cerr << "Error parsing a line from the data file.\n";
            }
        }
    }
    file.close();
}

void StudentManager::saveToFile() const {
    std::ofstream file(dataFile);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file for writing!\n";
        return;
    }

    for (const auto& student : students) {
        file << student.toFileString() << "\n";
    }
    file.close();
}
