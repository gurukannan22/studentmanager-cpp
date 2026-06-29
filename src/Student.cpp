#include "../include/Student.h"
#include "../include/Colors.h"
#include <sstream>
#include <iomanip>

// Default constructor
Student::Student() : id(0), name(""), age(0), department(""), gpa(0.0) {}

// Parameterized constructor
Student::Student(int id, const std::string& name, int age, const std::string& department, double gpa)
    : id(id), name(name), age(age), department(department), gpa(gpa) {}

// Getters
int Student::getId() const { return id; }
std::string Student::getName() const { return name; }
int Student::getAge() const { return age; }
std::string Student::getDepartment() const { return department; }
double Student::getGpa() const { return gpa; }

// Setters
void Student::setName(const std::string& name) { this->name = name; }
void Student::setAge(int age) { this->age = age; }
void Student::setDepartment(const std::string& department) { this->department = department; }
void Student::setGpa(double gpa) { this->gpa = gpa; }

// Utility methods
void Student::display() const {
    std::cout << Color::BOLD << Color::YELLOW << "ID: " << Color::RESET << id << " | "
              << Color::BOLD << Color::YELLOW << "Name: " << Color::RESET << name << " | "
              << Color::BOLD << Color::YELLOW << "Age: " << Color::RESET << age << " | "
              << Color::BOLD << Color::YELLOW << "Dept: " << Color::RESET << department << " | "
              << Color::BOLD << Color::YELLOW << "GPA: " << Color::RESET << std::fixed << std::setprecision(2) << gpa << std::endl;
}

std::string Student::toFileString() const {
    std::stringstream ss;
    ss << id << "," << name << "," << age << "," << department << "," << gpa;
    return ss.str();
}

Student Student::fromFileString(const std::string& line) {
    std::stringstream ss(line);
    std::string token;
    
    int id;
    std::string name;
    int age;
    std::string department;
    double gpa;
    
    // Parse ID
    std::getline(ss, token, ',');
    id = std::stoi(token);
    
    // Parse Name
    std::getline(ss, name, ',');
    
    // Parse Age
    std::getline(ss, token, ',');
    age = std::stoi(token);
    
    // Parse Department
    std::getline(ss, department, ',');
    
    // Parse GPA
    std::getline(ss, token, ',');
    gpa = std::stod(token);
    
    return Student(id, name, age, department, gpa);
}
