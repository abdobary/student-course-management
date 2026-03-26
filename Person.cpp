#include "Person.h"
#include <iostream>

Person::Person() : name("") {} // default constructor and initialize the name to empty

Person::Person(const string& name) // Parameterized constructor
    : name(name) {} // Member initializer list that initializes the name member variable with the parameter value

string Person::getName() const {
    return name;
}

void Person::setName(const string& name) {
    this->name = name;
}

void Person::display() const {
    cout << "Name: " << name;
}