#pragma once // Prevents the header file from being included multiple times
#include <string>
using namespace std;

class Person {
protected:
    string name;

public:
    Person();
    Person(const string& name);

    string getName() const; // Returns name
    void setName(const string& name); // Sets name (const reference avoids copy)

    virtual void display() const; // Derived classes (like Student) can override this

    virtual ~Person() = default; // Virtual destructor (defaulted)
    /*
        Ensures proper cleanup when deleting a derived object through a base pointer
        Example: Person* p = new Student(); delete p; 
        - without virtual destructor, only Person destructor runs
    */
};