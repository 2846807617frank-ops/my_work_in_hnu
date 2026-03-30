#define _CRT_SECURE_NO_WARNINGS
#include "Student.h"
#include <iostream>
#include <ctime>

Student::Student() : User() {
    userType = 0;
    hasRoom = false;
    hasConfirmed = false;
    currentBed = -1;
    checkOutRequest.status = -1;  // -1表示无申请
}

Student::Student(string id, string name, string password, string phone)
    : User(id, name, password, phone, 0) {
    hasRoom = false;
    hasConfirmed = false;
    currentBed = -1;
    checkOutRequest.status = -1;
}

void Student::assignRoom(string building, string room, int bed) {
    currentBuilding = building;
    currentRoom = room;
    currentBed = bed;
    hasRoom = true;
    hasConfirmed = false;

    // 添加入住记录
    CheckInRecord record;
    time_t now = time(0);
    
    
    char buffer[64];
    ctime_s(buffer, sizeof(buffer), &now);
    record.date = buffer;
    record.date = record.date.substr(0, record.date.length() - 1);  // 去掉换行
    record.buildingName = building;
    record.roomNumber = room;
    record.bedNumber = bed;
    record.isActive = true;
    checkInHistory.push_back(record);
}

void Student::confirmCheckIn() {
    if (hasRoom) {
        hasConfirmed = true;
        cout << "入住确认成功！" << endl;
    }
    else {
        cout << "您尚未被分配宿舍！" << endl;
    }
}

void Student::submitCheckOutRequest(string reason) {
    time_t now = time(0);
    char buffer[64];
    checkOutRequest.requestDate = ctime_s(buffer,sizeof(buffer), & now);
    checkOutRequest.requestDate = checkOutRequest.requestDate.substr(0, checkOutRequest.requestDate.length() - 1);
    checkOutRequest.reason = reason;
    checkOutRequest.status = 0;  // 待审核
    cout << "退宿申请已提交，请等待管理员审核。" << endl;
}

void Student::clearRoom() {
    // 更新历史记录
    if (!checkInHistory.empty()) {
        checkInHistory.back().isActive = false;
    }
    currentBuilding = "";
    currentRoom = "";
    currentBed = -1;
    hasRoom = false;
    hasConfirmed = false;
    checkOutRequest.status = -1;
}

void Student::displayInfo() const {
    cout << "\n========== 学生信息 ==========" << endl;
    User::displayInfo();
    if (hasRoom) {
        cout << "宿舍楼: " << currentBuilding << endl;
        cout << "房间号: " << currentRoom << endl;
        cout << "床位: " << currentBed << "号床" << endl;
        cout << "入住状态: " << (hasConfirmed ? "已确认" : "待确认") << endl;
    }
    else {
        cout << "宿舍状态: 未分配" << endl;
    }
    cout << "==============================\n" << endl;
}

string Student::toFileString() const {
    string result = User::toFileString();
    result += "," + currentBuilding + "," + currentRoom + "," + to_string(currentBed);
    result += "," + to_string(hasRoom) + "," + to_string(hasConfirmed);
    result += "," + to_string(checkOutRequest.status);
    if (checkOutRequest.status >= 0) {
        result += "," + checkOutRequest.requestDate + "," + checkOutRequest.reason;
    }
    return result;
}

void Student::setRoomInfo(string building, string room, int bed, bool confirmed) {
    currentBuilding = building;
    currentRoom = room;
    currentBed = bed;
    hasRoom = (bed >= 0);
    hasConfirmed = confirmed;
}

void Student::setCheckOutRequest(CheckOutRequest req) {
    checkOutRequest = req;
}

void Student::addCheckInRecord(CheckInRecord record) {
    checkInHistory.push_back(record);
}