#pragma once
#include "Person.h"
#include <set>
#include <string>
using namespace std;

class Student : public Person { // public inheritance
private:
    int    id;
    double gpa;
    set<string> courses;

public:
    Student(); // Default constructor
    Student(int id, const string& name, double gpa); // Parameterized constructor

    //------------------------------------------------ Getter Methods ------------------------------------------------//
    int getId() const;                                                                                                //
    double getGpa() const;                                                                                            //
    const set<string>& getCourses() const; // const ref of Set of course names (automatically sorted, no duplicates)  //
    //----------------------------------------------------------------------------------------------------------------//
    
    //---------Setter Methods---------//
    void setId(int id);               //
    void setGpa(double gpa);          //
    //--------------------------------//

    bool enrollCourse(const string& course); // Add course, returns true if successful
    bool dropCourse(const string& course); // Remove course, returns true if existed

    void display() const override; // override keyword indicates this overrides a virtual function from Person
};