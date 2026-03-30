// FileManager.h
#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "Student.h"
#include "Admin.h"
#include "Building.h"
#include <vector>
#include <map>

class FileManager {
private:
    string userFile = "data\\users.txt";
    string buildingFile = "data\\buildings.txt";
    string roomFile = "data/rooms.txt";
    string recordFile = "data/records.txt";
    string repairFile ="data\\repairs.txt";

    // 字符串分割辅助函数
    vector<string> split(const string& str, char delimiter);

public:
    FileManager();

    // 确保数据文件夹存在
    void ensureDataFolder();

    // 用户相关
    bool saveUsers(const vector<Student*>& students, const vector<Admin*>& admins);
    bool loadUsers(vector<Student*>& students, vector<Admin*>& admins);

    // 宿舍相关
    bool saveBuildings(const map<string, Building>& buildings);
    bool loadBuildings(map<string, Building>& buildings);

    // 入住记录
    bool saveRecords(const vector<Student*>& students);
    bool loadRecords(vector<Student*>& students);
    bool saveRepairs(const vector<RepairRequest>& repairs);
    bool loadRepairs(vector<RepairRequest>& repairs, int& nextId);
};

#endif
