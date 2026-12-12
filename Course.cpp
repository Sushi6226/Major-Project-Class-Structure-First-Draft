#include "Course.h"
#include <iostream>

Course::Course(const std::string& name, const std::string& instructor)
{
    this->name = name;
    this->instructor = instructor;
}

void Course::addAssignment(const Assignment& task)
{
    assignments.push_back(task);
}

void Course::showAssignments() const 
{
    std::cout << "Assignments for " << name << " (Instructor: " << instructor << "):" << std::endl;
    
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