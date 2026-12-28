#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <sstream>
using namespace std;

struct Transaction {
    string type;
    double amount;
    string status;
};

class BankAccount {
private:
    int accountNumber;
    string customerName, accountType, contactNumber;
    double balance;
    vector<Transaction> history;

public:
    BankAccount(int no, const string& name, const string& type,
                const string& contact, double initialDeposit)
        : accountNumber(no), customerName(name), accountType(type),
          contactNumber(contact), balance(initialDeposit) {
        if (initialDeposit > 0)
            history.push_back({"Initial Deposit", initialDeposit, "SUCCESS"});
    }

    int getAccountNumber() const { return accountNumber; }
    double getBalance() const { return balance; }

    void deposit(double amount) {
        if (amount <= 0) {
            history.push_back({"Deposit", amount, "FAILED - Invalid amount"});
            cout << "Deposit rejected. Amount must be greater than zero.\n";
            return;
        }
        balance += amount;
        history.push_back({"Deposit", amount, "SUCCESS"});
        cout << "Deposit successful. New balance: Rs. "
             << fixed << setprecision(2) << balance << '\n';
    }

    void withdraw(double amount) {
        if (amount <= 0) {
            history.push_back({"Withdrawal", amount, "FAILED - Invalid amount"});
            cout << "Withdrawal rejected. Amount must be greater than zero.\n";
        } else if (amount > balance) {
            history.push_back({"Withdrawal", amount, "FAILED - Insufficient balance"});
            cout << "Withdrawal rejected. Insufficient balance.\n";
        } else {
            balance -= amount;
            history.push_back({"Withdrawal", amount, "SUCCESS"});
            cout << "Withdrawal successful. Remaining balance: Rs. "
                 << fixed << setprecision(2) << balance << '\n';
        }
    }

    void displaySummary() const {
        cout << left << setw(14) << accountNumber
             << setw(24) << customerName
             << setw(14) << accountType
             << fixed << setprecision(2) << balance << '\n';
    }

    void displayDetails() const {
        cout << "\nAccount Number : " << accountNumber
             << "\nCustomer Name  : " << customerName
             << "\nAccount Type   : " << accountType
             << "\nContact Number : " << contactNumber
             << "\nCurrent Balance: Rs. " << fixed << setprecision(2)
             << balance << '\n';
    }

    void displayHistory() const {
        cout << "\nTransaction History - Account " << accountNumber << '\n';
        if (history.empty()) {
            cout << "No transactions recorded.\n";
            return;
        }
        cout << left << setw(20) << "Transaction"
             << setw(15) << "Amount (Rs.)" << "Status\n";
        cout << string(72, '-') << '\n';
        for (const auto& t : history)
            cout << left << setw(20) << t.type << setw(15)
                 << fixed << setprecision(2) << t.amount << t.status << '\n';
    }
};

class BankSystem {
private:
    vector<BankAccount> accounts;

    int findAccount(int number) const {
        for (size_t i = 0; i < accounts.size(); ++i)
            if (accounts[i].getAccountNumber() == number)
                return static_cast<int>(i);
        return -1;
    }

    static string readText(const string& prompt) {
        string value;
        while (true) {
            cout << prompt;
            getline(cin, value);
            if (value.find_first_not_of(" \t") != string::npos)
                return value;
            cout << "Input cannot be empty. Try again.\n";
        }
    }

    static int readInt(const string& prompt) {
        string line;
        int value;
        while (true) {
            cout << prompt;
            getline(cin, line);
            stringstream ss(line);
            char extra;
            if ((ss >> value) && !(ss >> extra))
                return value;
            cout << "Invalid input. Enter a whole number.\n";
        }
    }

