#pragma once
#include <string>
#include <vector>
#include <sstream>
#include <chrono>
#include <ctime>
#include <functional>
using namespace std;

inline string now_timestamp() {
    auto t = chrono::system_clock::now();
    time_t tt = chrono::system_clock::to_time_t(t);
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&tt));
    return string(buf);
}

inline size_t simple_hash_with_salt(const string &s, const string &salt) {
    hash<string> h;
    return h(s + salt);
}

inline vector<string> split(const string &s, char delim) {
    vector<string> out;
    stringstream ss(s);
    string cur;
    while (getline(ss, cur, delim)) out.push_back(cur);
    return out;
}
