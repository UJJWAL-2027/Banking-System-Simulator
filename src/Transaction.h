#pragma once
#include <string>
#include "utils.h"
using namespace std;

enum class TxType { DEPOSIT, WITHDRAW, TRANSFER };

struct Transaction {
    string id;
    TxType type;
    int fromAccount;
    int toAccount;
    double amount;
    string timestamp;
    string note;
    Transaction() {}
    Transaction(TxType t,int fromA,int toA,double amt,string n="");
    string to_csv() const;
};
void append_transaction_file(const Transaction &tx);
