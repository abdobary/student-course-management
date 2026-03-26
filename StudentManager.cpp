#include "StudentManager.h"
#include <iostream>     // For cout
#include <iomanip>      // For setw, setprecision, fixed
#include <algorithm>    // For find_if, sort, count_if
#include <fstream>      // For file operations (ifstream, ofstream)
#include <sstream>      // For stringstream (parsing strings)
using namespace std;

int StudentManager::findIndexById(int id) const { 
    for (int i = 0; i < (int)students.size(); ++i) // loop on students vector to get index of student id
        if (students[i].getId() == id)
            return i; // Returns index if found
    return -1; // if not found
}
//-----------------------------------------------------------------------------------------//
bool StudentManager::addStudent(int id, const string& name, double gpa) {
    auto it = find_if(students.begin(), students.end(), // find_if - searching Algorithm that uses a lambda function
        
        [id](const Student& s)          // one parameter tells the algorithm to take 1 element from array
        {                               //
            return s.getId() == id;     //
        }                               // --> lambda function end
    );
    /*
        Part:	            Code:	                        Meaning:
            Capture             [id]	                            Capture variable id by value to use inside lambda
            Parameters          (const Student & s)	            Takes a Student by const reference
            Body                { return s.getId() == id; }	    Returns true if student ID matches
    */

    if (it != students.end()) { // student exists?
        cout << "  [Error] Student with ID " << id << " already exists.\n";
        return false;
    }
    if (gpa < 0.0 || gpa > 4.0) { // error if entered gpa like (-5 or 10) - range[0.0-4.0]
        cout << "  [Error] GPA must be between 0.0 and 4.0.\n";
        return false;
    }
    
    students.emplace_back(id, name, gpa);/*
    //----------------- It's equivalent to doing this manually -----------------//
    Student temp(12345, "John Smith", 3.75);     // Create Student object       //
    students.push_back(temp);                    // Copy into vector            //
    //--------------------------------------------------------------------------//
    */
    return true; // student has been added successfully
}
//-----------------------------------------------------------------------------------------//
bool StudentManager::removeStudent(int id) {
    int idx = findIndexById(id); // get index of the student in the vector array
    if (idx == -1) return false; // not found
    students.erase(students.begin() + idx); // remove the student with its index
    return true; // student has been removed successfully
}
//-----------------------------------------------------------------------------------------//
Student* StudentManager::searchStudent(int id) {
    auto it = find_if(students.begin(), students.end(), // find_if - searching Algorithm that uses a lambda function
        
        [id](const Student& s)          // one parameter tells the algorithm to take 1 element from array
        {                               // 
            return s.getId() == id;     //
        }                               // --> lambda function end
    ); 
    /*
        Part:	            Code:	                        Meaning:
          Capture             [id]	                            Capture variable id by value to use inside lambda
          Parameters          (const Student & s)	            Takes a Student by const reference
          Body                { return s.getId() == id; }	    Returns true if student ID matches
    */
    
    return (it != students.end()) ? &(*it) : nullptr;
    // &(*it) - Dereferences iterator to get Student, then takes address
}
//-----------------------------------------------------------------------------------------//
void StudentManager::displayAll() const {
    if (students.empty()) {
        cout << "  No students found.\n";
        return;
    }

    cout << "\n";                                                                   
    cout << string(50, '-') << "\n";
    cout << left << setw(8) << "ID" << setw(20) << "Name" << "GPA\n";
    cout << string(50, '-') << "\n";
    /*                      example output
        --------------------------------------------------     50 dashes
        ID      Name                GPA
        --------------------------------------------------     50 dashes
    */

    for (const auto& s : students) {    //
        s.display();                    //--->  loop on students array and display them with display method
        cout << "\n";                   //
    }                                   //
    cout << string(50, '-') << "\n"; // --------------------------------------------------     50 dashes

    int highGpa = (int)count_if(students.begin(), students.end(), // ard algorithm from the <algorithm> header 
                                                                  // that counts the number of elements in a range 
                                                                  // that satisfy a given condition.
        [](const Student& s)            // one parameter tells the algorithm to take 1 element from array
        {                               // 
            return s.getGpa() >= 3.0;   //
        }                               // --> lambda function end
    );

    //----------------------------------------------//
    cout << "  Total students: " << students.size() // --> print all students who have gpa >= 30
        << "  |  GPA >= 3.0: " << highGpa << "\n\n";//
}
//-----------------------------------------------------------------------------------------//
void StudentManager::displayCourses(int id) const {    // Displays all courses for a specific student
    int idx = findIndexById(id);                    //
    if (idx == -1) {                                //
        cout << "  [Error] Student not found.\n";   // --> if student that i want to show it's courses not found then exit
        return;                                     //
    }                                               //

    const Student& s = students[idx];               // get ref of the student from vector arr
    const set<string>& courses = s.getCourses();    // use its method (getCourses) to get courses and store them in arr of set

    cout << "\n  Courses for " << s.getName() << " (ID: " << id << "):\n";
    if (courses.empty()) {                      // 
        cout << "    No courses enrolled.\n";   //  check first if no courses to show
    }                                           //
    else {
        int i = 1;
        for (const auto& c : courses)                       //
            cout << "    " << i++ << ". " << c << "\n";     // loop to print the courses
    }                                                       //
    cout << "\n";
}

