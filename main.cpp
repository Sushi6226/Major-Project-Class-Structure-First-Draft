#include <iostream>
#include <string>
#include "Assignment.h"
#include "Course.h"

int main()
{
    std::string courseName;
    std::string instructor;
    std::string title;
    std::string dueDate;

    std::cout << "Enter the course name: ";
    std::getline(std::cin, courseName);

    std::cout << "Enter the instructor's name: ";
    std::getline(std::cin, instructor);

    Course course(courseName, instructor);

    while (true)
    {
        std::cout << "Enter an assignment title: (press Enter without typing if completed) ";
        std::getline(std::cin, title);

        if (title.empty() || !std::cin)
        {
            break;
        }

        std::cout << "Enter the due date (YYYY-MM-DD): ";
        if (!std::getline(std::cin, dueDate))
        {
            break;
        }

        Assignment task(title, dueDate);
        course.addAssignment(task);
    }

    std::cout << "\n";
    course.showAssignments();

    return 0;

}
