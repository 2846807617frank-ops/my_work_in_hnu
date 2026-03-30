#define _CRT_SECURE_NO_WARNINGS
#include "Building.h"
#include <iostream>

Building::Building() : name(""), location(""), totalRooms(0) {}

Building::Building(string name, string location)
    : name(name), location(location), totalRooms(0) {
}

int Building::getAvailableRooms() const {
    int count = 0;
    for (const auto& pair : rooms) {
        if (pair.second.hasAvailableBed()) {
            count++;
        }
    }
    return count;
}

bool Building::addRoom(string roomNumber, int bedCount) {
    if (rooms.find(roomNumber) != rooms.end()) {
        cout << "房间 " << roomNumber << " 已存在！" << endl;
        return false;
    }
    rooms[roomNumber] = Room(roomNumber, name, bedCount);
    totalRooms++;
    cout << "房间 " << roomNumber << " 添加成功！" << endl;
    return true;
}

bool Building::removeRoom(string roomNumber) {
    auto it = rooms.find(roomNumber);
    if (it == rooms.end()) {
        cout << "房间 " << roomNumber << " 不存在！" << endl;
        return false;
    }

    // 检查是否有学生入住
    if (it->second.getOccupiedCount() > 0) {
        cout << "该房间内有学生入住，请先安排学生退宿！" << endl;
        return false;
    }

    rooms.erase(it);
    totalRooms--;
    cout << "房间 " << roomNumber << " 删除成功！" << endl;
    return true;
}

Room* Building::getRoom(string roomNumber) {
    auto it = rooms.find(roomNumber);
    if (it != rooms.end()) {
        return &(it->second);
    }
    return nullptr;
}

bool Building::hasRoom(string roomNumber) const {
    return rooms.find(roomNumber) != rooms.end();
}

void Building::displayInfo() const {
    cout << "\n========== 宿舍楼信息 ==========" << endl;
    cout << "名称: " << name << endl;
    cout << "位置: " << location << endl;
    cout << "总房间数: " << rooms.size() << endl;
    cout << "可用房间数: " << getAvailableRooms() << endl;
    cout << "================================\n" << endl;
}

void Building::displayAllRooms() const {
    cout << "\n===== " << name << " 房间列表 =====" << endl;
    for (const auto& pair : rooms) {
        pair.second.displayInfo();
    }
    cout << "================================\n" << endl;
}

string Building::toFileString() const {
    return name + "," + location;
}