#pragma once
#include <iostream>
#include <string>
using namespace std;

// ============================================================
//  Person — Abstract Base Class
//  This is the parent of Customer and Employee
// ============================================================

class Person {
private:
    // ENCAPSULATION — data is private, only accessible via getters/setters
    int    id;
    string name;
    string phone;

public:
    // Constructor
    Person(int id, string name, string phone) {
        this->id = id;
        this->name = name;
        this->phone = phone;
    }

    // Getters
    int getId() {
        return id;
    }

    string getName() {
        return name;
    }

    string getPhone() {
        return phone;
    }

    // Setters
    void setName(string n) {
        name = n;
    }
    void setPhone(string p) {
        phone = p;
    }

    // ABSTRACTION — pure virtual function
    // Every child class MUST implement this
    virtual void displayInfo() = 0;

    // Virtual destructor (good practice with inheritance)
    virtual ~Person() {}
};
