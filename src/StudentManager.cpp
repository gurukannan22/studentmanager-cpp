#include "../include/StudentManager.h"
#include "../include/Colors.h"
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

    std::cout << "\n" << Color::CYAN << Color::BOLD << "--- Add New Student ---\n" << Color::RESET;
    std::cout << "Enter ID: ";
    std::cin >> id;
    
    if (findStudentIndex(id) != -1) {
        std::cout << Color::RED << "Error: Student with ID " << id << " already exists!\n" << Color::RESET;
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
    std::cout << Color::GREEN << "Student added successfully!\n" << Color::RESET;
    saveToFile(); // Save immediately
}

void StudentManager::viewAllStudents() const {
    std::cout << "\n" << Color::CYAN << Color::BOLD << "--- All Students ---\n" << Color::RESET;
    if (students.empty()) {
        std::cout << Color::YELLOW << "No students found.\n" << Color::RESET;
        return;
    }

    for (const auto& student : students) {
        student.display();
    }
}

void StudentManager::searchStudent() const {
    int id;
    std::cout << "\n" << Color::CYAN << Color::BOLD << "--- Search Student ---\n" << Color::RESET;
    std::cout << "Enter ID to search: ";
    std::cin >> id;

    int index = findStudentIndex(id);
    if (index != -1) {
        std::cout << Color::GREEN << "Student Found:\n" << Color::RESET;
        students[index].display();
    } else {
        std::cout << Color::RED << "Student not found!\n" << Color::RESET;
    }
}

void StudentManager::updateStudent() {
    int id;
    std::cout << "\n" << Color::CYAN << Color::BOLD << "--- Update Student ---\n" << Color::RESET;
    std::cout << "Enter ID of student to update: ";
    std::cin >> id;

    int index = findStudentIndex(id);
    if (index == -1) {
        std::cout << Color::RED << "Student not found!\n" << Color::RESET;
        return;
    }

    std::cout << Color::BLUE << "Current Details:\n" << Color::RESET;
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

    std::cout << Color::GREEN << "Student updated successfully!\n" << Color::RESET;
    saveToFile();
}

void StudentManager::deleteStudent() {
    int id;
    std::cout << "\n" << Color::CYAN << Color::BOLD << "--- Delete Student ---\n" << Color::RESET;
    std::cout << "Enter ID of student to delete: ";
    std::cin >> id;

    int index = findStudentIndex(id);
    if (index != -1) {
        students.erase(students.begin() + index);
        std::cout << Color::GREEN << "Student deleted successfully!\n" << Color::RESET;
        saveToFile();
    } else {
        std::cout << Color::RED << "Student not found!\n" << Color::RESET;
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
                std::cerr << Color::RED << "Error parsing a line from the data file.\n" << Color::RESET;
            }
        }
    }
    file.close();
}

void StudentManager::saveToFile() const {
    std::ofstream file(dataFile);
    if (!file.is_open()) {
        std::cerr << Color::RED << "Error: Could not open file for writing!\n" << Color::RESET;
        return;
    }

    for (const auto& student : students) {
        file << student.toFileString() << "\n";
    }
    file.close();
}
