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

        // Each cutoff increase one grade point max upto 4.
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

double GradeBook::predictGrade(const Course& course, const std::vector<double>& expectedScores) const
{
    const std::vector<Assignment>& tasks = course.getAssignments();
    double total = 0;
    std::size_t remaining = 0;

    for (const Assignment& task : tasks)
    {
        if (task.getGrade() == -1)
            remaining++;
        else
            total += task.getGrade();
    }

    if (tasks.empty() || expectedScores.size() != remaining)
        return -1;

    for (double score : expectedScores)
    {
        if (score < 0 || score > 100)
            return -1;
        total += score;
    }

    return total / tasks.size();
}


double GradeBook::calculateRequiredScore(const Course& course, double targetGrade) const
{
    const std::vector<Assignment>& tasks = course.getAssignments(); 
    double earned = 0;
    int remaining = 0;

    for (const Assignment& task : tasks)
    {
        if (task.getGrade() == -1)
            remaining++;
        else
            earned += task.getGrade();
    }

    if (remaining == 0 || targetGrade < 0 || targetGrade > 100)
        return -1;

    double needed = (targetGrade * tasks.size() - earned) / remaining;

    // Decimal math can put an exact 0 or 100 slightly above its true value.
    const double roundingError = 0.000000001;

    if (needed < roundingError)
        return 0;

    if (needed > 100 && needed < 100 + roundingError)
        return 100;

    return needed;
}
