#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
using namespace std;

class BankAccount {
private:
    int accountNumber;
    string name;
    double balance;

public:
    void createAccount() {
        cout << "Enter Account Number: ";
        cin >> accountNumber;

        cout << "Enter Customer Name (one word): ";
        cin >> name;

        cout << "Enter Initial Balance: ";
        cin >> balance;

        if (balance < 0) {
            cout << "Invalid Balance!\n";
            return;
        }

        ifstream check("accounts.txt");
        int acc;
        string customer;
        double amount;

        while (check >> acc >> customer >> amount) {
            if (acc == accountNumber) {
                cout << "Account Already Exists!\n";
                return;
            }
        }
        check.close();

        ofstream file("accounts.txt", ios::app);
        file << accountNumber << " "
             << name << " " << balance << endl;
        file.close();

        cout << "Account Created Successfully!\n";
    }

    bool loadAccount(int accNo) {
        ifstream file("accounts.txt");

        while (file >> accountNumber >> name >> balance) {
            if (accountNumber == accNo) {
                file.close();
                return true;
            }
        }

        file.close();
        return false;
    }

    void updateBalance(double newBalance) {
        ifstream file("accounts.txt");
        ofstream temp("temp.txt");

        int acc;
        string customer;
        double amount;

        while (file >> acc >> customer >> amount) {
            if (acc == accountNumber) {
                amount = newBalance;
            }

            temp << acc << " "
                 << customer << " "
                 << amount << endl;
        }

        file.close();
        temp.close();

        if (remove("accounts.txt") != 0 ||
            rename("temp.txt", "accounts.txt") != 0) {
            cout << "File Update Failed!\n";
            return;
        }

        balance = newBalance;
    }

    void deposit() {
        int accNo;
        double amount;

        cout << "Enter Account Number: ";
        cin >> accNo;

        if (!loadAccount(accNo)) {
            cout << "Account Not Found!\n";
            return;
        }

        cout << "Enter Deposit Amount: ";
        cin >> amount;

        if (amount <= 0) {
            cout << "Invalid Amount!\n";
            return;
        }

        updateBalance(balance + amount);
        cout << "Updated Balance: " << balance << endl;
    }

    void withdraw() {
        int accNo;
        double amount;

        cout << "Enter Account Number: ";
        cin >> accNo;

        if (!loadAccount(accNo)) {
            cout << "Account Not Found!\n";
            return;
        }

        cout << "Enter Withdrawal Amount: ";
        cin >> amount;

        if (amount <= 0 || amount > balance) {
            cout << "Invalid Amount or Insufficient Balance!\n";
            return;
        }

        updateBalance(balance - amount);
        cout << "Updated Balance: " << balance << endl;
    }

    void checkBalance() {
        int accNo;

        cout << "Enter Account Number: ";
        cin >> accNo;

        if (loadAccount(accNo)) {
            cout << "Account Number: " << accountNumber << endl;
            cout << "Customer Name: " << name << endl;
            cout << "Current Balance: " << balance << endl;
        } else {
            cout << "Account Not Found!\n";
        }
    }
};

int main() {
    BankAccount account;
    int choice;

    do {
        cout << "\n===== BANK MANAGEMENT SYSTEM =====\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Check Balance\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";

        cin >> choice;

        switch (choice) {
            case 1: account.createAccount(); break;
            case 2: account.deposit(); break;
            case 3: account.withdraw(); break;
            case 4: account.checkBalance(); break;
            case 5: cout << "Thank You!\n"; break;
            default: cout << "Invalid Choice!\n";
        }

    } while (choice != 5);

    return 0;
}