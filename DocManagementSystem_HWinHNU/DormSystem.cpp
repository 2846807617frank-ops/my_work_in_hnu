#define _CRT_SECURE_NO_WARNINGS
#include "DormSystem.h"
#include <iostream>
#include <limits>
#include <ctime> 
using namespace std;

DormSystem::DormSystem() {
    currentUser = nullptr;
    isLoggedIn = false;
    nextRepairId = 1;
}

DormSystem::~DormSystem() {
    saveAll();
    for (auto s : students) delete s;
    for (auto a : admins) delete a;
}

void DormSystem::clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void DormSystem::pause() {
    cout << "\n按回车键继续...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

Student* DormSystem::findStudent(string id) {
    for (auto s : students) {
        if (s->getId() == id) return s;
    }
    return nullptr;
}

void DormSystem::init() {
    fileManager.ensureDataFolder();
    fileManager.loadUsers(students, admins);
    fileManager.loadBuildings(buildings);
    fileManager.loadRecords(students);
    fileManager.loadRepairs(repairRequests, nextRepairId);
    cout << "系统初始化完成！" << endl;
    cout << "加载了 " << students.size() << " 名学生，" << admins.size() << " 名管理员。" << endl;
    cout << "加载了 " << buildings.size() << " 栋宿舍楼。" << endl;
    cout << "已加载 " << repairRequests.size() << " 条报修记录" << endl;
}

void DormSystem::saveAll() {
    fileManager.saveUsers(students, admins);
    fileManager.saveBuildings(buildings);
    fileManager.saveRecords(students);
    fileManager.saveRepairs(repairRequests);
}

bool DormSystem::registerStudent() {
    clearScreen();
    cout << "\n======== 学生注册 ========" << endl;

    string id, name, password, password2, phone;

    cout << "请输入学号: ";
    cin >> id;

    // 检查学号是否已存在
    if (findStudent(id) != nullptr) {
        cout << "该学号已被注册！" << endl;
        return false;
    }

    cout << "请输入姓名: ";
    cin >> name;

    cout << "请输入密码: ";
    cin >> password;

    cout << "请确认密码: ";
    cin >> password2;

    if (password != password2) {
        cout << "两次密码不一致！" << endl;
        return false;
    }

    cout << "请输入联系方式: ";
    cin >> phone;

    Student* newStudent = new Student(id, name, password, phone);
    students.push_back(newStudent);
    saveAll();

    cout << "\n注册成功！" << endl;
    return true;
}

User* DormSystem::login() {
    clearScreen();
    cout << "\n======== 用户登录 ========" << endl;

    string id, password;
    cout << "请输入用户名/学号: ";
    cin >> id;
    cout << "请输入密码: ";
    cin >> password;

    // 检查学生
    for (auto s : students) {
        if (s->getId() == id && s->getPassword() == password) {
            currentUser = s;
            isLoggedIn = true;
            cout << "\n登录成功！欢迎，" << s->getName() << "同学！" << endl;
            return s;
        }
    }

    // 检查管理员
    for (auto a : admins) {
        if (a->getId() == id && a->getPassword() == password) {
            currentUser = a;
            isLoggedIn = true;
            cout << "\n登录成功！欢迎，" << a->getName() << "管理员！" << endl;
            return a;
        }
    }

    cout << "\n用户名或密码错误！" << endl;
    return nullptr;
}

void DormSystem::logout() {
    currentUser = nullptr;
    isLoggedIn = false;
    cout << "已退出登录。" << endl;
}

// ==================== 学生功能 ====================

void DormSystem::studentMenu() {
    Student* student = dynamic_cast<Student*>(currentUser);
    if (!student) return;

    int choice;
    do {
        clearScreen();
        cout << "\n========== 学生菜单 ==========" << endl;
        cout << "当前用户: " << student->getName() << " (" << student->getId() << ")" << endl;
        cout << "==============================" << endl;
        cout << "1. 查看我的信息" << endl;
        cout << "2. 确认入住" << endl;
        cout << "3. 申请退宿" << endl;
        cout << "4. 查看退宿申请状态" << endl;
        cout << "5. 修改密码" << endl;
        cout << "6. 提交报修申请" << endl;   
        cout << "7. 查看我的报修" << endl;    
        cout << "0. 退出登录" << endl;
        cout << "==============================" << endl;
        cout << "请选择: ";
        cin >> choice;

        switch (choice) {
        case 1:
            viewMyInfo();
            pause();
            break;
        case 2:
            confirmCheckIn();
            pause();
            break;
        case 3:
            submitCheckOut();
            pause();
            break;
        case 4:
            viewCheckOutStatus();
            pause();
            break;
        case 5: {
            string oldPwd, newPwd;
            cout << "请输入原密码: ";
            cin >> oldPwd;
            if (oldPwd == student->getPassword()) {
                cout << "请输入新密码: ";
                cin >> newPwd;
                student->setPassword(newPwd);
                saveAll();
                cout << "密码修改成功！" << endl;
            }
            else {
                cout << "原密码错误！" << endl;
            }
            pause();
            break;
        }
        case 6:
            submitRepair();
            pause();
            break;
        case 7:
            viewMyRepairs();
            pause();
            break;
        case 0:
            logout();
            break;
        default:
            cout << "无效选择！" << endl;
        }
    } while (choice != 0 && isLoggedIn);
}

void DormSystem::viewMyInfo() {
    Student* student = dynamic_cast<Student*>(currentUser);
    if (student) {
        student->displayInfo();

        // 显示入住历史
        cout << "\n===== 入住历史 =====" << endl;
        auto& history = student->getCheckInHistory();
        if (history.empty()) {
            cout << "暂无入住记录。" << endl;
        }
        else {
            for (const auto& record : history) {
                cout << "日期: " << record.date << endl;
                cout << "宿舍: " << record.buildingName << " " << record.roomNumber << "号房 " << record.bedNumber << "号床" << endl;
                cout << "状态: " << (record.isActive ? "当前在住" : "已退宿") << endl;
                cout << "---" << endl;
            }
        }
    }
}

void DormSystem::confirmCheckIn() {
    Student* student = dynamic_cast<Student*>(currentUser);
    if (student) {
        if (!student->getHasRoom()) {
            cout << "您尚未被分配宿舍，无法确认入住。" << endl;
        }
        else if (student->getHasConfirmed()) {
            cout << "您已经确认过入住了。" << endl;
        }
        else {
            student->confirmCheckIn();
            saveAll();
        }
    }
}

void DormSystem::submitCheckOut() {
    Student* student = dynamic_cast<Student*>(currentUser);
    if (student) {
        if (!student->getHasRoom()) {
            cout << "您当前没有入住宿舍。" << endl;
            return;
        }

        if (student->getCheckOutRequest().status == 0) {
            cout << "您已有一个待审核的退宿申请。" << endl;
            return;
        }

        cin.ignore();
        string reason;
        cout << "请输入退宿原因: ";
        getline(cin, reason);

        student->submitCheckOutRequest(reason);
        saveAll();
    }
}

void DormSystem::viewCheckOutStatus() {
    Student* student = dynamic_cast<Student*>(currentUser);
    if (student) {
        CheckOutRequest req = student->getCheckOutRequest();
        if (req.status < 0) {
            cout << "您没有退宿申请。" << endl;
        }
        else {
            cout << "\n===== 退宿申请状态 =====" << endl;
            cout << "申请时间: " << req.requestDate << endl;
            cout << "申请原因: " << req.reason << endl;
            cout << "状态: ";
            switch (req.status) {
            case 0: cout << "待审核" << endl; break;
            case 1: cout << "已批准" << endl; break;
            case 2: cout << "已拒绝" << endl; break;
            }
        }
    }
}

// ==================== 管理员功能 ====================

void DormSystem::adminMenu() {
    Admin* admin = dynamic_cast<Admin*>(currentUser);
    if (!admin) return;

    int choice;
    do {
        clearScreen();
        cout << "\n========== 管理员菜单 ==========" << endl;
        cout << "当前用户: " << admin->getName() << endl;
        cout << "================================" << endl;
        cout << "1. 宿舍楼管理" << endl;
        cout << "2. 房间管理" << endl;
        cout << "3. 分配宿舍" << endl;
        cout << "4. 审核退宿申请" << endl;
        cout << "5. 查询所有学生" << endl;
        cout << "6. 查询所有宿舍" << endl;
        cout << "7. 查看报修申请" << endl;
        cout << "8. 处理报修" << endl;        
        cout << "9. 查看维修记录" << endl; 
        cout << "10.搜索功能" << endl;
        cout << "0. 退出登录" << endl;
        cout << "================================" << endl;
        cout << "请选择: ";
        cin >> choice;

        switch (choice) {
        case 1:
            manageBuildings();
            break;
        case 2:
            manageRooms();
            break;
        case 3:
            assignDorm();
            pause();
            break;
        case 4:
            processCheckOut();
            pause();
            break;
        case 5:
            queryAllStudents();
            pause();
            break;
        case 6:
            queryAllBuildings();
            pause();
            break;
        case 7:
            viewAllRepairs();
            pause();
            break;
        case 8:
            handleRepair();
            pause();
            break;
        case 9:
            viewRepairRecords();
            pause();
            break;
        case 10:
            searchMenu();
            break;
        case 0:
            logout();
            break;
        default:
            cout << "无效选择！" << endl;
        }
    } while (choice != 0 && isLoggedIn);
}

void DormSystem::manageBuildings() {
    int choice;
    do {
        clearScreen();
        cout << "\n===== 宿舍楼管理 =====" << endl;
        cout << "1. 添加宿舍楼" << endl;
        cout << "2. 删除宿舍楼" << endl;
        cout << "3. 查看所有宿舍楼" << endl;
        cout << "0. 返回" << endl;
        cout << "请选择: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            string name, location;
            cout << "请输入宿舍楼名称: ";
            cin >> name;
            cin.ignore();
            cout << "请输入宿舍楼位置: ";
            getline(cin, location);

            if (buildings.find(name) != buildings.end()) {
                cout << "该宿舍楼已存在！" << endl;
            }
            else {
                buildings[name] = Building(name, location);
                saveAll();
                cout << "宿舍楼 " << name << " 添加成功！" << endl;
            }
            pause();
            break;
        }
        case 2: {
            string name;
            cout << "请输入要删除的宿舍楼名称: ";
            cin >> name;

            auto it = buildings.find(name);
            if (it == buildings.end()) {
                cout << "宿舍楼不存在！" << endl;
            }
            else {
                // 检查是否有学生入住
                bool hasStudents = false;
                for (auto& rPair : it->second.getRooms()) {
                    if (rPair.second.getOccupiedCount() > 0) {
                        hasStudents = true;
                        break;
                    }
                }

                if (hasStudents) {
                    cout << "该宿舍楼内有学生入住，请先安排学生退宿！" << endl;
                }
                else {
                    buildings.erase(it);
                    saveAll();
                    cout << "宿舍楼 " << name << " 删除成功！" << endl;
                }
            }
            pause();
            break;
        }
        case 3:
            queryAllBuildings();
            pause();
            break;
        }
    } while (choice != 0);
}

