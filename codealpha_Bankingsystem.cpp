#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// Class to handle individual transactions
class Transaction {
public:
    string type;
    double amount;

    Transaction(string t, double a) : type(t), amount(a) {}

    void display() const {
        cout << left << setw(15) << type << ": $" << fixed << setprecision(2) << amount << endl;
    }
};

// Class to manage Bank Accounts
class Account {
private:
    int accountNumber;
    double balance;
    vector<Transaction> history;

public:
    Account(int accNum, double initialBalance) : accountNumber(accNum), balance(initialBalance) {
        if (initialBalance > 0) {
            history.push_back(Transaction("Initial Deposit", initialBalance));
        }
    }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            history.push_back(Transaction("Deposit", amount));
            cout << "Successfully deposited $" << amount << endl;
        }
    }

    bool withdraw(double amount) {
        if (amount > balance) {
            cout << "Insufficient funds!" << endl;
            return false;
        }
        balance -= amount;
        history.push_back(Transaction("Withdrawal", amount));
        cout << "Successfully withdrew $" << amount << endl;
        return true;
    }

    double getBalance() const { return balance; }
    int getAccNum() const { return accountNumber; }

    void displayHistory() const {
        cout << "\n--- Transaction History for Acc #" << accountNumber << " ---" << endl;
        if (history.empty()) cout << "No transactions yet." << endl;
        for (const auto& t : history) {
            t.display();
        }
        cout << "Current Balance: $" << balance << endl;
    }
};

// Class to manage Customer details
class Customer {
public:
    string name;
    Account* account;

    Customer(string n, int accNum, double initialBalance) {
        name = n;
        account = new Account(accNum, initialBalance);
    }

    ~Customer() {
        delete account; // Cleanup memory
    }

    void displayInfo() {
        cout << "\nCustomer: " << name << " | Account: #" << account->getAccNum() << endl;
        cout << "Balance: $" << fixed << setprecision(2) << account->getBalance() << endl;
    }
};

// Simple helper to find an account for transfers
Account* findAccount(vector<Customer*>& customers, int accNum) {
    for (auto c : customers) {
        if (c->account->getAccNum() == accNum) return c->account;
    }
    return nullptr;
}

int main() {
    vector<Customer*> bankDatabase;
    int choice;

    cout << "--- Welcome to Human-Logic Bank ---" << endl;

    while (true) {
        cout << "\n1. Create Account\n2. Deposit\n3. Withdraw\n4. Transfer\n5. View Statement\n6. Exit\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            string name;
            int accNum;
            double initial;
            cout << "Enter Name: "; cin.ignore(); getline(cin, name);
            cout << "Enter Acc Number: "; cin >> accNum;
            cout << "Initial Deposit: "; cin >> initial;
            bankDatabase.push_back(new Customer(name, accNum, initial));
            cout << "Account created successfully!" << endl;

        } else if (choice == 2) {
            int accNum; double amt;
            cout << "Acc Number: "; cin >> accNum;
            Account* acc = findAccount(bankDatabase, accNum);
            if (acc) { cout << "Amount: "; cin >> amt; acc->deposit(amt); }
            else cout << "Account not found!" << endl;

        } else if (choice == 3) {
            int accNum; double amt;
            cout << "Acc Number: "; cin >> accNum;
            Account* acc = findAccount(bankDatabase, accNum);
            if (acc) { cout << "Amount: "; cin >> amt; acc->withdraw(amt); }
            else cout << "Account not found!" << endl;

        } else if (choice == 4) {
            int from, to; double amt;
            cout << "Your Acc Number: "; cin >> from;
            cout << "Recipient Acc Number: "; cin >> to;
            Account* sender = findAccount(bankDatabase, from);
            Account* receiver = findAccount(bankDatabase, to);

            if (sender && receiver) {
                cout << "Amount to transfer: "; cin >> amt;
                if (sender->withdraw(amt)) {
                    receiver->deposit(amt);
                    cout << "Transfer Complete!" << endl;
                }
            } else cout << "One or both accounts not found!" << endl;

        } else if (choice == 5) {
            int accNum;
            cout << "Acc Number: "; cin >> accNum;
            Account* acc = findAccount(bankDatabase, accNum);
            if (acc) acc->displayHistory();
            else cout << "Account not found!" << endl;

        } else if (choice == 6) {
            break;
        }
    }

    // Cleanup
    for (auto c : bankDatabase) delete c;
    return 0;
}