#ifndef STUDENTMANAGER_H
#define STUDENTMANAGER_H

#include "Student.h"
#include <vector>
#include <string>

class StudentManager {
private:
    std::vector<Student> students;
    std::string dataFile;

    // Helper to find a student index by ID
    int findStudentIndex(int id) const;

public:
    StudentManager(const std::string& filename);
    ~StudentManager();

    // CRUD operations
    void addStudent();
    void viewAllStudents() const;
    void searchStudent() const;
    void updateStudent();
    void deleteStudent();

    // File operations
    void loadFromFile();
    void saveToFile() const;
};

#endif // STUDENTMANAGER_H