void DormSystem::manageRooms() {
    int choice;
    do {
        clearScreen();
        cout << "\n===== 房间管理 =====" << endl;
        cout << "1. 添加房间" << endl;
        cout << "2. 删除房间" << endl;
        cout << "3. 设置房间维修状态" << endl;
        cout << "4. 查看房间详情" << endl;
        cout << "0. 返回" << endl;
        cout << "请选择: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            string bName, rNum;
            int beds;
            cout << "请输入宿舍楼名称: ";
            cin >> bName;

            if (buildings.find(bName) == buildings.end()) {
                cout << "宿舍楼不存在！" << endl;
            }
            else {
                cout << "请输入房间号: ";
                cin >> rNum;
                cout << "请输入床位数: ";
                cin >> beds;

                buildings[bName].addRoom(rNum, beds);
                saveAll();
            }
            pause();
            break;
        }
        case 2: {
            string bName, rNum;
            cout << "请输入宿舍楼名称: ";
            cin >> bName;

            if (buildings.find(bName) == buildings.end()) {
                cout << "宿舍楼不存在！" << endl;
            }
            else {
                cout << "请输入要删除的房间号: ";
                cin >> rNum;
                buildings[bName].removeRoom(rNum);
                saveAll();
            }
            pause();
            break;
        }
        case 3: {
            string bName, rNum;
            cout << "请输入宿舍楼名称: ";
            cin >> bName;
            cout << "请输入房间号: ";
            cin >> rNum;

            if (buildings.find(bName) != buildings.end()) {
                Room* room = buildings[bName].getRoom(rNum);
                if (room) {
                    int status;
                    cout << "1. 设为维修中  2. 取消维修状态" << endl;
                    cout << "请选择: ";
                    cin >> status;

                    if (status == 1) {
                        cin.ignore();
                        string note;
                        cout << "请输入维修说明: ";
                        getline(cin, note);
                        room->setMaintenanceStatus(true, note);
                        cout << "已设为维修状态。" << endl;
                    }
                    else {
                        room->setMaintenanceStatus(false);
                        cout << "已取消维修状态。" << endl;
                    }
                    saveAll();
                }
                else {
                    cout << "房间不存在！" << endl;
                }
            }
            else {
                cout << "宿舍楼不存在！" << endl;
            }
            pause();
            break;
        }
        case 4: {
            string bName, rNum;
            cout << "请输入宿舍楼名称: ";
            cin >> bName;
            cout << "请输入房间号: ";
            cin >> rNum;

            if (buildings.find(bName) != buildings.end()) {
                Room* room = buildings[bName].getRoom(rNum);
                if (room) {
                    room->displayInfo();
                }
                else {
                    cout << "房间不存在！" << endl;
                }
            }
            else {
                cout << "宿舍楼不存在！" << endl;
            }
            pause();
            break;
        }
        }
    } while (choice != 0);
}

