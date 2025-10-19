#pragma once
#include <string>
#include <vector>
#include <functional>
#include "utils.h"
using namespace std;

class User {
    int id;
    string name;
    size_t pwdHash;
    string salt;
    vector<int> accountIds;
public:
    User();
    User(int i, const string &n, const string &pwd);
    int getId() const;
    string getName() const;
    const vector<int>& getAccounts() const;
    bool check_password(const string &pwd) const;
    void add_account(int accId);
    string to_csv() const;
    static User from_csv(const string &line);
};
