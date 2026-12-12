#include "Course.h"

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
    
}