void DormSystem::assignDorm() {
    clearScreen();
    cout << "\n===== 分配宿舍 =====" << endl;

    string studentId;
    cout << "请输入学生学号: ";
    cin >> studentId;

    Student* student = findStudent(studentId);
    if (!student) {
        cout << "学生不存在！" << endl;
        return;
    }

    if (student->getHasRoom()) {
        cout << "该学生已有宿舍: " << student->getCurrentBuilding() << " ";
        cout << student->getCurrentRoom() << "号房 " << student->getCurrentBed() << "号床" << endl;
        cout << "是否重新分配？(y/n): ";
        char c;
        cin >> c;
        if (c != 'y' && c != 'Y') return;

        // 释放原来的床位
        if (buildings.find(student->getCurrentBuilding()) != buildings.end()) {
            Room* oldRoom = buildings[student->getCurrentBuilding()].getRoom(student->getCurrentRoom());
            if (oldRoom) {
                oldRoom->releaseBed(student->getCurrentBed());
            }
        }
    }

    // 显示可用宿舍
    cout << "\n===== 可用宿舍列表 =====" << endl;
    for (auto& bPair : buildings) {
        cout << "\n" << bPair.first << " (" << bPair.second.getLocation() << "):" << endl;
        for (auto& rPair : bPair.second.getRooms()) {
            if (rPair.second.hasAvailableBed()) {
                cout << "  房间" << rPair.first << ": 空余" << rPair.second.getAvailableCount() << "个床位" << endl;
            }
        }
    }

    string bName, rNum;
    int bedNum;

    cout << "\n请输入宿舍楼名称: ";
    cin >> bName;

    if (buildings.find(bName) == buildings.end()) {
        cout << "宿舍楼不存在！" << endl;
        return;
    }

    cout << "请输入房间号: ";
    cin >> rNum;

    Room* room = buildings[bName].getRoom(rNum);
    if (!room) {
        cout << "房间不存在！" << endl;
        return;
    }

    if (!room->hasAvailableBed()) {
        cout << "该房间没有空余床位！" << endl;
        return;
    }

    cout << "请输入床位号 (1-" << room->getTotalBeds() << ", 输入0自动分配): ";
    cin >> bedNum;

    if (bedNum == 0) {
        bedNum = room->getFirstAvailableBed();
        cout << "自动分配床位: " << bedNum << "号床" << endl;
    }

    if (room->assignBed(bedNum, student->getId(), student->getName())) {
        student->assignRoom(bName, rNum, bedNum);
        saveAll();
        cout << "宿舍分配成功！" << endl;
        cout << student->getName() << " -> " << bName << " " << rNum << "号房 " << bedNum << "号床" << endl;
    }
}

