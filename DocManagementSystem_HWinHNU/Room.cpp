#define _CRT_SECURE_NO_WARNINGS
#include "Room.h"
#include <iostream>

Room::Room() : roomNumber(""), buildingName(""), totalBeds(0), status(0) {}

Room::Room(string roomNum, string building, int bedCount)
    : roomNumber(roomNum), buildingName(building), totalBeds(bedCount), status(0) {
    // 初始化床位
    for (int i = 1; i <= bedCount; i++) {
        Bed bed;
        bed.bedNumber = i;
        bed.isOccupied = false;
        bed.studentId = "";
        bed.studentName = "";
        beds.push_back(bed);
    }
}

int Room::getOccupiedCount() const {
    int count = 0;
    for (const auto& bed : beds) {
        if (bed.isOccupied) count++;
    }
    return count;
}

int Room::getAvailableCount() const {
    return totalBeds - getOccupiedCount();
}

bool Room::hasAvailableBed() const {
    if (status == 3) return false;  // 维修中
    return getAvailableCount() > 0;
}

int Room::getFirstAvailableBed() const {
    for (const auto& bed : beds) {
        if (!bed.isOccupied) {
            return bed.bedNumber;
        }
    }
    return -1;
}

bool Room::assignBed(int bedNum, string studentId, string studentName) {
    if (bedNum < 1 || bedNum > totalBeds) {
        cout << "床位号无效！" << endl;
        return false;
    }
    if (beds[bedNum - 1].isOccupied) {
        cout << "该床位已被占用！" << endl;
        return false;
    }
    if (status == 3) {
        cout << "该房间正在维修中！" << endl;
        return false;
    }

    beds[bedNum - 1].isOccupied = true;
    beds[bedNum - 1].studentId = studentId;
    beds[bedNum - 1].studentName = studentName;
    updateStatus();
    return true;
}

bool Room::releaseBed(int bedNum) {
    if (bedNum < 1 || bedNum > totalBeds) {
        return false;
    }
    beds[bedNum - 1].isOccupied = false;
    beds[bedNum - 1].studentId = "";
    beds[bedNum - 1].studentName = "";
    updateStatus();
    return true;
}

void Room::setMaintenanceStatus(bool inMaintenance, string note) {
    if (inMaintenance) {
        status = 3;
        maintenanceNote = note;
    }
    else {
        updateStatus();
        maintenanceNote = "";
    }
}

void Room::updateStatus() {
    if (status == 3) return;  // 维修中不更新

    int occupied = getOccupiedCount();
    if (occupied == 0) {
        status = 0;  // 空闲
    }
    else if (occupied < totalBeds) {
        status = 1;  // 部分占用
    }
    else {
        status = 2;  // 满员
    }
}

void Room::displayInfo() const {
    string statusStr;
    switch (status) {
    case 0: statusStr = "空闲"; break;
    case 1: statusStr = "部分占用"; break;
    case 2: statusStr = "满员"; break;
    case 3: statusStr = "维修中"; break;
    }

    cout << "房间号: " << roomNumber << " | ";
    cout << "床位: " << getOccupiedCount() << "/" << totalBeds << " | ";
    cout << "状态: " << statusStr << endl;

    for (const auto& bed : beds) {
        cout << "  床位" << bed.bedNumber << ": ";
        if (bed.isOccupied) {
            cout << bed.studentName << "(" << bed.studentId << ")";
        }
        else {
            cout << "空";
        }
        cout << endl;
    }
}

string Room::toFileString() const {
    string result = buildingName + "," + roomNumber + "," + to_string(totalBeds) + "," + to_string(status);
    result += "," + maintenanceNote;
    // 添加床位信息
    for (const auto& bed : beds) {
        result += "|" + to_string(bed.bedNumber) + "," + to_string(bed.isOccupied);
        result += "," + bed.studentId + "," + bed.studentName;
    }
    return result;
}