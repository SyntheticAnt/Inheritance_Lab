#include <iostream>
#include <vector>
#include <memory>
#include "BankAccount.h"

using namespace std;

class CheckingAccount : public BankAccount {
private:
    double transactionFee;

public:
    CheckingAccount(int num, const char* name, double bal, double fee)
        : BankAccount(num, name, bal), transactionFee(fee) {}

    bool withdraw(double amount) override {
        double total = amount + transactionFee;
        if (balance >= total) {
            balance -= total;
            return true;
        }
        return false;
    }

    void display() const override {
        cout << "\n[Checking Account]\n";
        cout << "Account Number: " << accountNumber << endl;
        cout << "Holder Name: " << holderName << endl;
        cout << "Balance: $" << balance << endl;
        cout << "Transaction Fee: $" << transactionFee << endl;
    }
};

class SavingsAccount : public BankAccount {
private:
    double interestRate;

public:
    SavingsAccount(int num, const char* name, double bal, double rate)
        : BankAccount(num, name, bal), interestRate(rate) {}

    void calculateInterest() {
        balance += balance * interestRate;
    }

    void display() const override {
        cout << "\n[Savings Account]\n";
        cout << "Account Number: " << accountNumber << endl;
        cout << "Holder Name: " << holderName << endl;
        cout << "Balance: $" << balance << endl;
        cout << "Interest Rate: " << interestRate * 100 << "%" << endl;
    }
};

int main() {

    vector<unique_ptr<BankAccount>> accounts;

    int num;
    string name;
    double bal, fee, rate;

    cout << "Create Checking Account\n";
    cout << "Account Number: ";
    cin >> num;
    cin.ignore();

    cout << "Holder Name: ";
    getline(cin, name);

    cout << "Initial Balance: ";
    cin >> bal;

    cout << "Transaction Fee: ";
    cin >> fee;

    accounts.push_back(make_unique<CheckingAccount>(num, name.c_str(), bal, fee));

    cout << "\nCreate Savings Account\n";
    cout << "Account Number: ";
    cin >> num;
    cin.ignore();

    cout << "Holder Name: ";
    getline(cin, name);

    cout << "Initial Balance: ";
    cin >> bal;

    cout << "Interest Rate (0.05 for 5%): ";
    cin >> rate;

    accounts.push_back(make_unique<SavingsAccount>(num, name.c_str(), bal, rate));

    cout << "\n-- Polymorphism (demo) --\n";
    for (auto& acc : accounts) {
        BankAccount* ptr = acc.get();
        ptr->withdraw(10);
        ptr->display();
    }

    return 0;
}