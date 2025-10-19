#pragma once
#include <string>
#include <stdexcept>
#include <iomanip>
#include <sstream>
using namespace std;

class Account {
protected:
    int id;
    int ownerId;
    double balance;
public:
    Account(int i, int owner, double bal);
    virtual ~Account() {}
    int getId() const;
    int getOwnerId() const;
    double getBalance() const;
    void setBalance(double b);
    virtual string getType() const = 0;
    virtual void deposit(double amt);
    virtual void withdraw(double amt);
    virtual string to_csv() const;
};

class SavingsAccount : public Account {
    double interestRate;
public:
    SavingsAccount(int i, int owner, double bal, double rate = 0.01);
    string getType() const override;
    void apply_interest_monthly();
};

class CheckingAccount : public Account {
    double overdraftLimit;
public:
    CheckingAccount(int i, int owner, double bal, double overdraft = 0.0);
    string getType() const override;
    void withdraw(double amt) override;
    string to_csv() const override;
};
