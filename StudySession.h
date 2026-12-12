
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
        int sessionId = 0;
        int courseId = 0; // 0 until the session is linked to a course
        std::string sessionDate;


    public:
        StudySession(const std::string& topic, int durationMinutes);

        void start(); // start of study session
        void finish(); // end of study session
        void displayDetails() const; // shows session info along with its tipic and course name
        
        void setSessionDetails(int id, int courseId, const std::string& date);
        int getDuration() const; // minutes entered for this session
        bool isFinished() const;
        std::string getSaveData() const; // includes IDs, date, topic, minutes and status

};
