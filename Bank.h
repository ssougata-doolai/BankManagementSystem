#pragma once
#include <vector>
#include <fstream>
#include <sstream>
#include <cstdlib>      // for system()
#include "Customer.h"
#include "SavingsAccount.h"
#include "CurrentAccount.h"

// ============================================================
//  Bank — Main Manager Class
//  Manages all customers and accounts
//  Also handles FILE HANDLING — save & load data
// ============================================================

class Bank {
private:
    string bankName;
    vector<Customer*>  customers;   // list of all customers
    vector<Account*>   accounts;    // list of all accounts (polymorphic!)
    int nextCustomerId;
    int nextAccountId;

    // ---- Folder & File names ----
    const string DATA_FOLDER    = "data";
    const string CUSTOMERS_FILE = "data/customers.txt";
    const string ACCOUNTS_FILE  = "data/accounts.txt";

public:
    // Constructor
    Bank(string name) {
        this->bankName       = name;
        this->nextCustomerId = 1;
        this->nextAccountId  = 1;

        // Create the data/ folder if it doesn't exist
        system("mkdir data 2>nul");   // Windows command (2>nul hides error if folder already exists)

        loadFromFiles();   // load saved data on startup
    }

    // Destructor — save data and free memory
    ~Bank() {
        saveToFiles();
        for (auto c : customers) delete c;
        for (auto a : accounts)  delete a;
    }

    // ============================================================
    //  ADD CUSTOMER
    // ============================================================
    void addCustomer(string name, string phone, string email) {
        string accNum = "ACC" + to_string(nextAccountId++);
        Customer* c = new Customer(nextCustomerId++, name, phone, email, accNum);
        customers.push_back(c);
        cout << "\n  [OK] Customer added successfully!" << endl;
        cout << "  Account Number: " << accNum          << endl;
    }

    // ============================================================
    //  FIND CUSTOMER by account number
    // ============================================================
    Customer* findCustomer(string accNum) {
        for (auto c : customers) {
            if (c->getAccountNumber() == accNum)
                return c;
        }
        return nullptr;
    }

    // ============================================================
    //  OPEN ACCOUNT — create savings or current for a customer
    // ============================================================
    void openAccount(string accNum, string type, double initialBalance) {
        Customer* c = findCustomer(accNum);
        if (c == nullptr) {
            cout << "  [Error] Customer not found." << endl;
            return;
        }

        Account* acc = nullptr;

        if (type == "savings" || type == "S") {
            acc = new SavingsAccount(accNum, initialBalance, 0.05); // 5% interest
        } else if (type == "current" || type == "C") {
            acc = new CurrentAccount(accNum, initialBalance, 500000.0); // Rs. 500000 overdraft
        } else {
            cout << "  [Error] Invalid account type." << endl;
            return;
        }

        accounts.push_back(acc);
        cout << "\n  [OK] " << acc->getAccountType() << " opened for " << c->getName() << endl;
    }

    // ============================================================
    //  FIND ACCOUNT by account number
    // ============================================================
    Account* findAccount(string accNum) {
        for (auto a : accounts) {
            if (a->getAccountNumber() == accNum)
                return a;
        }
        return nullptr;
    }

    // ============================================================
    //  DEPOSIT
    // ============================================================
    void deposit(string accNum, double amount) {
        Account* a = findAccount(accNum);
        if (a == nullptr) {
            cout << "  [Error] Account not found." << endl;
            return;
        }
        a->deposit(amount);
    }

    // ============================================================
    //  WITHDRAW
    // ============================================================
    void withdraw(string accNum, double amount) {
        Account* a = findAccount(accNum);
        if (a == nullptr) {
            cout << "  [Error] Account not found." << endl;
            return;
        }
        a->withdraw(amount);
    }

    // ============================================================
    //  TRANSFER between two accounts
    // ============================================================
    void transfer(string fromAcc, string toAcc, double amount) {
        Account* from = findAccount(fromAcc);
        Account* to   = findAccount(toAcc);

        if (from == nullptr || to == nullptr) {
            cout << "  [Error] One or both accounts not found." << endl;
            return;
        }

        cout << "\n  Transferring Rs." << amount << " from "
             << fromAcc << " to " << toAcc << "..." << endl;

        from->withdraw(amount);
        to->deposit(amount);
    }

