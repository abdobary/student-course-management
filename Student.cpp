#include "Student.h"
#include <iostream>
#include <iomanip> // Input/Output Manipulators

Student::Student() : Person(), id(0), gpa(0.0) {
  /*
    Student::Student() - Default constructor definition

    : Person() - Calls base class Person's default constructor (initializes name to "")

    , id(0), gpa(0.0) - Member initializer list: initializes id to 0, gpa to 0.0

    ---------The courses set is default-initialized (empty) automatically---------
  */
}


Student::Student(int id, const string& name, double gpa)
    : Person(name), id(id), gpa(gpa) {
    /*
        : Person(name) - Calls base class Person's parameterized constructor (initializes name)

        , id(id), gpa(gpa) - Initializes student's id and gpa with parameter values

        { } - Empty body; all initialization done

        ---------The courses set is default-initialized (empty) automatically---------  
    */
}

//------------------------------------- Getter Methods -------------------------------------//
int Student::getId() const { return id; }                                                   //
double Student::getGpa() const { return gpa; }                                              //
const set<string>& Student::getCourses() const { return courses; }                          //
//------------------------------------------------------------------------------------------//

//------------------------------------- Setter Methods -------------------------------------//
void Student::setId(int id) { this->id = id; }                                              //
void Student::setGpa(double gpa) { this->gpa = gpa; }                                       //
//------------------------------------------------------------------------------------------//

bool Student::enrollCourse(const string& course) {
    // auto result - result is a pair<iterator, bool>:
    // result.first - iterator to the inserted element (or existing element)
    auto result = courses.insert(course); 
    return result.second; // true if insertion occurred, false if course already existed
    /*
                  ---------------example---------------
        string courseName = *result.first;   // This gives "courseName"
        bool wasInserted  = result.second;   // This gives true

        // Find a specific course
        auto it = courses.find("courseName");
        if (it != courses.end()) {
            string course = *it;  // "courseName"
            cout << "Found: " << course << endl;
        } else {
            cout << "Course not found" << endl;
        }
    */
}

bool Student::dropCourse(const string& course) {
    return courses.erase(course) > 0;
    // courses.erase(course) - Removes course from set, returns number of elements removed(0 or 1)
    // > 0 - Returns true if course was found and removed, false if course wasn't enrolled
}

void Student::display() const {  // Overrides Person's virtual display method
    cout << left                 // Sets output to left-aligned
         << setw(8) << id        // Sets field width to 8 characters for id
         << setw(20) << name     // Sets field width to 20 characters for name
         << fixed                // show decimal numbers normally (like 3.75) instead of using scientific notation (like 3.75e+00)
         << setprecision(2)      // Shows 2 decimal places for gpa
         << gpa;                 // Outputs the gpa value
    /*
        #include <iostream>   // For cout, left, fixed
        #include <iomanip>    // For setw, setprecision
    */
    /*
        example output
                        123456789-->
                12345678--------------------   two decimal
        output: 12345   John Smith          3.    75
    */
}