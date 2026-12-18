#include "Planner.h"
#include <filesystem>
#include <fstream>

Planner::Planner(const std::string& studentName)
{
    this->studentName = studentName;
}

std::vector<Course>& Planner::getCourses()
{
    return courses;
}

bool Planner::saveToFile(const std::string& filename) const
{
    // Write to a temporary file first.
    std::string temp = filename + ".tmp";
    std::ofstream file(temp);

    if (!file)
        return false;

    file << courses.size() << '\n';

    for (const Course& course : courses)
    {
        file << course.getSaveData();
    }

    file.close();

    // Replace the previous save after writing successfully.
    std::error_code error;

    if (file)
        std::filesystem::rename(temp, filename, error);

    if (!file || error)
    {
        std::filesystem::remove(temp, error);
        return false;
    }

    return true;
}

bool Planner::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);

    int courseCount;

    if (!(file >> courseCount) || courseCount < 0 || courseCount > 1)
        return false;

    std::vector<Course> loaded;

    if (courseCount == 1)
    {
        std::string name, instructor;
        int credits, assignmentCount;

        std::getline(file >> std::ws, name);
        std::getline(file, instructor);

        if (!(file >> credits >> assignmentCount) ||
            credits <= 0 || assignmentCount < 0)
            return false;

        Course course(name, instructor);
        course.setCourseDetails(1, credits);

        for (int i = 0; i < assignmentCount; i++)
        {
            std::string title, dueDate;
            bool completed;
            double grade;

            std::getline(file >> std::ws, title);
            std::getline(file, dueDate);

            if (!(file >> completed >> grade) ||
                (grade != -1 && (grade < 0 || grade > 100)))
                return false;

            Assignment task(title, dueDate);

            if (completed)
                task.markComplete();
                            
            if (grade >= 0)
                task.recordGrade(grade);

            course.addAssignment(task);
        }

        loaded.push_back(course);
    }

    // Update courses after reading the whole file.
    file >> std::ws;

    if (!file.eof())
        return false;

    courses = loaded;

    return true;
}