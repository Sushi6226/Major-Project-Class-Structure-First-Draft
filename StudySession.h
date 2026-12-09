
#pragma once
#include <string>

// use time function???


// Responsibility of StudySession.h:
// Represents a student's study session.
// Stores the topic, duration and session status.
// Can start and finish a study session.
// it doesn't show any clock or a timer it just tracks the time

class StudySession 
{
    private:
        std::string topic;
        int durationMinutes;
        bool started;
        bool finished;

    public:
        StudySession(const std::string& topic, int durationMinutes);

        void start(); // start of study session
        void finish(); // end of study session
        void displayDetails() const; // shows session info along with its tipic and course name

};