void DormSystem::processCheckOut() {
    clearScreen();
    cout << "\n===== 审核退宿申请 =====" << endl;

    // 显示所有待审核的申请
    vector<Student*> pendingStudents;
    for (auto s : students) {
        if (s->getCheckOutRequest().status == 0) {
            pendingStudents.push_back(s);
        }
    }

    if (pendingStudents.empty()) {
        cout << "没有待审核的退宿申请。" << endl;
        return;
    }

    cout << "\n待审核申请列表:" << endl;
    for (size_t i = 0; i < pendingStudents.size(); i++) {
        Student* s = pendingStudents[i];
        cout << i + 1 << ". " << s->getName() << " (" << s->getId() << ")" << endl;
        cout << "   当前宿舍: " << s->getCurrentBuilding() << " " << s->getCurrentRoom() << "号房" << endl;
        cout << "   申请时间: " << s->getCheckOutRequest().requestDate << endl;
        cout << "   申请原因: " << s->getCheckOutRequest().reason << endl;
        cout << "---" << endl;
    }

    int index;
    cout << "\n请输入要处理的申请序号 (0取消): ";
    cin >> index;

    if (index <= 0 || index > (int)pendingStudents.size()) {
        return;
    }

    Student* student = pendingStudents[index - 1];

    cout << "1. 批准  2. 拒绝" << endl;
    cout << "请选择: ";
    int action;
    cin >> action;

    if (action == 1) {
        // 批准退宿
        // 释放床位
        if (buildings.find(student->getCurrentBuilding()) != buildings.end()) {
            Room* room = buildings[student->getCurrentBuilding()].getRoom(student->getCurrentRoom());
            if (room) {
                room->releaseBed(student->getCurrentBed());
            }
        }

        CheckOutRequest req = student->getCheckOutRequest();
        req.status = 1;
        student->setCheckOutRequest(req);
        student->clearRoom();

        saveAll();
        cout << "退宿申请已批准！" << endl;
    }
    else if (action == 2) {
        CheckOutRequest req = student->getCheckOutRequest();
        req.status = 2;
        student->setCheckOutRequest(req);
        saveAll();
        cout << "退宿申请已拒绝。" << endl;
    }
}

