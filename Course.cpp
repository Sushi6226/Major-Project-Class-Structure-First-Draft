#include "Course.h"
#include <iostream>
#include <sstream>

Course::Course(const std::string& name, const std::string& instructor)
{
    this->name = name;
    this->instructor = instructor;
}

void Course::addAssignment(const Assignment& task)
{
    assignments.push_back(task);
}

const std::vector<Assignment>& Course::getAssignments() const
{
    return assignments;
}

void Course::showAssignments() const 
{
    std::cout << "\nAssignments for " << name << " (Instructor: " << instructor << "):" << std::endl;
    
    for (const auto& assignment : assignments)
        {
            assignment.displayDetails();
        }
}

void Course::markAssignmentComplete(const std::string& title)
{
    for (auto& assignment : assignments)
    {
        if (assignment.getTitle() == title)
        {
            assignment.markComplete();
        }
    }
}


void Course::setCourseDetails(int id, int credits)
{
    courseId = id;
    this->credits = credits;
}

int Course::getCredits() const
{
    return credits;
}

void Course::showCourseInfo() const
{
    std::cout << "\nCourse: " << name << "\nInstructor: " << instructor
              << "\nCredits: " << credits << '\n';
}

void Course::recordAssignmentGrade()
{
    if (assignments.empty())
    {
        std::cout << "\nAdd an assignment first.\n";
        return;
    }

    for (std::size_t i = 0; i < assignments.size(); i++)
        {
            double grade = assignments[i].getGrade();
            std::cout << i + 1 << ". " << assignments[i].getTitle() << " - ";

            if (grade < 0)
                std::cout << "Ungraded\n";
            else
                std::cout << grade << "%\n";
        }

    std::size_t number;
    std::cout << "\nAssignment number: ";
    if (!(std::cin >> number) || number < 1 || number > assignments.size())
    {
        std::cout << "\nInvalid assignment number.\n";
        return;
    }

    double grade;
    std::cout << "Grade (0-100): ";
    if (std::cin >> grade && grade >= 0 && grade <= 100)
    {
        assignments[number - 1].recordGrade(grade);
        std::cout << "Grade recorded.\n";
    }
    else
        std::cout << "Enter a grade from 0 to 100.\n";
}

double Course::calculateGrade() const
{
    double total = 0;
    int count = 0;

    for (const Assignment& task : assignments)
    {
        if (task.getGrade() >= 0)
        {
            total += task.getGrade();
            count++;
        }
    }

    if (count == 0)
        return -1;
    return total / count;
}

std::string Course::getSaveData() const
{
    std::ostringstream data;

    data << name << '\n'
         << instructor << '\n'
         << credits << ' ' << assignments.size() << '\n';

    for (const Assignment& task : assignments)
        data << task.getSaveData();

    return data.str();
}