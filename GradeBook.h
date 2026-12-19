#pragma once
#include <string>
#include <vector>
#include "Course.h"

// Responsibility of GradeBook.h:
// Uses the grades in each course to report grades, calculate GPA and try future scores.

class GradeBook
{
    private:
        std::vector<int> letterCutoffs = {90, 80, 70, 60}; // these are minimum percentages for A, B, C and D

    public:
        double calculateGrade(const Course& course) const; // it uses the course's current grade
        std::string calculateLetterGrade(double percent) const;
        double calculateGPA(const std::vector<Course>& courses) const; // weighted by course credits

       double predictGrade(const Course& course, const std::vector<double>& expectedScores) const; // try one more assignment
        double calculateRequiredScore(const Course& course, double targetGrade) const;
        void showGrades(const std::vector<Course> & courses) const;
};