//-----------------------------------------------------------------------------------------//
bool StudentManager::enrollStudentInCourse(int id, const string& course) { 
    int idx = findIndexById(id);                        // find student first
    if (idx == -1) return false;                        // it exists so no add student
    return students[idx].enrollCourse(course);          // student not exists so add him
}
//-----------------------------------------------------------------------------------------//
void StudentManager::sortByGpa() {
    sort(students.begin(), students.end(),
        [](const Student& a, const Student& b)      // two parameters tell the algorithm to take 2 elements from array
        {                                           // 
            return a.getGpa() < b.getGpa();         //
        }                                           // --> lambda function end
    );
}
//-----------------------------------------------------------------------------------------//
void StudentManager::sortByGpaDesc() {
    sort(students.begin(), students.end(),
        [](const Student& a, const Student& b)      // two parameters tell the algorithm to take 2 elements from array
        {                                           //
            return a.getGpa() > b.getGpa();         //
        }                                           // --> lambda function end
    );
}
//-----------------------------------------------------------------------------------------//
int StudentManager::count() const {
    return (int)students.size();    // count the students and cast to int to return integer counter
}
//-----------------------------------------------------------------------------------------//
bool StudentManager::saveToFile(const string& filename) const { // Returns true if save successful, false if failed
    ofstream file(filename); // Output file stream (for writing) // Creates and opens file with given name
    if (!file.is_open()) return false; // Checks if file not opened successfully then return

    for (const auto& s : students) { // const auto& s - Const reference to each Student (no copying)
        
        //----------------------------------------------------------
        file << s.getId() << "|"                                    //
             << s.getName() << "|"                                  // --> Example: 12345|John Smith|3.75|
             << fixed << setprecision(2) << s.getGpa() << "|";      //
        //----------------------------------------------------------

        const auto& courses = s.getCourses(); // Const reference to the set of courses
        int i = 0;
        for (const auto& c : courses) {
            if (i++ > 0) file << ",";       // example = Multiple courses: MATH101,PHYS201,CS301
            file << c;
        }
        file << "\n";           //--------------------------------------------------------//
    }                           // Example: 12345|John Smith|3.75|MATH101,PHYS201,CS301   //
    return true;                //--------------------------------------------------------//
}
//-----------------------------------------------------------------------------------------//
bool StudentManager::loadFromFile(const string& filename) { // Returns true if load successful, false if failed
    ifstream file(filename);           // Input file stream (for reading) // file(filename) -> Opens file for reading
    if (!file.is_open()) return false; // Checks if file not opened successfully then return

    students.clear(); // empty my students array // Replaces current data with what's loaded from file
    string line;

    while (getline(file, line)) { // Reads one line from file into line
        if (line.empty()) continue; // Prevents errors from empty lines

        stringstream ss(line);  // Creates a stream to parse the line
        string token;           // Temporary string to hold each parsed field

        getline(ss, token, '|'); int id = stoi(token);          // Reads until pipe // reads the id
        getline(ss, token, '|'); string name = token;           // Reads until pipe // reads the name
        getline(ss, token, '|'); double gpa = stod(token);      // Reads until pipe // reads the gpa

        Student s(id, name, gpa);   // store the data that has been read from the line into temporary s Student

        string coursesPart;         // now for the courses part of the line
        getline(ss, coursesPart);   // reads the rest of the line (everything after the third pipe)

        /*  """""""""""""""""""""""""""""""""12345|John Smith|3.75|MATH101,PHYS201,CS301"""""""""""""""""""""""""""""""""
            after getline1 the string become "John Smith|3.75|MATH101,PHYS201,CS301"                                    "
            after getline2 the string become "3.75|MATH101,PHYS201,CS301"                                               "
            after getline3 the string become "MATH101,PHYS201,CS301"                                                    "
            getline4 = "MATH101,PHYS201,CS301"                                                                          "
            """""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""
        */

        if (!coursesPart.empty()) {             // check if not empty
            stringstream cs(coursesPart);       // to parse the line again
            string course;                      // temp var
            while (getline(cs, course, ','))    // first token = first course
                if (!course.empty())            // if token not empty then enroll the course(token)
                    s.enrollCourse(course);
        }
        students.push_back(s); // add the student to the vector array
    }
    return true;
}