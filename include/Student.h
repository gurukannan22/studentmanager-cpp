#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <iostream>

class Student {
private:
    int id;
    std::string name;
    int age;
    std::string department;
    double gpa;

public:
    // Constructors
    Student();
    Student(int id, const std::string& name, int age, const std::string& department, double gpa);

    // Getters
    int getId() const;
    std::string getName() const;
    int getAge() const;
    std::string getDepartment() const;
    double getGpa() const;

    // Setters
    void setName(const std::string& name);
    void setAge(int age);
    void setDepartment(const std::string& department);
    void setGpa(double gpa);

    // Utility methods
    void display() const;
    std::string toFileString() const;
    
    // Parse from file string
    static Student fromFileString(const std::string& line);
};

#endif // STUDENT_H
