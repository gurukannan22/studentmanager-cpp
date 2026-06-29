#include "../include/StudentManager.h"
#include <iostream>
#include <limits>

void displayMenu() {
    std::cout << "\n=================================\n";
    std::cout << "      Student Management App     \n";
    std::cout << "=================================\n";
    std::cout << "1. Add Student\n";
    std::cout << "2. View All Students\n";
    std::cout << "3. Search Student\n";
    std::cout << "4. Update Student\n";
    std::cout << "5. Delete Student\n";
    std::cout << "6. Exit\n";
    std::cout << "=================================\n";
    std::cout << "Enter your choice: ";
}

int main() {
    StudentManager manager("data/students.txt");
    int choice = 0;

    while (choice != 6) {
        displayMenu();
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                manager.addStudent();
                break;
            case 2:
                manager.viewAllStudents();
                break;
            case 3:
                manager.searchStudent();
                break;
            case 4:
                manager.updateStudent();
                break;
            case 5:
                manager.deleteStudent();
                break;
            case 6:
                std::cout << "Exiting application. Goodbye!\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    }

    return 0;
}
