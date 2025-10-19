#pragma once
#include <unordered_map>
#include <memory>
#include <string>
#include <iostream>
#include "User.h"
#include "Account.h"
#include "Transaction.h"
using namespace std;

class Bank {
    unordered_map<int, User> users;
    unordered_map<int, unique_ptr<Account>> accounts;
    int nextUserId = 1;
    int nextAccountId = 1001;
public:
    Bank();
    void load();
    void save();
    int create_user(const string&name,const string&password);
    int authenticate(const string&name,const string&pwd);
    int create_account(int ownerId,const string&type,double initialDeposit=0.0);
    void deposit(int acc,double amt,const string&note="");
    void withdraw(int acc,double amt,const string&note="");
    void transfer(int a1,int a2,double amt,const string&note="");
    void print_user_summary(int uid);
};
