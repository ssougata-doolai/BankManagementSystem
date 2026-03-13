# 🏦 Bank Management System

A console-based **Bank Management System** built in **C++** that demonstrates all 4 pillars of Object-Oriented Programming (OOP) with file handling for data persistence.

---

## 📌 Features

- Add new customers
- Open Savings or Current accounts
- Deposit and withdraw money
- Transfer money between accounts
- View account and customer details
- Apply monthly interest to savings accounts
- Auto-save and load data from files

---

## 🧱 OOP Concepts Used

| Pillar | How It's Applied |
|---|---|
| **Encapsulation** | Private data in all classes, accessed via getters and setters |
| **Abstraction** | `Person` and `Account` are abstract base classes with pure virtual functions |
| **Inheritance** | `Customer` inherits from `Person` — `SavingsAccount` and `CurrentAccount` inherit from `Account` |
| **Polymorphism** | `displayInfo()`, `calculateInterest()`, `getAccountType()` behave differently per class |

---

## 📁 Project Structure

```
BankManagementSystem/
├── main.cpp              → Entry point, menu-driven interface
├── Person.h              → Abstract base class for all people
├── Customer.h            → Inherits Person, represents a bank customer
├── Account.h             → Abstract base class for all accounts
├── SavingsAccount.h      → Inherits Account, has interest rate
├── CurrentAccount.h      → Inherits Account, has overdraft limit
├── Bank.h                → Core manager, handles all logic + file I/O
└── data/                 → Auto-created folder for saved data
    ├── customers.txt
    └── accounts.txt
```

---

## ⚙️ How to Compile & Run

Make sure you have **g++** installed with C++17 support.

```bash
g++ -std=c++17 main.cpp -o bank
./bank          # Linux / Mac
bank.exe        # Windows
```

---

## 🖥️ Menu Options

```
==============================
    BANK MANAGEMENT SYSTEM
==============================
  1. Add New Customer
  2. Open Account
  3. Deposit Money
  4. Withdraw Money
  5. Transfer Money
  6. View Account Info
  7. View All Customers
  8. Apply Monthly Interest
  9. Save & Exit
==============================
```

---

## 💾 File Handling

All data is automatically saved to the `data/` folder when you exit:
- `data/customers.txt` — stores all customer records
- `data/accounts.txt` — stores all account records

Data is also loaded automatically every time the program starts so nothing is lost.

---

## 🗂️ Class Diagram

```
Person  (Abstract)
└── Customer

Account  (Abstract)
├── SavingsAccount
└── CurrentAccount

Bank
├── manages → vector<Customer*>
└── manages → vector<Account*>
```

---

## 🛠️ Built With

- **Language:** C++
- **Standard:** C++17
- **IDE:** Code::Blocks
- **Compiler:** MinGW (g++)

---

## 👨‍💻 Author

**Sougata Dolai**
- GitHub: [@ssougata-doolai](https://github.com/ssougata-doolai)

---

## 📄 License

This project is open source and available under the [MIT License](LICENSE).