void DormSystem::queryAllStudents() {
    clearScreen();
    cout << "\n===== 所有学生信息 =====" << endl;

    if (students.empty()) {
        cout << "暂无学生信息。" << endl;
        return;
    }

    cout << left;
    cout << "学号\t\t姓名\t\t宿舍\t\t\t状态" << endl;
    cout << "------------------------------------------------------------" << endl;

    for (auto s : students) {
        cout << s->getId() << "\t\t" << s->getName() << "\t\t";
        if (s->getHasRoom()) {
            cout << s->getCurrentBuilding() << " " << s->getCurrentRoom() << "-" << s->getCurrentBed();
            cout << "\t\t" << (s->getHasConfirmed() ? "已确认" : "待确认");
        }
        else {
            cout << "未分配\t\t\t-";
        }
        cout << endl;
    }
}

void DormSystem::queryAllBuildings() {
    clearScreen();
    cout << "\n===== 所有宿舍信息 =====" << endl;

    if (buildings.empty()) {
        cout << "暂无宿舍信息。" << endl;
        return;
    }

    for (auto& bPair : buildings) {
        bPair.second.displayInfo();
        bPair.second.displayAllRooms();
    }
}

void DormSystem::queryRecords() {
    clearScreen();
    cout << "\n===== 入住记录查询 =====" << endl;

    cout << "1. 查询所有记录" << endl;
    cout << "2. 按学号查询" << endl;
    cout << "请选择: ";

    int choice;
    cin >> choice;

    if (choice == 1) {
        for (auto s : students) {
            auto& history = s->getCheckInHistory();
            if (!history.empty()) {
                cout << "\n学生: " << s->getName() << " (" << s->getId() << ")" << endl;
                for (const auto& record : history) {
                    cout << "  " << record.date << " | ";
                    cout << record.buildingName << " " << record.roomNumber << "-" << record.bedNumber;
                    cout << " | " << (record.isActive ? "在住" : "已退") << endl;
                }
            }
        }
    }
    else if (choice == 2) {
        string id;
        cout << "请输入学号: ";
        cin >> id;

        Student* s = findStudent(id);
        if (s) {
            cout << "\n学生: " << s->getName() << " (" << s->getId() << ")" << endl;
            auto& history = s->getCheckInHistory();
            if (history.empty()) {
                cout << "暂无入住记录。" << endl;
            }
            else {
                for (const auto& record : history) {
                    cout << "  " << record.date << " | ";
                    cout << record.buildingName << " " << record.roomNumber << "-" << record.bedNumber;
                    cout << " | " << (record.isActive ? "在住" : "已退") << endl;
                }
            }
        }
        else {
            cout << "学生不存在！" << endl;
        }
    }
}

// ==================== 主菜单 ====================

void DormSystem::mainMenu() {
    clearScreen();
    cout << "\n╔══════════════════════════════════╗" << endl;
    cout << "║      宿 舍 管 理 系 统           ║" << endl;
    cout << "╠══════════════════════════════════╣" << endl;
    cout << "║  1. 学生注册                     ║" << endl;
    cout << "║  2. 用户登录                     ║" << endl;
    cout << "║  0. 退出系统                     ║" << endl;
    cout << "╚══════════════════════════════════╝" << endl;
    cout << "请选择: ";
}


void DormSystem::run() {
    init();

    int choice;
    do {
        mainMenu();
        cin >> choice;

        switch (choice) {
        case 1:
            registerStudent();
            pause();
            break;
        case 2: {
            User* user = login();
            if (user) {
                pause();
                if (user->getUserType() == 0) {
                    studentMenu();
                }
                else {
                    adminMenu();
                }
            }
            else {
                pause();
            }
            break;
        }
        case 0:
            cout << "\n感谢使用，再见！" << endl;
            saveAll();
            break;
        default:
            cout << "无效选择！" << endl;
            pause();
        }
    } while (choice != 0);
}
// ==================== 报修功能实现 ====================

// 学生提交报修申请
void DormSystem::submitRepair() {
    clearScreen();
    cout << "\n===== 提交报修申请 =====" << endl;

    Student* student = dynamic_cast<Student*>(currentUser);
    if (!student) return;

    // 检查学生是否有宿舍
    if (!student->getHasRoom()) {
        cout << "您尚未入住宿舍，无法提交报修！" << endl;
        return;
    }

    RepairRequest request;
    request.id = nextRepairId++;
    request.studentId = student->getId();
    request.studentName = student->getName();
    request.buildingName = student->getCurrentBuilding();
    request.roomNumber = student->getCurrentRoom();
    request.status = 0;  // 待处理
    request.handleDate = "";
    request.handleResult = "";

    // 获取当前时间
    time_t now = time(0);
    char buffer[64];
    ctime_s(buffer, sizeof(buffer), &now);
    request.requestDate = buffer;
    if (!request.requestDate.empty() && request.requestDate.back() == '\n') {
        request.requestDate.pop_back();
    }

    // 输入报修内容
    cin.ignore();
    cout << "请输入报修内容描述：" << endl;
    cout << "（如：空调不制冷、水龙头漏水、灯泡坏了等）" << endl;
    cout << "> ";
    getline(cin, request.description);

    if (request.description.empty()) {
        cout << "报修内容不能为空！" << endl;
        return;
    }

    // 添加到列表
    repairRequests.push_back(request);
    saveAll();

    cout << "\n✓ 报修申请提交成功！" << endl;
    cout << "报修单号：" << request.id << endl;
    cout << "报修位置：" << request.buildingName << " " << request.roomNumber << "号房" << endl;
    cout << "报修内容：" << request.description << endl;
    cout << "请等待管理员处理。" << endl;
}

