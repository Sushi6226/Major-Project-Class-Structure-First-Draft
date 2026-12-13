
#pragma once 
#include <string>
#include <vector>
#include "Assignment.h"

// Responsibility of Course.h :
// Represents one course in the student's planner.
// Stores the course name, instructor, and assignments.
// Can add, complete and display assignments.

class Course 
{
    private:

        std::string name;
        std::string instructor;
        std::vector <Assignment> assignments; // course should be able contain multiple assignment objects.
        int courseId = 0; // unique id for each course
        int credits = 0; 
    public:

        Course(const std::string& name, const std::string & instructor);

        void addAssignment (const Assignment& task); // it adds assignments to the course 
        void markAssignmentComplete (const std::string& title); //it marks assignments whether its done or not 
        void showAssignments() const; // revelas all the assignments

        std::string getName() const;

        const std::vector <Assignment>& getAssignments() const;

        void setCourseDetails(int id, int credits);
        int getId() const;
        int getCredits() const;

        int searchAssignment(int id) const; // index in assignments or -1 is missing
        bool removeAssignment(int id);
        bool updateAssignment(const Assignment& task); // saves an edited copy with the same ID

        double calculateProgress() const; // percentage of assignments completed
        double calculateGrade() const; // average of graded assignments, or -1 is none
        void showOverdueAssignments(const std::string& today) const;
        std::string getSaveData() const; // course details followed by its assignment records
        void showCourseInfo() const;
        void recordAssignmentGrade();
};
//
