#include "BankAccount.h"

BankAccount::BankAccount() {
    accountNumber = 0;
    balance = 0.0;
    holderName = new char[1];
    holderName[0] = '\0';
}

BankAccount::BankAccount(int num, const char* name, double bal) {
    accountNumber = num;
    balance = bal;
    holderName = new char[strlen(name) + 1];
    strcpy(holderName, name);
}

BankAccount::BankAccount(const BankAccount& other) {
    accountNumber = other.accountNumber;
    balance = other.balance;
    holderName = new char[strlen(other.holderName) + 1];
    strcpy(holderName, other.holderName);
}

BankAccount& BankAccount::operator=(const BankAccount& other) {
    if(this != &other) {
        delete[] holderName;

        accountNumber = other.accountNumber;
        balance = other.balance;
        holderName = new char[strlen(other.holderName) + 1];
        strcpy(holderName, other.holderName);
    }
    return *this;
}

BankAccount::~BankAccount() {
    delete[] holderName;
}

void BankAccount::deposit(double amount) {
    if(amount > 0) {
        balance += amount;
    }
}

bool BankAccount::withdraw(double amount) {
    if (amount <=0) return false;
    if (balance < amount) return false;
    balance -= amount;
    return true;
}

BankAccount& BankAccount::operator+=(double amount) {
    deposit(amount);
    return *this;
}

BankAccount& BankAccount::operator-=(double amount) {
    withdraw(amount); 
    return *this;
}

bool BankAccount::operator==(const BankAccount& other) const {
    return accountNumber == other.accountNumber;
}

bool BankAccount::operator<(const BankAccount& other) const {
    return balance < other.balance;
}

bool BankAccount::operator>(const BankAccount& other) const {
    return balance > other.balance;
}   

void BankAccount::display() const {
    cout << "Account Number: " << accountNumber << endl;
    cout << "Holder Name: " << holderName << endl;
    cout << "Balance: $" << balance << endl;
}

BankAccount BankAccount::createAccountFromInput() {
    int num;
    char name[100];
    double bal;

    cout << "Enter account number: ";
    cin >> num;
    cin.ignore(); 

    cout << "Enter holder name: ";
    cin.getline(name, 100);

    cout << "Enter initial balance: ";
    cin >> bal;

    return BankAccount(num, name, bal);
}