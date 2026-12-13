#include <iostream>
#include <limits>
#include "GradeBook.h"

using namespace std;

int main()
{
    vector<Course> courses;
    GradeBook gradeBook;
    string menu = "main";
    string choice;

    while (true)
    {
        if (menu == "main")
            cout << "\n========== MAIN MENU ==========\n"
                 << "1. Manage Courses\n2. Manage Assignments\n"
                 << "3. View Upcoming Deadlines\n4. Generate Smart Study Schedule\n"
                 << "5. Start Study Session\n6. View Grades and GPA\n"
                 << "7. View Performance Report\n9. Save Data\n0. Save and Exit\n";
        else if (menu == "1")
            cout << "\nManage Courses\n1. Add course\n2. View course information\n";
               
        else if (menu == "2")
            cout << "\nManage Assignments\n1. Add assignment\n2. View assignments\n";
        else
            cout << "\nGrades and GPA\n1. View average, letter grade and GPA\n"
                 << "2. Record or update an assignment grade\n";

        if (menu != "main") cout << "9. Back\n0. Quit\n"; // number 9 for back so if i add more features i can just and another option 
        cout << "Choice: ";
        if (!(cin >> choice)) break;

        if (menu == "main")
        {
            if (choice == "1" || choice == "2" || choice == "6")
                menu = choice;
            else if (choice == "3" || choice == "4" || choice == "5" ||
                     choice == "7" || choice == "9" || choice == "0") // will be changed depending on the fetures added 
                cout << "This feature is not ready yet.\n";
            else
                cout << "Invalid choice.\n";
        }
        else if (choice == "9")
            menu = "main";
        else if (choice == "0")
            break;
        else if (menu == "1" && choice == "1")
        {
            if (!courses.empty())
            {
                cout << "You already added a course.\n";
                continue;
            }

            string name, instructor;
            int credits;
            cout << "Course name: ";
            getline(cin >> ws, name);
            cout << "Instructor: ";
            getline(cin >> ws, instructor);
            cout << "Credits: ";
            if (cin >> credits && credits > 0)
            {
                courses.push_back(Course(name, instructor));
                courses[0].setCourseDetails(1, credits);
                cout << "Course added.\n";
            }
            else
                cout << "Enter a positive number of credits.\n";
        }
        else if (courses.empty())
            cout << "Add a course first.\n";
        else if (menu == "1" && choice == "2")
            courses[0].showCourseInfo();
        else if (menu == "2" && choice == "1")
        {
            string title, dueDate;
            cout << "Assignment title: ";
            getline(cin >> ws, title);
            cout << "Due date: ";
            if (!getline(cin >> ws, dueDate)) break;
            courses[0].addAssignment(Assignment(title, dueDate));
            cout << "Assignment added.\n";
        }
        else if (menu == "2" && choice == "2")
            courses[0].showAssignments();
        else if (menu == "6" && choice == "2")
            courses[0].recordAssignmentGrade();
        else if (menu == "6" && choice == "1")
        {
            double average = courses[0].calculateGrade();
            if (average < 0)
                cout << "No grades recorded yet.\n";
            else
                cout << "\n\nAverage: " << average << "%\n"
                     << "Letter grade: " << gradeBook.calculateLetterGrade(average)
                     << "\nGPA: " << gradeBook.calculateGPA(courses) << '\n';
        }
        else
            cout << "Invalid choice.\n";

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
    return 0;
}