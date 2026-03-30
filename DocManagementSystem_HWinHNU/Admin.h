// Admin.h
#ifndef ADMIN_H
#define ADMIN_H

#include "User.h"

class Admin : public User {
private:
    string department;  // 所属部门

public:
    Admin();
    Admin(string id, string name, string password, string phone, string dept = "宿舍管理中心");

    string getDepartment() const { return department; }
    void setDepartment(string dept) { department = dept; }

    void displayInfo() const override;
    string toFileString() const override;
};

#endif
