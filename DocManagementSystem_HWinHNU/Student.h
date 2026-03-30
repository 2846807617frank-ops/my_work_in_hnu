// Student.h
#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"
#include <vector>

// 入住记录结构
struct CheckInRecord {
    string date;           // 入住日期
    string buildingName;   // 宿舍楼
    string roomNumber;     // 房间号
    int bedNumber;         // 床位号
    bool isActive;         // 是否当前在住
};

// 退宿申请结构
struct CheckOutRequest {
    string requestDate;    // 申请日期
    string reason;         // 退宿原因
    int status;            // 状态：0-待审核，1-已批准，2-已拒绝
};

class Student : public User {
private:
    string currentBuilding;    // 当前宿舍楼
    string currentRoom;        // 当前房间号
    int currentBed;            // 当前床位
    bool hasRoom;              // 是否已分配宿舍
    bool hasConfirmed;         // 是否已确认入住
    vector<CheckInRecord> checkInHistory;      // 入住历史
    CheckOutRequest checkOutRequest;           // 退宿申请

public:
    Student();
    Student(string id, string name, string password, string phone);

    // Getter
    string getCurrentBuilding() const { return currentBuilding; }
    string getCurrentRoom() const { return currentRoom; }
    int getCurrentBed() const { return currentBed; }
    bool getHasRoom() const { return hasRoom; }
    bool getHasConfirmed() const { return hasConfirmed; }
    CheckOutRequest getCheckOutRequest() const { return checkOutRequest; }
    vector<CheckInRecord>& getCheckInHistory() { return checkInHistory; }

    // 功能方法
    void assignRoom(string building, string room, int bed);
    void confirmCheckIn();
    void submitCheckOutRequest(string reason);
    void clearRoom();  // 退宿后清空房间信息

    // 重写虚函数
    void displayInfo() const override;
    string toFileString() const override;

    // 从文件恢复数据
    void setRoomInfo(string building, string room, int bed, bool confirmed);
    void setCheckOutRequest(CheckOutRequest req);
    void addCheckInRecord(CheckInRecord record);
};

#endif
