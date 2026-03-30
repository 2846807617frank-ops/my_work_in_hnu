// Building.h
#ifndef BUILDING_H
#define BUILDING_H

#include "Room.h"
#include <vector>
#include <map>

class Building {
private:
    string name;                     // 宿舍楼名称
    string location;                 // 位置
    int totalRooms;                  // 总房间数
    map<string, Room> rooms;         // 房间映射表（房间号 -> 房间对象）

public:
    Building();
    Building(string name, string location);

    // Getter
    string getName() const { return name; }
    string getLocation() const { return location; }
    int getTotalRooms() const { return rooms.size(); }
    int getAvailableRooms() const;
    map<string, Room>& getRooms() { return rooms; }

    // 功能方法
    bool addRoom(string roomNumber, int bedCount);
    bool removeRoom(string roomNumber);
    Room* getRoom(string roomNumber);
    bool hasRoom(string roomNumber) const;

    void displayInfo() const;
    void displayAllRooms() const;
    string toFileString() const;
};

#endif
