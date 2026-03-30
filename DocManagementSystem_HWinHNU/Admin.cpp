#define _CRT_SECURE_NO_WARNINGS
#include "Admin.h"
#include <iostream>

Admin::Admin() : User(), department("宿舍管理中心") {
    userType = 1;
}

Admin::Admin(string id, string name, string password, string phone, string dept)
    : User(id, name, password, phone, 1), department(dept) {
}

void Admin::displayInfo() const {
    cout << "\n========== 管理员信息 ==========" << endl;
    User::displayInfo();
    cout << "部门: " << department << endl;
    cout << "================================\n" << endl;
}

string Admin::toFileString() const {
    return User::toFileString() + "," + department;
}