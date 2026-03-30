#define _CRT_SECURE_NO_WARNINGS
#include "User.h"
#include <iostream>

User::User() : id(""), name(""), password(""), phone(""), userType(0) {}

User::User(string id, string name, string password, string phone, int type)
    : id(id), name(name), password(password), phone(phone), userType(type) {
}

User::~User() {}

void User::displayInfo() const {
    cout << "ID: " << id << endl;
    cout << "姓名: " << name << endl;
    cout << "联系方式: " << phone << endl;
}

string User::toFileString() const {
    return id + "," + name + "," + password + "," + phone + "," + to_string(userType);
}