
#pragma once
#include <string>
#include <vector>
#include "Course.h"
#include "StudySession.h"
#include "Scheduler.h"
#include "GradeBook.h"

// Responsibility of Planner.h:
// Manages the student's overall study planner.
// Stores the student name, courses, and study sessions.
// Can display upcoming work and save planner data.

class Planner 
{
    private:
        std::string studentName;
        std::vector<Course> courses; // this makes relationships with course 
        std::vector<StudySession> studySessions; //this makes relationships with studysession
        Scheduler scheduler;
        GradeBook gradeBook;

    public:
        Planner(const std::string& studentName);

        void addCourse(const Course & course);
        void addStudySession(const StudySession& session);

        void showUpcomingWork() const; // shows upcoming tasks
        void saveToFile(const std::string& filename) const; // saves planner data to file so it can remember it even after the program is closed
        int searchCourse(int id) const; // index in courses, or -1 if missing
        bool removeCourse(int id);
        Course& getCourse(int index); // edit the stored course after a successful search

        void showByPriority() const;
        int calculateTotalStudyTime() const; // total minutes from finished sessions
        void showAcademicProgress() const; // course completion, grades and overall GPA
        bool loadFromFile(const std::string& filename); // true if the saved planner was loaded

        // Set weekly to true for seven days or false for one day.
        void showStudySchedule(const std::string& firstDate, int minutesPerDay, bool weekly);
        void showGradePrediction(int courseId, double futureScore) const;
        void showRequiredScore(int courseId, double targetGrade) const;
};
