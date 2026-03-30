// User.h
#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

class User {
protected:
    string id;          // 用户ID（学号/工号）
    string name;        // 姓名
    string password;    // 密码
    string phone;       // 联系方式
    int userType;       // 用户类型：0-学生，1-管理员

public:
    User();
    User(string id, string name, string password, string phone, int type);
    virtual ~User();

    // Getter方法
    string getId() const { return id; }
    string getName() const { return name; }
    string getPassword() const { return password; }
    string getPhone() const { return phone; }
    int getUserType() const { return userType; }

    // Setter方法
    void setPassword(string pwd) { password = pwd; }
    void setPhone(string ph) { phone = ph; }

    // 虚函数，用于多态
    virtual void displayInfo() const;
    virtual string toFileString() const;  // 转换为文件存储格式
};

#endif
