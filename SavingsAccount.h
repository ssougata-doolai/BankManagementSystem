#pragma once
#include "Account.h"

// ============================================================
//  SavingsAccount — Inherits from Account
//  Has an interest rate, earns interest monthly
// ============================================================

class SavingsAccount : public Account {
private:
    double interestRate;   // e.g. 0.05 means 5% per year

public:
    // Constructor — calls Account constructor
    SavingsAccount(string accNum, double initialBalance, double rate)
        : Account(accNum, initialBalance)   // calling parent constructor
    {
        this->interestRate = rate;
    }

    // Getter
    double getInterestRate() { return interestRate; }

    // Setter
    void  setInterestRate(double r) { interestRate = r; }

    // POLYMORPHISM — implementing abstract methods from Account

    string getAccountType() override {
        return "Savings Account";
    }

    // Simple interest = balance * rate / 12  (monthly)
    double calculateInterest() override {
        double interest = getBalance() * interestRate / 12;
        return interest;
    }

    void displayInfo() override {
        cout << "-----------------------------"          << endl;
        cout << "  Savings Account Info"                << endl;
        cout << "-----------------------------"          << endl;
        cout << "  Acc No   : " << getAccountNumber()   << endl;
        cout << "  Balance  : Rs. " << getBalance()        << endl;
        cout << "  Interest : " << interestRate * 100 << "% per year" << endl;
        cout << "  Monthly  : Rs. " << calculateInterest() << endl;
        cout << "  Status   : " << (getIsActive() ? "Active" : "Closed") << endl;
        cout << "-----------------------------"          << endl;
    }
};
