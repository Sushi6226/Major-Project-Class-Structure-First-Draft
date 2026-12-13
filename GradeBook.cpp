#include "GradeBook.h"

std::string GradeBook::calculateLetterGrade(double percent) const
{
    if (percent >= letterCutoffs[0]) return "A";
    if (percent >= letterCutoffs[1]) return "B";
    if (percent >= letterCutoffs[2]) return "C";
    if (percent >= letterCutoffs[3]) return "D";
    return "F";
}

double GradeBook::calculateGPA(const std::vector<Course>& courses) const
{
    double totalPoints = 0;
    int totalCredits = 0;

    for (const Course& course : courses)
    {
        double grade = course.calculateGrade();
        if (grade < 0) continue;

        // Each cutoff reached earns one grade point, up to four.
        for (int cutoff : letterCutoffs)
        {
            if (grade >= cutoff)
                totalPoints += course.getCredits();
        }
        totalCredits += course.getCredits();
    }

    if (totalCredits == 0) return -1;
    return totalPoints / totalCredits;
}