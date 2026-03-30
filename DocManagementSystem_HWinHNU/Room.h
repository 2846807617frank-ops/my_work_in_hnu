// Room.h
#ifndef ROOM_H
#define ROOM_H

#include <string>
#include <vector>
using namespace std;
struct RepairRequest {
    int id;                 // 报修单号
    string studentId;       // 报修学生学号
    string studentName;     // 报修学生姓名
    string buildingName;    // 宿舍楼
    string roomNumber;      // 房间号
    string description;     // 报修内容描述
    string requestDate;     // 申请时间
    string handleDate;      // 处理时间
    string handleResult;    // 处理结果
    int status;             // 状态：0-待处理，1-处理中，2-已完成
};
// 床位结构
struct Bed {
    int bedNumber;           // 床位号
    bool isOccupied;         // 是否被占用
    string studentId;        // 入住学生学号
    string studentName;      // 入住学生姓名
};

class Room {
private:
    string roomNumber;       // 房间号
    string buildingName;     // 所属宿舍楼
    int totalBeds;           // 总床位数
    vector<Bed> beds;        // 床位列表
    int status;              // 状态：0-空闲，1-部分占用，2-满员，3-维修中
    string maintenanceNote;  // 维修记录

public:
    Room();
    Room(string roomNum, string building, int bedCount);

    // Getter
    string getRoomNumber() const { return roomNumber; }
    string getBuildingName() const { return buildingName; }
    int getTotalBeds() const { return totalBeds; }
    int getStatus() const { return status; }
    int getOccupiedCount() const;
    int getAvailableCount() const;
    vector<Bed>& getBeds() { return beds; }
    string getMaintenanceNote() const { return maintenanceNote; }

    // 功能方法
    bool hasAvailableBed() const;
    int getFirstAvailableBed() const;
    bool assignBed(int bedNum, string studentId, string studentName);
    bool releaseBed(int bedNum);
    void setMaintenanceStatus(bool inMaintenance, string note = "");
    void updateStatus();

    void displayInfo() const;
    string toFileString() const;
};

#endif