// 学生查看自己的报修申请
void DormSystem::viewMyRepairs() {
    clearScreen();
    cout << "\n===== 我的报修申请 =====" << endl;

    Student* student = dynamic_cast<Student*>(currentUser);
    if (!student) return;

    string statusStr[] = { "待处理", "处理中", "已完成" };
    bool found = false;

    for (const auto& req : repairRequests) {
        if (req.studentId == student->getId()) {
            found = true;
            cout << "────────────────────────────────" << endl;
            cout << "报修单号：" << req.id << endl;
            cout << "报修位置：" << req.buildingName << " " << req.roomNumber << "号房" << endl;
            cout << "报修内容：" << req.description << endl;
            cout << "申请时间：" << req.requestDate << endl;
            cout << "状态：" << statusStr[req.status];

            if (req.status == 1) {
                cout << " ⏳";
            }
            else if (req.status == 2) {
                cout << " ✓";
            }
            cout << endl;

            if (req.status == 2) {
                cout << "处理时间：" << req.handleDate << endl;
                cout << "处理结果：" << req.handleResult << endl;
            }
        }
    }

    if (!found) {
        cout << "您暂无报修申请记录。" << endl;
    }
    cout << "────────────────────────────────" << endl;
}

// 管理员查看所有报修申请
void DormSystem::viewAllRepairs() {
    clearScreen();
    cout << "\n===== 所有报修申请 =====" << endl;

    if (repairRequests.empty()) {
        cout << "暂无报修申请。" << endl;
        return;
    }

    string statusStr[] = { "待处理", "处理中", "已完成" };

    // 按状态分类显示
    cout << "\n【待处理】" << endl;
    for (const auto& req : repairRequests) {
        if (req.status == 0) {
            cout << "  单号" << req.id << " | "
                << req.buildingName << " " << req.roomNumber << " | "
                << req.studentName << " | "
                << req.description << endl;
        }
    }

    cout << "\n【处理中】" << endl;
    for (const auto& req : repairRequests) {
        if (req.status == 1) {
            cout << "  单号" << req.id << " | "
                << req.buildingName << " " << req.roomNumber << " | "
                << req.studentName << " | "
                << req.description << endl;
        }
    }

    cout << "\n【已完成】" << endl;
    for (const auto& req : repairRequests) {
        if (req.status == 2) {
            cout << "  单号" << req.id << " | "
                << req.buildingName << " " << req.roomNumber << " | "
                << req.description << " | "
                << req.handleResult << endl;
        }
    }
}

// 管理员处理报修
void DormSystem::handleRepair() {
    clearScreen();
    cout << "\n===== 处理报修申请 =====" << endl;

    // 显示待处理和处理中的申请
    vector<int> pendingIds;
    string statusStr[] = { "待处理", "处理中", "已完成" };

    cout << "\n可处理的报修申请：" << endl;
    cout << "────────────────────────────────────────" << endl;

    for (auto& req : repairRequests) {
        if (req.status < 2) {  // 待处理或处理中
            pendingIds.push_back(req.id);
            cout << "单号：" << req.id << " [" << statusStr[req.status] << "]" << endl;
            cout << "位置：" << req.buildingName << " " << req.roomNumber << "号房" << endl;
            cout << "报修人：" << req.studentName << "(" << req.studentId << ")" << endl;
            cout << "内容：" << req.description << endl;
            cout << "申请时间：" << req.requestDate << endl;
            cout << "────────────────────────────────────────" << endl;
        }
    }

    if (pendingIds.empty()) {
        cout << "暂无待处理的报修申请。" << endl;
        return;
    }

    // 选择要处理的报修单
    int id;
    cout << "\n请输入要处理的报修单号（0取消）：";
    cin >> id;

    if (id == 0) return;

    // 查找报修单
    RepairRequest* target = nullptr;
    for (auto& req : repairRequests) {
        if (req.id == id) {
            target = &req;
            break;
        }
    }

    if (!target) {
        cout << "未找到该报修单！" << endl;
        return;
    }

    if (target->status == 2) {
        cout << "该报修单已完成处理！" << endl;
        return;
    }

    // 选择操作
    cout << "\n请选择操作：" << endl;
    cout << "1. 标记为处理中" << endl;
    cout << "2. 标记为已完成" << endl;
    cout << "0. 取消" << endl;
    cout << "选择：";

    int choice;
    cin >> choice;

    if (choice == 1) {
        target->status = 1;
        saveAll();
        cout << "\n✓ 已标记为处理中！" << endl;
    }
    else if (choice == 2) {
        target->status = 2;

        // 获取处理时间
        time_t now = time(0);
        char buffer[64];
        ctime_s(buffer, sizeof(buffer), &now);
        target->handleDate = buffer;
        if (!target->handleDate.empty() && target->handleDate.back() == '\n') {
            target->handleDate.pop_back();
        }

        // 输入处理结果
        cin.ignore();
        cout << "请输入处理结果：";
        getline(cin, target->handleResult);

        if (target->handleResult.empty()) {
            target->handleResult = "已修复";
        }

        saveAll();
        cout << "\n✓ 报修单已完成处理！" << endl;
    }
}

