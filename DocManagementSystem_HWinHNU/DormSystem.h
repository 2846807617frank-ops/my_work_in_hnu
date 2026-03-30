// DormSystem.h
#ifndef DORMSYSTEM_H
#define DORMSYSTEM_H

#include "Student.h"
#include "Admin.h"
#include "Building.h"
#include "FileManager.h"
#include <vector>
#include <map>

class DormSystem {
private:
    vector<Student*> students;
    vector<Admin*> admins;
    map<string, Building> buildings;
    FileManager fileManager;

    User* currentUser;      // 当前登录用户
    bool isLoggedIn;
    vector<RepairRequest> repairRequests;  // 报修申请列表
    int nextRepairId;                       // 下一个报修单号

    // 私有辅助函数
    void clearScreen();
    void pause();
    Student* findStudent(string id);

public:
    DormSystem();
    ~DormSystem();

    // 初始化和保存
    void init();
    void saveAll();

    // 用户管理
    bool registerStudent();
    User* login();
    void logout();

    // 学生功能
    void studentMenu();
    void viewMyInfo();
    void confirmCheckIn();
    void submitCheckOut();
    void viewCheckOutStatus();
    // ===== 报修功能 =====
    void submitRepair();           // 学生提交报修
    void viewMyRepairs();          // 学生查看自己的报修
    void viewAllRepairs();         // 管理员查看所有报修
    void handleRepair();           // 管理员处理报修
    void viewRepairRecords();      // 查看维修记录（已完成的）

    // 管理员功能
    void adminMenu();
    void manageBuildings();
    void manageRooms();
    void assignDorm();
    void processCheckOut();
    void queryAllStudents();
    void queryAllBuildings();
    void queryRecords();
    
    
    void searchMenu();                              // 搜索菜单
    void searchByName(const string& keyword);       // 按姓名搜索
    void searchById(const string& prefix);          // 按学号前缀搜索
    void searchByBuilding(const string& keyword);   // 按宿舍楼搜索
    void searchByRoom(const string& roomNum);       // 按房间号搜索
    void advancedSearch();                          // 综合搜索
    bool containsIgnoreCase(const string& str, const string& keyword);
    bool startsWith(const string& str, const string& prefix);
    void displaySearchResult(const vector<Student*>& results);
    // 主菜单
    void mainMenu();
    void run();
};

#endif