    static double readAmount(const string& prompt, bool allowZero = false) {
        string line;
        double value;
        while (true) {
            cout << prompt;
            getline(cin, line);
            stringstream ss(line);
            char extra;
            if ((ss >> value) && !(ss >> extra) && value >= 0 &&
                (allowZero || value > 0))
                return value;
            cout << (allowZero ? "Enter zero or a positive amount.\n"
                               : "Enter an amount greater than zero.\n");
        }
    }

public:
    void createAccount() {
        cout << "\n--- CREATE NEW ACCOUNT ---\n";
        int no = readInt("Account number: ");
        if (findAccount(no) != -1) {
            cout << "Account number already exists.\n";
            return;
        }
        string name = readText("Customer name: ");
        string type;
        while (true) {
            cout << "Account type (1. Savings, 2. Current): ";
            string choice;
            getline(cin, choice);
            if (choice == "1") { type = "Savings"; break; }
            if (choice == "2") { type = "Current"; break; }
            cout << "Choose 1 or 2.\n";
        }
        string contact = readText("Contact number: ");
        double opening = readAmount("Initial deposit (Rs.): ", true);
        accounts.emplace_back(no, name, type, contact, opening);
        cout << "Account created successfully.\n";
    }

    void depositMoney() {
        cout << "\n--- DEPOSIT MONEY ---\n";
        int no = readInt("Account number: ");
        int i = findAccount(no);
        if (i == -1) { cout << "Account not found.\n"; return; }
        accounts[i].deposit(readAmount("Deposit amount (Rs.): "));
    }

    void withdrawMoney() {
        cout << "\n--- WITHDRAW MONEY ---\n";
        int no = readInt("Account number: ");
        int i = findAccount(no);
        if (i == -1) { cout << "Account not found.\n"; return; }
        accounts[i].withdraw(readAmount("Withdrawal amount (Rs.): "));
    }

    void checkBalance() const {
        cout << "\n--- CHECK BALANCE ---\n";
        int no = readInt("Account number: ");
        int i = findAccount(no);
        if (i == -1) cout << "Account not found.\n";
        else accounts[i].displayDetails();
    }

    void searchAccount() const {
        cout << "\n--- SEARCH ACCOUNT ---\n";
        int no = readInt("Account number: ");
        int i = findAccount(no);
        if (i == -1) cout << "Account not found.\n";
        else { cout << "Account found.\n"; accounts[i].displayDetails(); }
    }

    void displayAllAccounts() const {
        cout << "\n--- ALL ACCOUNTS ---\n";
        if (accounts.empty()) { cout << "No accounts registered.\n"; return; }
        for (const auto& account : accounts) {
            cout << "Account number: " << account.getAccountNumber()
                 << " | Balance: Rs. " << fixed << setprecision(2)
                 << account.getBalance() << '\n';
        }
    }

    void transactionHistory() const {
        cout << "\n--- TRANSACTION HISTORY ---\n";
        int no = readInt("Account number: ");
        int i = findAccount(no);
        if (i == -1) cout << "Account not found.\n";
        else accounts[i].displayHistory();
    }

    void run() {
        int choice;
        do {
            cout << "\n====================================\n"
                 << "       BANKING MANAGEMENT SYSTEM\n"
                 << "====================================\n"
                 << "1. Create New Account\n"
                 << "2. Deposit Money\n"
                 << "3. Withdraw Money\n"
                 << "4. Check Account Balance\n"
                 << "5. Search Account\n"
                 << "6. View All Accounts\n"
                 << "7. View Transaction History\n"
                 << "8. Exit\n"
                 << "====================================\n";
            choice = readInt("Enter choice: ");
            switch (choice) {
            case 1: createAccount(); break;
            case 2: depositMoney(); break;
            case 3: withdrawMoney(); break;
            case 4: checkBalance(); break;
            case 5: searchAccount(); break;
            case 6: displayAllAccounts(); break;
            case 7: transactionHistory(); break;
            case 8: cout << "Thank you for using the system.\n"; break;
            default: cout << "Invalid choice. Select 1-8.\n";
            }
        } while (choice != 8);
    }
};

int main() {
    BankSystem bank;
    bank.run();
    return 0;
}
