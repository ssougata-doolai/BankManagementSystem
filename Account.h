#pragma once
#include <iostream>
#include <string>
using namespace std;

// ============================================================
//  Account — Abstract Base Class
//  Parent of SavingsAccount and CurrentAccount
// ============================================================

class Account {
private:
    string accountNumber;
    double balance;
    bool isActive;

public:
    // Constructor
    Account(string accNum, double initialBalance) {
        this->accountNumber = accNum;
        this->balance = initialBalance;
        this->isActive = true;
    }

    // Getters
    string getAccountNumber() {
        return accountNumber;
    }

    double getBalance() {
        return balance;
    }

    bool getIsActive() {
        return isActive;
    }

    // Deposit money
    void deposit(double amount) {
        if (amount <= 0) {
            cout << "  [Error] Amount must be greater than zero." << endl;
            return;
        }
        balance += amount;
        cout << "  [OK] Deposited Rs. " << amount << endl;
        cout << "  New Balance: Rs. "   << balance << endl;
    }

    // Withdraw money
    void withdraw(double amount) {
        if (amount <= 0) {
            cout << "  [Error] Amount must be greater than zero." << endl;
            return;
        }
        if (amount > balance) {
            cout << "  [Error] Insufficient balance!" << endl;
            return;
        }
        balance -= amount;
        cout << "  [OK] Withdrawn Rs. " << amount << endl;
        cout << "  New Balance: Rs. "   << balance << endl;
    }

    // Close account
    void closeAccount() {
        isActive = false;
        cout << "  Account " << accountNumber << " has been closed." << endl;
    }

    // ABSTRACTION — child classes must define these
    virtual string getAccountType() = 0;
    virtual double calculateInterest() = 0;
    virtual void   displayInfo() = 0;

    virtual ~Account() {}
};