// 查看维修记录（已完成的报修）
void DormSystem::viewRepairRecords() {
    clearScreen();
    cout << "\n===== 维修记录 =====" << endl;

    bool found = false;

    cout << "────────────────────────────────────────────────────────" << endl;
    cout << "单号\t位置\t\t报修内容\t\t处理结果\t处理时间" << endl;
    cout << "────────────────────────────────────────────────────────" << endl;

    for (const auto& req : repairRequests) {
        if (req.status == 2) {
            found = true;
            cout << req.id << "\t"
                << req.buildingName << " " << req.roomNumber << "\t"
                << req.description << "\t\t"
                << req.handleResult << "\t"
                << req.handleDate << endl;
        }
    }

    if (!found) {
        cout << "暂无维修记录。" << endl;
    }
    cout << "────────────────────────────────────────────────────────" << endl;
}
// ==================== 模糊搜索功能实现 ====================

// 辅助函数：不区分大小写的包含判断
bool DormSystem::containsIgnoreCase(const string& str, const string& keyword) {
    if (keyword.empty()) return true;
    if (str.empty()) return false;
    
    // 转换为小写后比较
    string strLower = str;
    string keyLower = keyword;
    
    for (char& c : strLower) {
        if (c >= 'A' && c <= 'Z') c = c - 'A' + 'a';
    }
    for (char& c : keyLower) {
        if (c >= 'A' && c <= 'Z') c = c - 'A' + 'a';
    }
    
    // 查找子串
    return strLower.find(keyLower) != string::npos;
}

// 辅助函数：前缀匹配判断
bool DormSystem::startsWith(const string& str, const string& prefix) {
    if (prefix.empty()) return true;
    if (str.length() < prefix.length()) return false;
    
    return str.substr(0, prefix.length()) == prefix;
}

// 辅助函数：显示搜索结果
void DormSystem::displaySearchResult(const vector<Student*>& results) {
    if (results.empty()) {
        cout << "\n未找到匹配的记录。" << endl;
        return;
    }
    
    cout << "\n找到 " << results.size() << " 条记录：" << endl;
    cout << "────────────────────────────────────────────────────────────────" << endl;
    cout << "学号\t\t姓名\t\t电话\t\t\t宿舍" << endl;
    cout << "────────────────────────────────────────────────────────────────" << endl;
    
    for (const auto& s : results) {
        cout << s->getId() << "\t\t" 
             << s->getName() << "\t\t" 
             << s->getPhone() << "\t\t";
        
        if (s->getHasRoom()) {
            cout << s->getCurrentBuilding() << " " 
                 << s->getCurrentRoom() << "-" 
                 << s->getCurrentBed();
        } else {
            cout << "未分配";
        }
        cout << endl;
    }
    cout << "────────────────────────────────────────────────────────────────" << endl;
}

// 搜索主菜单
void DormSystem::searchMenu() {
    int choice;
    do {
        clearScreen();
        cout << "\n╔══════════════════════════════╗" << endl;
        cout << "║        搜 索 功 能           ║" << endl;
        cout << "╠══════════════════════════════╣" << endl;
        cout << "║  1. 按姓名搜索               ║" << endl;
        cout << "║  2. 按学号搜索               ║" << endl;
        cout << "║  3. 按宿舍楼搜索             ║" << endl;
        cout << "║  4. 按房间号搜索             ║" << endl;
        cout << "║  5. 综合搜索                 ║" << endl;
        cout << "║  0. 返回上级菜单             ║" << endl;
        cout << "╚══════════════════════════════╝" << endl;
        cout << "请选择: ";
        cin >> choice;
        
        string keyword;
        
        switch (choice) {
        case 1:
            cout << "请输入姓名关键字: ";
            cin >> keyword;
            searchByName(keyword);
            pause();
            break;
        case 2:
            cout << "请输入学号或学号前缀: ";
            cin >> keyword;
            searchById(keyword);
            pause();
            break;
        case 3:
            cout << "请输入宿舍楼名称关键字: ";
            cin >> keyword;
            searchByBuilding(keyword);
            pause();
            break;
        case 4:
            cout << "请输入房间号: ";
            cin >> keyword;
            searchByRoom(keyword);
            pause();
            break;
        case 5:
            advancedSearch();
            pause();
            break;
        case 0:
            break;
        default:
            cout << "无效选择！" << endl;
        }
    } while (choice != 0);
}

