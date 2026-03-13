#pragma once
#include "Person.h"

// ============================================================
//  Customer — Inherits from Person
// ============================================================

class Customer : public Person {
private:
    string accountNumber;
    string email;

public:
    // Constructor — calls Person's constructor first
    Customer(int id, string name, string phone, string email, string accNum)
        : Person(id, name, phone)   // calling parent constructor
    {
        this->email = email;
        this->accountNumber = accNum;
    }

    // Getters
    string getEmail() {
        return email;
    }
    string getAccountNumber() {
        return accountNumber;
    }

    // Setters
    void setEmail(string e) {
        email = e;
    }
    void setAccountNumber(string a) {
        accountNumber = a;
    }

    // POLYMORPHISM — overriding the parent's pure virtual function
    void displayInfo() override {
        cout << "-----------------------------" << endl;
        cout << "  Customer Info"               << endl;
        cout << "-----------------------------" << endl;
        cout << "  ID      : " << getId()        << endl;
        cout << "  Name    : " << getName()      << endl;
        cout << "  Phone   : " << getPhone()     << endl;
        cout << "  Email   : " << email          << endl;
        cout << "  Acc No  : " << accountNumber  << endl;
        cout << "-----------------------------" << endl;
    }
};