    // ============================================================
    //  DISPLAY all customers
    // ============================================================
    void displayAllCustomers() {
        if (customers.empty()) {
            cout << "  No customers found." << endl;
            return;
        }
        cout << "\n===== All Customers =====" << endl;
        for (auto c : customers) {
            c->displayInfo();   // POLYMORPHISM in action
        }
    }

    // ============================================================
    //  DISPLAY account info
    // ============================================================
    void displayAccount(string accNum) {
        Account* a = findAccount(accNum);
        if (a == nullptr) {
            cout << "  [Error] Account not found." << endl;
            return;
        }
        a->displayInfo();   // POLYMORPHISM — calls correct version
    }

    // ============================================================
    //  APPLY INTEREST to all savings accounts
    // ============================================================
    void applyInterestToAll() {
        cout << "\n  Applying monthly interest..." << endl;
        for (auto a : accounts) {
            double interest = a->calculateInterest();  // POLYMORPHISM
            if (interest > 0) {
                cout << "  " << a->getAccountNumber()
                     << " (" << a->getAccountType() << ")"
                     << " -> +Rs." << interest << endl;
                a->deposit(interest);
            }
        }
    }

    // ============================================================
    //  FILE HANDLING — Save all data to text files
    // ============================================================
    void saveToFiles() {
        // --- Save Customers ---
        ofstream cFile(CUSTOMERS_FILE);
        if (cFile.is_open()) {
            for (auto c : customers) {
                // Format: id,name,phone,email,accountNumber
                cFile << c->getId()            << ","
                      << c->getName()          << ","
                      << c->getPhone()         << ","
                      << c->getEmail()         << ","
                      << c->getAccountNumber() << "\n";
            }
            cFile.close();
            cout << "  [Saved] Customers saved to " << CUSTOMERS_FILE << endl;
        }

        // --- Save Accounts ---
        ofstream aFile(ACCOUNTS_FILE);
        if (aFile.is_open()) {
            for (auto a : accounts) {
                // Format: type,accountNumber,balance
                aFile << a->getAccountType()   << ","
                      << a->getAccountNumber() << ","
                      << a->getBalance()       << "\n";
            }
            aFile.close();
            cout << "  [Saved] Accounts saved to " << ACCOUNTS_FILE << endl;
        }
    }

    // ============================================================
    //  FILE HANDLING — Load data from text files on startup
    // ============================================================
    void loadFromFiles() {
        // --- Load Customers ---
        ifstream cFile(CUSTOMERS_FILE);
        if (cFile.is_open()) {
            string line;
            while (getline(cFile, line)) {
                stringstream ss(line);
                string idStr, name, phone, email, accNum;
                getline(ss, idStr,  ',');
                getline(ss, name,   ',');
                getline(ss, phone,  ',');
                getline(ss, email,  ',');
                getline(ss, accNum, ',');

                int id = stoi(idStr);
                Customer* c = new Customer(id, name, phone, email, accNum);
                customers.push_back(c);
                if (id >= nextCustomerId) nextCustomerId = id + 1;
            }
            cFile.close();
        }

        // --- Load Accounts ---
        ifstream aFile(ACCOUNTS_FILE);
        if (aFile.is_open()) {
            string line;
            while (getline(aFile, line)) {
                stringstream ss(line);
                string type, accNum, balStr;
                getline(ss, type,   ',');
                getline(ss, accNum, ',');
                getline(ss, balStr, ',');

                double balance = stod(balStr);
                Account* acc = nullptr;

                if (type == "Savings Account") {
                    acc = new SavingsAccount(accNum, balance, 0.05);
                } else if (type == "Current Account") {
                    acc = new CurrentAccount(accNum, balance, 500000.0);
                }

                if (acc != nullptr) accounts.push_back(acc);
            }
            aFile.close();
        }
    }
};
