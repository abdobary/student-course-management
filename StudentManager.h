#pragma once
#include "Student.h"
#include <vector>
#include <string>
using namespace std;

class StudentManager {
private:
    vector<Student> students; // Container storing all Student objects

    int findIndexById(int id) const; //only used internally by the class
    // findIndexById - Searches for a student by ID

public:
    bool addStudent(int id, const string& name, double gpa);
    bool removeStudent(int id);
    Student* searchStudent(int id); //Searches for student by ID // Returns pointer to Student

    void displayAll() const; // Displays all students
    void displayCourses(int id) const; // Displays all courses

    bool enrollStudentInCourse(int id, const string& course); /*
        Enrolls a specific student in a course
        Returns true if student found and enrollment successful
        Returns false if student not found
    */

    //--------------------------------------- SORTS -----------------------------------------//
    void sortByGpa();     // Sorts students by GPA in ascending order (lowest to highest)    //
    void sortByGpaDesc(); // Sorts students by GPA in descending order (highest to lowest)   //
    //---------------------------------------------------------------------------------------//

    //----------------- save & load -----------------//
    bool saveToFile(const string& filename) const;   //
    bool loadFromFile(const string& filename);       //
    //-----------------------------------------------//

    int count() const; // Returns the number of students currently in the manager
};