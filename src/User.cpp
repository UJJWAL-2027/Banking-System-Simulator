#include "User.h"
#include "utils.h"
#include <sstream>
#include <stdexcept>
using namespace std;

User::User():id(-1),pwdHash(0){}
User::User(int i,const string &n,const string &pwd):id(i),name(n){
    salt=to_string(rand()%1000000)+"_SALT";
    pwdHash=simple_hash_with_salt(pwd,salt);
}
int User::getId() const{return id;}
string User::getName() const{return name;}
const vector<int>& User::getAccounts() const{return accountIds;}
bool User::check_password(const string &pwd) const{return simple_hash_with_salt(pwd,salt)==pwdHash;}
void User::add_account(int accId){accountIds.push_back(accId);}
string User::to_csv() const{
    ostringstream oss;
    oss<<id<<","<<name<<","<<pwdHash<<","<<salt<<",";
    for(size_t i=0;i<accountIds.size();++i){if(i)oss<<"|";oss<<accountIds[i];}
    return oss.str();
}
User User::from_csv(const string &line){
    auto parts=split(line,',');
    User u;
    if(parts.size()<4) throw runtime_error("Malformed user");
    u.id=stoi(parts[0]);
    u.name=parts[1];
    u.pwdHash=stoull(parts[2]);
    u.salt=parts[3];
    if(parts.size()>=5){
        auto accs=split(parts[4],'|');
        for(auto &a:accs) if(!a.empty()) u.accountIds.push_back(stoi(a));
    }
    return u;
}
