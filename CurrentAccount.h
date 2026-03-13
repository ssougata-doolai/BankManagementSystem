#pragma once
#include "Account.h"

// ============================================================
//  CurrentAccount — Inherits from Account
//  Has an overdraft limit, no interest earned
// ============================================================

class CurrentAccount : public Account {
private:
    double overdraftLimit;   // how much can go below zero

public:
    // Constructor
    CurrentAccount(string accNum, double initialBalance, double overdraft)
        : Account(accNum, initialBalance)
    {
        this->overdraftLimit = overdraft;
    }

    // Getter
    double getOverdraftLimit() { return overdraftLimit; }

    // Setter
    void setOverdraftLimit(double o) { overdraftLimit = o; }

    // Override withdraw — allows going into overdraft
    void withdraw(double amount) {
        if (amount <= 0) {
            cout << "  [Error] Amount must be greater than zero." << endl;
            return;
        }
        // can withdraw up to balance + overdraft limit
        if (amount > getBalance() + overdraftLimit) {
            cout << "  [Error] Exceeds overdraft limit!" << endl;
            return;
        }
        // call the parent withdraw if enough normal balance
        // otherwise manually adjust (overdraft scenario)
        if (amount <= getBalance()) {
            Account::withdraw(amount);   // use parent's withdraw
        } else {
            double overdraftUsed = amount - getBalance();
            Account::withdraw(getBalance());   // drain to zero
            cout << "  [Info] Overdraft used: Rs. " << overdraftUsed << endl;
        }
    }

    // POLYMORPHISM — implementing abstract methods

    string getAccountType() override {
        return "Current Account";
    }

    // Current accounts don't earn interest
    double calculateInterest() override {
        return 0.0;
    }

    void displayInfo() override {
        cout << "-----------------------------"           << endl;
        cout << "  Current Account Info"                 << endl;
        cout << "-----------------------------"           << endl;
        cout << "  Acc No    : " << getAccountNumber()   << endl;
        cout << "  Balance   : Rs. " << getBalance()        << endl;
        cout << "  Overdraft : Rs. " << overdraftLimit      << endl;
        cout << "  Interest  : None"                     << endl;
        cout << "  Status    : " << (getIsActive() ? "Active" : "Closed") << endl;
        cout << "-----------------------------"           << endl;
    }
};
