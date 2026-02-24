#ifndef BankAccount_H
#define BankAccount_H
#include <cstring>
#include <iostream>
using namespace std;

class BankAccount{
protected:
    int accountNumber;
    char* holderName;
    double balance;

public:
BankAccount();
BankAccount(int num, const char* name, double bal);
BankAccount(const BankAccount& other);
BankAccount& operator=(const BankAccount& other);

virtual ~BankAccount();

BankAccount& operator+=(double amount);
BankAccount& operator-=(double amount);

bool operator==(const BankAccount& other) const;
bool operator<(const BankAccount& other) const;
bool operator>(const BankAccount& other) const;

virtual bool withdraw(double amount);
void deposit(double amount);
virtual void display() const;

int getAccountNumber() const { return accountNumber; }
double getBalance() const { return balance; }
const char* getHolderName() const { return holderName; }

static void printAccount(const BankAccount& account);
static BankAccount createAccountFromInput();

};

#endif