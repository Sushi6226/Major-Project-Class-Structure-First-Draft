#pragma once
#include <string>
#include <vector>
#include "Assignment.h"
#include "Course.h"

// Responsibility of Scheduler.h are
// It puts unfinished assignments in priority order and plans study time for them.
// It flags assignments when the available minutes before their deadline run out.

class Scheduler
{
    private:
        int minutesPerDay = 0;
        std::vector<std::string> schedule; // dated lines with task IDs, titles, minutes or deadline warnings

    public:
        void setStudyTime(int minutes); // available minutes per day
        std::vector<Assignment> prioritizeAssignments(const std::vector<Course>& courses) const;
        int calculateRequiredTime( const std::vector<Assignment>& tasks) const; // total unfinished minutes

        void generateDailySchedule(const std::vector<Course>& courses, const std::string& date);
        void generateWeeklySchedule(const std::vector<Course>& courses, const std::string& firstDate);
        void displaySchedule() const;
};