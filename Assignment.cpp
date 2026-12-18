#include "Assignment.h"
#include <iostream>
#include <limits>
#include <sstream>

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

    std::cout << title << " | Due: " << dueDate << " | Status: " << (completed ? "Completed" : "incomplete") << std::endl;
}

void Assignment::recordGrade(double percent)
{
    grade = percent;
}

double Assignment::getGrade() const
{
    return grade;
}
std::string Assignment::getSaveData() const
{
    std::ostringstream data;
    data.precision(std::numeric_limits<double>::max_digits10);

    data << title << '\n'
         << dueDate << '\n'
         << completed << ' ' << grade << '\n';

    return data.str();
}
