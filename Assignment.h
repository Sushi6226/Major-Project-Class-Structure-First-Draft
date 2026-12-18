
#pragma once // its works as backup plan ig
#include <string>

// Responsibility of Assignment.h:
// Represents one assignment for a course.
// Stores its title, due date and completion status.
// Can mark an assignment complete and display its details.

class Assignment 
{
    private:
        std::string title;  
        std::string dueDate;
        bool completed;
        int assignmentId = 0;
        int difficulty = 1; // 1 for easy, 2 for medium and 3 for hard
        int estimatedMinutes = 0;
        double grade = -1; // -1 means failed and 0 is a real score
        

    public:
        Assignment(const std::string& title, const std::string& dueDate);

        void markComplete(); 
        void displayDetails() const; // it displays title, due date, status

        std::string getDueDate() const; // it returns due date
        bool isCompleted() const; 

        // use get title yap ig 
        std::string getTitle() const;
        int getId() const;
        int getEstimatedMinutes() const;
        double getGrade() const;

        void setStudyDetails(int id, int difficulty, int estimatedMinutes);
        void updateAssignment(const std::string& title, const std::string& dueDate);
        bool hasHigherPriority(const Assignment& other) const; // earlier deadline, then harder task
        bool isOverdue(const std::string& today) const; // unfinished and due before today
        void recordGrade(double percent);

        std::string getSaveData() const; // one assignment record for the planner file
};


