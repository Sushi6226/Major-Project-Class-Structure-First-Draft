#include "Assignment.h"
#include <iostream>

Assignment::Assignment(const std::string& title, const std::string& dueDate)
{
    this->title = title;
    this->dueDate = dueDate;
    completed = false;
}

std::string Assignment::getTitle() const
{
    return title;
}

std::string Assignment::getDueDate() const
{
    return dueDate;
}

bool Assignment::isCompleted() const
{
    return completed;
}

void Assignment::markComplete()
{

    completed = true;


}

void Assignment::displayDetails() const
{
    // TODO 2: Print the title, due date and a status word on one line.
    std::cout << title << " Due: " << dueDate << " Status: " << (completed ? "Completed" : "incomplete") << std::endl;
}



