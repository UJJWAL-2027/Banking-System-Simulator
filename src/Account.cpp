#include "Account.h"
using namespace std;

Account::Account(int i, int owner, double bal) : id(i), ownerId(owner), balance(bal) {}
int Account::getId() const { return id; }
int Account::getOwnerId() const { return ownerId; }
double Account::getBalance() const { return balance; }
void Account::setBalance(double b) { balance = b; }
void Account::deposit(double amt) {
    if (amt <= 0) throw runtime_error("Deposit must be positive");
    balance += amt;
}
void Account::withdraw(double amt) {
    if (amt <= 0) throw runtime_error("Withdraw must be positive");
    if (amt > balance) throw runtime_error("Insufficient funds");
    balance -= amt;
}
string Account::to_csv() const {
    ostringstream oss;
    oss << id << "," << ownerId << "," << getType() << "," << fixed << setprecision(2) << balance;
    return oss.str();
}

SavingsAccount::SavingsAccount(int i, int owner, double bal, double rate) : Account(i, owner, bal), interestRate(rate) {}
string SavingsAccount::getType() const { return "SAVINGS"; }
void SavingsAccount::apply_interest_monthly() { balance += balance * (interestRate / 12.0); }

CheckingAccount::CheckingAccount(int i, int owner, double bal, double overdraft) : Account(i, owner, bal), overdraftLimit(overdraft) {}
string CheckingAccount::getType() const { return "CHECKING"; }
void CheckingAccount::withdraw(double amt) {
    if (amt <= 0) throw runtime_error("Withdraw must be positive");
    if (amt > balance + overdraftLimit) throw runtime_error("Overdraft limit exceeded");
    balance -= amt;
}
string CheckingAccount::to_csv() const {
    ostringstream oss;
    oss << id << "," << ownerId << "," << getType() << "," << fixed << setprecision(2) << balance << "," << overdraftLimit;
    return oss.str();
}
