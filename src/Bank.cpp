#include "Bank.h"
#include <fstream>
#include <sstream>
using namespace std;

Bank::Bank(){}

void Bank::load(){
    ifstream uf("users.csv");
    string line;
    while(getline(uf,line)){
        if(line.empty()) continue;
        User u=User::from_csv(line);
        users[u.getId()]=u;
        nextUserId=max(nextUserId,u.getId()+1);
    }
    ifstream af("accounts.csv");
    while(getline(af,line)){
        if(line.empty()) continue;
        auto parts=split(line,',');
        int id=stoi(parts[0]);
        int owner=stoi(parts[1]);
        string type=parts[2];
        double bal=stod(parts[3]);
        if(type=="SAVINGS") accounts[id]=make_unique<SavingsAccount>(id,owner,bal);
        else accounts[id]=make_unique<CheckingAccount>(id,owner,bal);
        nextAccountId=max(nextAccountId,id+1);
    }
}

void Bank::save(){
    ofstream uf("users.csv");
    for(auto &p:users) uf<<p.second.to_csv()<<"\n";
    ofstream af("accounts.csv");
    for(auto &p:accounts) af<<p.second->to_csv()<<"\n";
}

int Bank::create_user(const string&name,const string&password){
    int id=nextUserId++;
    users[id]=User(id,name,password);
    save();
    return id;
}

int Bank::authenticate(const string&name,const string&pwd){
    for(auto &p:users){
        if(p.second.getName()==name && p.second.check_password(pwd))
            return p.second.getId();
    }
    throw runtime_error("Authentication failed");
}

int Bank::create_account(int ownerId,const string&type,double initialDeposit){
    int id=nextAccountId++;
    if(type=="SAVINGS") accounts[id]=make_unique<SavingsAccount>(id,ownerId,initialDeposit);
    else accounts[id]=make_unique<CheckingAccount>(id,ownerId,initialDeposit);
    users[ownerId].add_account(id);
    save();
    return id;
}

void Bank::deposit(int acc,double amt,const string&note){
    if(!accounts.count(acc)) throw runtime_error("Account not found");
    accounts[acc]->deposit(amt);
    append_transaction_file(Transaction(TxType::DEPOSIT,acc,acc,amt,note));
}

void Bank::withdraw(int acc,double amt,const string&note){
    if(!accounts.count(acc)) throw runtime_error("Account not found");
    accounts[acc]->withdraw(amt);
    append_transaction_file(Transaction(TxType::WITHDRAW,acc,acc,amt,note));
}

void Bank::transfer(int a1,int a2,double amt,const string&note){
    if(!accounts.count(a1) || !accounts.count(a2)) throw runtime_error("Account missing");
    accounts[a1]->withdraw(amt);
    accounts[a2]->deposit(amt);
    append_transaction_file(Transaction(TxType::TRANSFER,a1,a2,amt,note));
}

void Bank::print_user_summary(int uid){
    auto it=users.find(uid);
    if(it==users.end()){cout<<"User not found!\n";return;}
    auto &u=it->second;
    cout<<"\nUser: "<<u.getName()<<" (ID: "<<uid<<")\n";
    for(auto accId:u.getAccounts()){
        auto &acc=accounts[accId];
        cout<<" - ["<<acc->getType()<<"] Account #"<<accId<<": $"<<acc->getBalance()<<"\n";
    }
}
