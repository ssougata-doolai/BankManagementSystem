#include <iostream>
#include <limits>
#include "Bank.h"
using namespace std;

// ============================================================
//  Helper — clear input after bad entry
// ============================================================
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// ============================================================
//  Main Menu
// ============================================================
void showMenu() {
    cout << "\n==============================" << endl;
    cout << "    BANK MANAGEMENT SYSTEM   "   << endl;
    cout << "==============================" << endl;
    cout << "  1. Add New Customer"           << endl;
    cout << "  2. Open Account"               << endl;
    cout << "  3. Deposit Money"              << endl;
    cout << "  4. Withdraw Money"             << endl;
    cout << "  5. Transfer Money"             << endl;
    cout << "  6. View Account Info"          << endl;
    cout << "  7. View All Customers"         << endl;
    cout << "  8. Apply Monthly Interest"     << endl;
    cout << "  9. Save & Exit"                << endl;
    cout << "==============================" << endl;
    cout << "  Enter choice: ";
}

// ============================================================
//  MAIN
// ============================================================
int main() {
    Bank bank("My Bank");
    int choice;

    cout << "\n  Welcome to My Bank!" << endl;

    while (true) {
        showMenu();
        cin >> choice;

        if (cin.fail()) {
            clearInput();
            cout << "  [Error] Please enter a number." << endl;
            continue;
        }

        if (choice == 1) {
            // --- Add Customer ---
            string name, phone, email;
            cout << "\n  Enter Name  : "; cin >> ws; getline(cin, name);
            cout << "  Enter Phone : "; getline(cin, phone);
            cout << "  Enter Email : "; getline(cin, email);
            bank.addCustomer(name, phone, email);

        } else if (choice == 2) {
            // --- Open Account ---
            string accNum, type;
            double balance;
            cout << "\n  Enter Account Number : "; cin >> accNum;
            cout << "  Account Type (S=Savings / C=Current): "; cin >> type;
            cout << "  Initial Deposit (Rs.)  : "; cin >> balance;
            bank.openAccount(accNum, type, balance);

        } else if (choice == 3) {
            // --- Deposit ---
            string accNum;
            double amount;
            cout << "\n  Enter Account Number : "; cin >> accNum;
            cout << "  Enter Amount         : "; cin >> amount;
            bank.deposit(accNum, amount);

        } else if (choice == 4) {
            // --- Withdraw ---
            string accNum;
            double amount;
            cout << "\n  Enter Account Number : "; cin >> accNum;
            cout << "  Enter Amount         : "; cin >> amount;
            bank.withdraw(accNum, amount);

        } else if (choice == 5) {
            // --- Transfer ---
            string from, to;
            double amount;
            cout << "\n  From Account : "; cin >> from;
            cout << "  To Account   : "; cin >> to;
            cout << "  Amount       : "; cin >> amount;
            bank.transfer(from, to, amount);

        } else if (choice == 6) {
            // --- View Account ---
            string accNum;
            cout << "\n  Enter Account Number : "; cin >> accNum;
            bank.displayAccount(accNum);

        } else if (choice == 7) {
            // --- View All Customers ---
            bank.displayAllCustomers();

        } else if (choice == 8) {
            // --- Apply Interest ---
            bank.applyInterestToAll();

        } else if (choice == 9) {
            // --- Save & Exit ---
            cout << "\n  Saving data..." << endl;
            bank.saveToFiles();
            cout << "  Goodbye!" << endl;
            break;

        } else {
            cout << "  [Error] Invalid option. Try again." << endl;
        }
    }

    return 0;
}