// 按姓名模糊搜索
void DormSystem::searchByName(const string& keyword) {
    clearScreen();
    cout << "\n===== 按姓名搜索 =====" << endl;
    cout << "搜索关键字: \"" << keyword << "\"" << endl;
    
    vector<Student*> results;
    
    for (auto& s : students) {
        // 姓名包含关键字即匹配
        if (containsIgnoreCase(s->getName(), keyword)) {
            results.push_back(s);
        }
    }
    
    displaySearchResult(results);
}

// 按学号前缀搜索
void DormSystem::searchById(const string& prefix) {
    clearScreen();
    cout << "\n===== 按学号搜索 =====" << endl;
    cout << "搜索前缀: \"" << prefix << "\"" << endl;
    
    vector<Student*> results;
    
    for (auto& s : students) {
        // 学号以前缀开头，或完全匹配
        if (startsWith(s->getId(), prefix)) {
            results.push_back(s);
        }
    }
    
    displaySearchResult(results);
}

// 按宿舍楼搜索
void DormSystem::searchByBuilding(const string& keyword) {
    clearScreen();
    cout << "\n===== 按宿舍楼搜索 =====" << endl;
    cout << "搜索关键字: \"" << keyword << "\"" << endl;
    
    vector<Student*> results;
    
    for (auto& s : students) {
        if (s->getHasRoom()) {
            // 宿舍楼名称包含关键字
            if (containsIgnoreCase(s->getCurrentBuilding(), keyword)) {
                results.push_back(s);
            }
        }
    }
    
    displaySearchResult(results);
}

// 按房间号搜索
void DormSystem::searchByRoom(const string& roomNum) {
    clearScreen();
    cout << "\n===== 按房间号搜索 =====" << endl;
    cout << "搜索房间号: \"" << roomNum << "\"" << endl;
    
    vector<Student*> results;
    
    for (auto& s : students) {
        if (s->getHasRoom()) {
            // 房间号匹配（包含即可）
            if (containsIgnoreCase(s->getCurrentRoom(), roomNum)) {
                results.push_back(s);
            }
        }
    }
    
    displaySearchResult(results);
}

// 综合搜索（多条件）
void DormSystem::advancedSearch() {
    clearScreen();
    cout << "\n===== 综合搜索 =====" << endl;
    cout << "（留空表示不限制该条件）\n" << endl;
    
    cin.ignore();
    
    string nameKey, idPrefix, buildingKey, roomKey;
    
    cout << "姓名关键字: ";
    getline(cin, nameKey);
    
    cout << "学号前缀: ";
    getline(cin, idPrefix);
    
    cout << "宿舍楼关键字: ";
    getline(cin, buildingKey);
    
    cout << "房间号: ";
    getline(cin, roomKey);
    
    cout << "\n正在搜索..." << endl;
    
    vector<Student*> results;
    
    for (auto& s : students) {
        bool match = true;
        
        // 检查姓名条件
        if (!nameKey.empty()) {
            if (!containsIgnoreCase(s->getName(), nameKey)) {
                match = false;
            }
        }
        
        // 检查学号条件
        if (match && !idPrefix.empty()) {
            if (!startsWith(s->getId(), idPrefix)) {
                match = false;
            }
        }
        
        // 检查宿舍楼条件
        if (match && !buildingKey.empty()) {
            if (!s->getHasRoom() || !containsIgnoreCase(s->getCurrentBuilding(), buildingKey)) {
                match = false;
            }
        }
        
        // 检查房间号条件
        if (match && !roomKey.empty()) {
            if (!s->getHasRoom() || !containsIgnoreCase(s->getCurrentRoom(), roomKey)) {
                match = false;
            }
        }
        
        if (match) {
            results.push_back(s);
        }
    }
    
    // 显示搜索条件
    cout << "\n搜索条件：";
    if (!nameKey.empty()) cout << "姓名含\"" << nameKey << "\" ";
    if (!idPrefix.empty()) cout << "学号以\"" << idPrefix << "\"开头 ";
    if (!buildingKey.empty()) cout << "宿舍楼含\"" << buildingKey << "\" ";
    if (!roomKey.empty()) cout << "房间号含\"" << roomKey << "\" ";
    if (nameKey.empty() && idPrefix.empty() && buildingKey.empty() && roomKey.empty()) {
        cout << "（无限制，显示全部）";
    }
    cout << endl;
    
    displaySearchResult(results);
}
