#include "Menu.h"
#include <iostream>      // For cout, cin
#include <limits>        // For numeric_limits
using namespace std;

Menu::Menu(StudentManager& mgr) : manager(mgr) /* Member initializer */ {}
//----------------------------------------------------------------------------------
int Menu::getIntInput(const string& prompt) { // prompt for example (enter integer number)
    int value;
    while (true) {
        cout << "  " << prompt;
        cin >> value;   // get the input after showing the msg to user to enter something
        if (cin.fail()) { // returns true if user entered invalid input (like letters, symbols)
            cin.clear();/*
            allowing input operations to resume after a failure.  When an input operation fails
            (e.g., entering a letter where an integer is expected),
            */
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            /*
             
                            You type: 12345 John Doe [Enter]
                            Buffer:   [1][2][3][4][5][ ][J][o][h][n][ ][D][o][e][\n]
                                      ↑                                       ↑
                                First character                         Newline at end

                            What cin >> value Does
                            When you do cin >> value, it:
                                Takes ONLY the integer from the buffer
                                Leaves the rest behind

                            After cin >> value:

                                Buffer:   [ ][J][o][h][n][ ][D][o][e][\n]
                                          ↑
                                    Leftover! (space, John, Doe, newline)

                            What cin.ignore() Does = It removes (ignores) characters from the buffer.

                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            //         ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^  ^^^^
                            //         How many to ignore                  Stop when you see this

            */
            cout << "  [Error] Please enter a valid integer.\n";
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        /*
            User input: 12345 extra text
            cin >> value → 12345
            cin.fail()? → false
            cin.ignore(...) → discards " extra text\n"
            Return 12345 ✓
        */
    }
}
//----------------------------------------------------------------------------------
double Menu::getDoubleInput(const string& prompt) {
    double value;
    while (true) {
        cout << "  " << prompt;
        cin >> value;
        if (cin.fail()) {  // returns true if user entered invalid input (like letters, symbols)
            cin.clear();/*
            allowing input operations to resume after a failure.  When an input operation fails
            (e.g., entering a letter where an integer is expected),
            */
            cin.ignore(numeric_limits<streamsize>::max(), '\n');/*
                Discards everything up to newline (clears input buffer)
                numeric_limits<streamsize>::max()	Maximum number of characters to ignore (all of them)
            */
            cout << "  [Error] Please enter a valid number.\n";
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}
//----------------------------------------------------------------------------------
string Menu::getStringInput(const string& prompt) { // no need to check fail or something cuz its a clear string value
    string value;
    cout << "  " << prompt;    //
    getline(cin, value);       // --> just read string line
    return value;              //
}
//--------------------------------------------------------------------------------////
//------------------------------Introductions-------------------------------------////
//--------------------------------------------------------------------------------////
void Menu::printHeader() const {                                                  ////
    cout << "\n";                                                                 ////
    cout << "  +======================================+\n";                       ////
    cout << "  |  Student Course Management System   |\n";                        ////
    cout << "  +======================================+\n";                       ////
}                                                                                 ////
//---------------------------------------------------------                       ////
void Menu::printMenu() const {                                                    ////
    cout << "\n";                                                                 ////
    cout << "  +--------------------------------------+\n";                       ////
    cout << "  |  1. Add Student                      |\n";                       ////
    cout << "  |  2. Remove Student                   |\n";                       ////
    cout << "  |  3. Search Student                   |\n";                       ////
    cout << "  |  4. Display All Students             |\n";                       ////
    cout << "  |  5. Enroll Student in Course         |\n";                       ////
    cout << "  |  6. Show Student Courses             |\n";                       ////
    cout << "  |  7. Sort Students by GPA             |\n";                       ////
    cout << "  |  8. Save / Load Data (File)          |\n";                       ////
    cout << "  |  9. Exit                             |\n";                       ////
    cout << "  +--------------------------------------+\n";                       ////
}                                                                                 ////
//--------------------------------------------------------------------------------////
//--------------------------------------------------------------------------------////
//--------------------------------------------------------------------------------////
void Menu::handleAddStudent() {
    cout << "\n  -- Add Student --\n";
    int    id = getIntInput("Enter Student ID: ");              //---------------------------------------------------------------
    string name = getStringInput("Enter Name: ");               // --> take the 3 parameters that program needs to create student
    double gpa = getDoubleInput("Enter GPA (0.0 - 4.0): ");     //---------------------------------------------------------------

    if (manager.addStudent(id, name, gpa))                      // create the student with the parameters through the manager
        cout << "  [OK] Student added successfully.\n";         // ------------------------- success -------------------------//
}
//----------------------------------------------------------------------------------
void Menu::handleRemoveStudent() {
    cout << "\n  -- Remove Student --\n";
    int id = getIntInput("Enter Student ID to remove: ");       // we find the student index by it's id

    if (manager.removeStudent(id))                              // use remove method from manager and it returns bool if succeeded or failed
        cout << "  [OK] Student removed successfully.\n";
    else
        cout << "  [Error] Student with ID " << id << " not found.\n";
}
//----------------------------------------------------------------------------------
void Menu::handleSearchStudent() {                                          // search and print it's info
    cout << "\n  -- Search Student --\n";                   
    int id = getIntInput("Enter Student ID to search: ");

    Student* s = manager.searchStudent(id);
    if (s) {
        cout << "\n  Found:\n";                                             //-------------------------------------------------//
        cout << "  ID   : " << s->getId() << "\n";                          //                                                 //
        cout << "  Name : " << s->getName() << "\n";                        //    show student info id,name,gpa and courses    //
        cout << "  GPA  : " << s->getGpa() << "\n";                         //                                                 //
        cout << "  Courses enrolled: " << s->getCourses().size() << "\n";   //-------------------------------------------------//
    }                                                                       
    else {
        cout << "  [Error] Student with ID " << id << " not found.\n";
    }
}
//----------------------------------------------------------------------------------
void Menu::handleDisplayAll() {
    cout << "\n  -- All Students --";   
    manager.displayAll();                   // display all students method
}
//----------------------------------------------------------------------------------
void Menu::handleEnrollCourse() {
    cout << "\n  -- Enroll in Course --\n";                         //------------------------------------------------------------------------//
    int    id = getIntInput("Enter Student ID: ");                  // to enroll course give me the id of the student that courses belongs to //
    string course = getStringInput("Enter Course Name: ");          //------------------------------------------------------------------------//

    if (manager.searchStudent(id) == nullptr) {
        cout << "  [Error] Student with ID " << id << " not found.\n";  // search student first before we enroll courses
        return;
    }                                                                               //----------------------------------------------------------------------//
    if (manager.enrollStudentInCourse(id, course))                                  // enroll method from manager return true if courses enrolled correctly //
        cout << "  [OK] Enrolled in \"" << course << "\" successfully.\n";          //----------------------------------------------------------------------//
    else
        cout << "  [Warning] Student is already enrolled in \"" << course << "\".\n";
}
//----------------------------------------------------------------------------------
void Menu::handleShowCourses() {
    cout << "\n  -- Show Student Courses --\n";     //--------------------------------------------------------------------//
    int id = getIntInput("Enter Student ID: ");     // get student id and pass to display courses method of manager class //
    manager.displayCourses(id);                     //--------------------------------------------------------------------//
}
//----------------------------------------------------------------------------------
void Menu::handleSortByGpa() {
    cout << "\n  -- Sort Students by GPA --\n";         //-----------------------------------------//
    cout << "  1. Ascending  (lowest first)\n";         // --> lowest first? or highest first? <-- //
    cout << "  2. Descending (highest first)\n";        //-----------------------------------------//
    int choice = getIntInput("Choice: ");

    if (choice == 1) {                                      
        manager.sortByGpa();                            // lowest to highest
        cout << "  [OK] Sorted ascending.\n";
    }
    else if (choice == 2) {
        manager.sortByGpaDesc();                        // highest to lowest
        cout << "  [OK] Sorted descending.\n";
    }
    else {
        cout << "  [Error] Invalid choice.\n";
        return;
    }
    manager.displayAll();
}
//----------------------------------------------------------------------------------
void Menu::handleSaveLoad() {
    cout << "\n  -- Save / Load Data --\n";
    cout << "  1. Save to file\n";                                               //
    cout << "  2. Load from file\n";                                             // --> save or load?
    int choice = getIntInput("Choice: ");                                        //
    string filename = getStringInput("Enter filename (e.g. students.txt): ");

    if (choice == 1) {                  
        if (manager.saveToFile(filename))                                           //------------------- filename example input --------------------//
            cout << "  [OK] Data saved to \"" << filename << "\".\n";               //                                                               //
        else                                                                        //                          students.txt                         //
            cout << "  [Error] Could not save file.\n";                             //                                                               //
    }                                                                               //---------------------------------------------------------------//
    else if (choice == 2) {
        if (manager.loadFromFile(filename))
            cout << "  [OK] Data loaded from \"" << filename << "\".\n";
        else
            cout << "  [Error] Could not open file.\n";
    }
    else {
        cout << "  [Error] Invalid choice.\n";
    }
}
//----------------------------------------------------------------------------------//
//----------------------------------------------------------------------------------//
//----------------------------------------------------------------------------------//
void Menu::run() {
    printHeader();
    bool running = true;
    while (running) {
        printMenu();
        int choice = getIntInput("Enter choice: ");
        switch (choice) {                                   //
        case 1: handleAddStudent();    break;               //
        case 2: handleRemoveStudent(); break;               //
        case 3: handleSearchStudent(); break;               //
        case 4: handleDisplayAll();    break;               // ----> switch to user choice
        case 5: handleEnrollCourse();  break;               //
        case 6: handleShowCourses();   break;               //
        case 7: handleSortByGpa();     break;               //
        case 8: handleSaveLoad();      break;               //
        case 9:
            cout << "\n  Goodbye!\n\n";                     //
            running = false;                                // --> close cya
            break;                                          //
        default:
            cout << "  [Error] Invalid choice. Please enter 1-9.\n";
        }
    }
}