#pragma once
#include "StudentManager.h"

class Menu {
private:
    StudentManager& manager;  // that's the main thing after menu so the whole program is about (manager and menu)

    //------------------- get inputs -------------------//
    int    getIntInput    (const string& prompt);       //
    double getDoubleInput (const string& prompt);       //
    string getStringInput (const string& prompt);       //
    //--------------------------------------------------//

    //------------ handlers ------------//
    void handleAddStudent();            //
    void handleRemoveStudent();         //
    void handleSearchStudent();         //
    void handleDisplayAll();            //
    void handleEnrollCourse();          //
    void handleShowCourses();           //
    void handleSortByGpa();             //
    void handleSaveLoad();              //
    //----------------------------------//

public:
    Menu(StudentManager& mgr);  // parameterized constructor
    void run();  // run the whole program in the main.cpp

    //------------------------------ introductions -----------------------------//
    void printHeader() const; // header = what program about                    // 
    void printMenu() const;   // menu   = selections to select between          //
    //--------------------------------------------------------------------------//
};