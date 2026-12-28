# Banking Management System Using OOP in C++
**Devixo Solutions — C++ Programming Internship, Week 2 Assignment**

## Overview
A console-based C++ application demonstrating classes, objects, encapsulation, constructors, member functions, vectors, and input validation.

## Features
1. Create Savings or Current accounts with unique account numbers.
2. Deposit money.
3. Withdraw money with insufficient-balance protection.
4. Check account balance and details.
5. Search account by number.
6. View all registered accounts.
7. View transaction history with type, amount, and status.
8. Exit.

## Classes
- `BankAccount`: represents one account. Its data members are private; public methods perform deposits, withdrawals, and display account information.
- `BankSystem`: manages multiple `BankAccount` objects using a vector and coordinates the menu.
- `Transaction`: stores transaction type, amount, and status.

## Build in Visual Studio
1. Create a **Console App (C++)**.
2. Add `BankingManagementSystem.cpp` or replace the default source file with its contents.
3. Build the solution.
4. Run using `Ctrl + F5`.

## Suggested fictional test accounts
- 1001 — Ayesha Khan — Savings — initial deposit Rs. 5000
- 1002 — Ali Ahmed — Current — initial deposit Rs. 10000
- 1003 — Sara Noor — Savings — initial deposit Rs. 2500

Use fictional details only; do not enter real banking or customer information.

## Class diagram
```mermaid
classDiagram
    class BankAccount {
      -int accountNumber
      -string customerName
      -string accountType
      -string contactNumber
      -double balance
      -vector~Transaction~ history
      +deposit(amount) void
      +withdraw(amount) void
      +displayDetails() void
      +displayHistory() void
    }
    class BankSystem {
      -vector~BankAccount~ accounts
      +createAccount() void
      +depositMoney() void
      +withdrawMoney() void
      +checkBalance() void
      +searchAccount() void
      +displayAllAccounts() void
      +transactionHistory() void
      +run() void
    }
    class Transaction {
      +string type
      +double amount
      +string status
    }
    BankSystem "1" o-- "*" BankAccount : manages
    BankAccount "1" o-- "*" Transaction : records
```

## Test cases
| Test | Expected result |
|---|---|
| Create a unique account | Account created |
| Create duplicate account number | Rejected |
| Deposit positive amount | Balance increases |
| Deposit zero/negative amount | Rejected |
| Withdraw within balance | Balance decreases |
| Withdraw more than balance | Rejected; balance unchanged |
| Search existing account | Details displayed |
| Search unknown account | Account not found |
| View transaction history | Type, amount, and status shown |
| Enter letters at numeric prompt | Validation message; prompt repeats |

## Important limitation
Accounts and transaction history are stored in memory only and reset when the program closes. Persistent file storage is not specified as a required feature in the Week 2 assignment.

## Submission checklist
- [ ] C++ source code
- [ ] Screenshots of major operations
- [ ] Explanation of classes and objects
- [ ] Class diagram
- [ ] Test cases and results
