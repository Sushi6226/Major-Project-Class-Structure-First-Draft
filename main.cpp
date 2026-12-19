#include <iostream>
#include <fstream>
#include <limits>
#include <sstream>
#include "GradeBook.h"
#include "Planner.h"

using namespace std;

double readScore(const string& prompt)
{
    string line;

    while (true)
    {
        cout << prompt;

        if (!getline(cin >> ws, line))
            return -1;

        istringstream input(line);
        double score;
        char extra;

        // Reject extra text such as "80abc".
        if (input >> score && !(input >> extra) && score >= 0 && score <= 100)
            return score;

        cout << "Enter a number from 0 to 100.\n";
    }
}

int main()
{
    const string filename = "study_data.txt";

    Planner planner("Student");

    if (planner.loadFromFile(filename))
        cout << "Data loaded.\n";
    else if (ifstream(filename))
        cout << "Could not load study_data.txt. Saving will replace it.\n";

    vector<Course>& courses = planner.getCourses();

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
            cout << "\nGrades and GPA\n1. View Average, Letter Grade and GPA\n"
                 << "2. Record or Update Assignment Grade\n"
                 << "3. Predict Future Grade\n"
                 << "4. Calculate Required Score\n";

        if (menu != "main")
            cout << "9. Back\n0. Save\n";

        cout << "Choice: ";

        if (!(cin >> choice))
            break;

        // Save data from the main menu or submenus.
        if (choice == "0" || (menu == "main" && choice == "9"))
        {
            if (!planner.saveToFile(filename))
                cout << "Error saving data. Please try again.\n";
            else
            {
                cout << "Data saved.\n";

                if (menu == "main" && choice == "0")
                    break;
            }

            continue;
        }

        if (menu == "main")
        {
            if (choice == "1" || choice == "2" || choice == "6")
                menu = choice;

            else if (choice == "3" || choice == "4" ||
                     choice == "5" || choice == "7")
                cout << "This feature is not ready yet.\n";

            else
                cout << "Invalid choice.\n";
        }

        else if (choice == "9")
            menu = "main";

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

            if (!getline(cin >> ws, dueDate))
                break;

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
                     << "Letter grade: "
                     << gradeBook.calculateLetterGrade(average)
                     << "\nGPA: "
                     << gradeBook.calculateGPA(courses) << '\n';
        }

                else if (menu == "6" && (choice == "3" || choice == "4"))
        {
            const Course& course = courses[0];
            const vector<Assignment>& tasks = course.getAssignments();

            if (tasks.empty())
            {
                cout << "Add an assignment first.\n";
                continue;
            }

            int remaining = 0;

            for (const Assignment& task : tasks)
            {
                double grade = task.getGrade();

                if (grade == -1)
                    remaining++;

                if (choice == "3")
                {
                    cout << task.getTitle() << " - ";

                    if (grade == -1)
                        cout << "Ungraded\n";
                    else
                        cout << grade << "%\n";
                }
            }

            if (choice == "3")
            {
                vector<double> expectedScores;

                for (const Assignment& task : tasks)
                {
                    if (task.getGrade() == -1)
                    {
                        double score = readScore("Expected score for " + task.getTitle() + " (0-100): ");

                        if (score == -1)
                            return 0;

                        expectedScores.push_back(score);
                    }
                }

                double current = course.calculateGrade();
                double predicted = gradeBook.predictGrade(course, expectedScores);
                string letter = gradeBook.calculateLetterGrade(predicted);

                int gpa = 0;

                if (letter == "A") gpa = 4;
                else if (letter == "B") gpa = 3;
                else if (letter == "C") gpa = 2;
                else if (letter == "D") gpa = 1;

                if (remaining == 0)
                    cout << "All assignments are graded.\n";

                if (current == -1)
                    cout << "Current average: No grades recorded yet.\n";
                else
                    cout << "Current average: " << current << "%\n";

                cout << "Predicted average: " << predicted << "%\n"
                     << "Predicted letter grade: " << letter << '\n'
                     << "Predicted GPA: " << gpa << '\n';

                if (current != -1)
                    cout << "Difference: " << predicted - current << " percentage points\n";
            }

            else if (remaining == 0)
                cout << "All assignments are graded. No scores remain.\n";

            else
            {
                double target = readScore("Target course grade (0-100): ");

                if (target == -1)
                    return 0;

                double needed = gradeBook.calculateRequiredScore(course, target);

                if (needed > 100)
                    cout << "Target is impossible even with 100% on every remaining assignment.\n";
                else
                    cout << "Required average on remaining assignments: " << needed << "%\n";
            }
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