#include <iostream>
#include "Bank.h"
using namespace std;

int main(){
    Bank bank;
    bank.load();
    cout << "Welcome to the Banking System Simulator!\n";
    try {
        int uid = bank.create_user("demo", "pass");
        int acc = bank.create_account(uid, "SAVINGS", 1000);
        bank.deposit(acc, 500, "Initial deposit");
        bank.withdraw(acc, 200, "ATM withdrawal");
        bank.print_user_summary(uid);
        bank.save();
    } catch (const exception &e) {
        cerr << "Error: " << e.what() << endl;
    }
    return 0;
}
