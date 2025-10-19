#include "Transaction.h"
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <sstream>
using namespace std;

Transaction::Transaction(TxType t,int fromA,int toA,double amt,string n):type(t),fromAccount(fromA),toAccount(toA),amount(amt),note(n){
    timestamp=now_timestamp();
    ostringstream oss; oss<<timestamp<<"-"<<(rand()%100000);
    id=oss.str();
}
string Transaction::to_csv() const {
    string tstr=(type==TxType::DEPOSIT?"DEPOSIT":type==TxType::WITHDRAW?"WITHDRAW":"TRANSFER");
    ostringstream oss;
    oss<<id<<","<<tstr<<","<<fromAccount<<","<<toAccount<<","<<fixed<<setprecision(2)<<amount<<","<<timestamp<<","<<note;
    return oss.str();
}
void append_transaction_file(const Transaction &tx){
    ofstream ofs("transactions.log",ios::app);
    if(!ofs) throw runtime_error("Failed to open transactions.log");
    ofs<<tx.to_csv()<<"\n";
}
