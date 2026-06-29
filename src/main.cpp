#include "../include/StudentManager.h"
#include "../include/Colors.h"
#include <iostream>
#include <limits>

void displayMenu() {
    std::cout << "\n" << Color::CYAN << Color::BOLD << "=================================\n";
    std::cout << "      Student Management App     \n";
    std::cout << "=================================" << Color::RESET << "\n";
    std::cout << Color::YELLOW << "1. Add Student\n";
    std::cout << "2. View All Students\n";
    std::cout << "3. Search Student\n";
    std::cout << "4. Update Student\n";
    std::cout << "5. Delete Student\n";
    std::cout << "6. Exit\n" << Color::RESET;
    std::cout << Color::CYAN << "=================================\n" << Color::RESET;
    std::cout << Color::BOLD << "Enter your choice: " << Color::RESET;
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
            std::cout << Color::RED << "Invalid input. Please enter a number.\n" << Color::RESET;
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
                std::cout << Color::GREEN << "Exiting application. Goodbye!\n" << Color::RESET;
                break;
            default:
                std::cout << Color::RED << "Invalid choice. Please try again.\n" << Color::RESET;
        }
    }

    return 0;
}
