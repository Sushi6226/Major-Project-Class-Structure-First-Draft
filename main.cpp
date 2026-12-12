#include <iostream>
#include "Assignment.h"
#include "Course.h"

int main()
{
    Course programming("C++ Programming", "Dr. Smith");
    Assignment quiz("Quiz Review", "2026-12-15");
    Assignment lab("Lab 1", "2026-12-17");

    programming.addAssignment(quiz);
    programming.addAssignment(lab);

    std::cout << "Before completion\n";
    programming.showAssignments();

    programming.markAssignmentComplete("Lab 1");

    std::cout << "\nAfter completion\n";
    programming.showAssignments();
    return 0;
    

}
