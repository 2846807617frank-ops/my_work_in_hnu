#define _CRT_SECURE_NO_WARNINGS
#include "FileManager.h"
#include "Room.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <sys/stat.h>
#include <direct.h>   // 用于 _mkdir
#include <io.h>       // 用于 _access

#ifdef _WIN32
#include <direct.h>
#define MKDIR(path) _mkdir(path)
#else
#define MKDIR(path) mkdir(path, 0777)
#endif

FileManager::FileManager() {}

void FileManager::ensureDataFolder() {
    MKDIR("data");
}

vector<string> FileManager::split(const string& str, char delimiter) {
    vector<string> tokens;
    stringstream ss(str);
    string token;
    while (getline(ss, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

bool FileManager::saveUsers(const vector<Student*>& students, const vector<Admin*>& admins) {
    ensureDataFolder();
    ofstream file(userFile);
    if (!file.is_open()) {
        cerr << "无法打开用户文件进行写入！" << endl;
        return false;
    }

    // 保存学生
    for (const auto& s : students) {
        file << "STUDENT,";
        file << s->getId() << "," << s->getName() << "," << s->getPassword() << "," << s->getPhone() << ",";
        file << s->getCurrentBuilding() << "," << s->getCurrentRoom() << "," << s->getCurrentBed() << ",";
        file << s->getHasRoom() << "," << s->getHasConfirmed() << ",";
        file << s->getCheckOutRequest().status;
        if (s->getCheckOutRequest().status >= 0) {
            file << "," << s->getCheckOutRequest().requestDate << "," << s->getCheckOutRequest().reason;
        }
        file << endl;
    }

    // 保存管理员
    for (const auto& a : admins) {
        file << "ADMIN,";
        file << a->getId() << "," << a->getName() << "," << a->getPassword() << "," << a->getPhone() << ",";
        file << a->getDepartment() << endl;
    }

    file.close();
    return true;
}

bool FileManager::loadUsers(vector<Student*>& students, vector<Admin*>& admins) {
    ifstream file(userFile);
    if (!file.is_open()) {
        // 文件不存在，创建默认管理员
        Admin* defaultAdmin = new Admin("admin", "管理员", "admin123", "10000", "宿舍管理中心");
        admins.push_back(defaultAdmin);
        return true;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        vector<string> parts = split(line, ',');
        if (parts.empty()) continue;

        if (parts[0] == "STUDENT" && parts.size() >= 11) {
            Student* s = new Student(parts[1], parts[2], parts[3], parts[4]);
            int bed = stoi(parts[7]);
            bool hasRoom = (parts[8] == "1");
            bool confirmed = (parts[9] == "1");
            s->setRoomInfo(parts[5], parts[6], bed, confirmed);

            int checkoutStatus = stoi(parts[10]);
            if (checkoutStatus >= 0 && parts.size() >= 13) {
                CheckOutRequest req;
                req.status = checkoutStatus;
                req.requestDate = parts[11];
                req.reason = parts[12];
                s->setCheckOutRequest(req);
            }

            students.push_back(s);
        }
        else if (parts[0] == "ADMIN" && parts.size() >= 6) {
            Admin* a = new Admin(parts[1], parts[2], parts[3], parts[4], parts[5]);
            admins.push_back(a);
        }
    }

    // 如果没有管理员，创建默认管理员
    if (admins.empty()) {
        Admin* defaultAdmin = new Admin("admin", "管理员", "admin123", "10000", "宿舍管理中心");
        admins.push_back(defaultAdmin);
    }

    file.close();
    return true;
}

bool FileManager::saveBuildings(const map<string, Building>& buildings) {
    ensureDataFolder();

    // 保存宿舍楼信息
    ofstream bFile(buildingFile);
    if (!bFile.is_open()) {
        cerr << "无法打开宿舍楼文件进行写入！" << endl;
        return false;
    }

    for (const auto& pair : buildings) {
        bFile << pair.second.getName() << "," << pair.second.getLocation() << endl;
    }
    bFile.close();

    // 保存房间信息
    ofstream rFile(roomFile);
    if (!rFile.is_open()) {
        cerr << "无法打开房间文件进行写入！" << endl;
        return false;
    }

    for (const auto& bPair : buildings) {
        const Building& b = bPair.second;
        for (const auto& rPair : const_cast<Building&>(b).getRooms()) {
            const Room& r = rPair.second;
            rFile << b.getName() << "," << r.getRoomNumber() << "," << r.getTotalBeds() << "," << r.getStatus();
            rFile << "," << r.getMaintenanceNote();
            // 保存床位信息
            for (const auto& bed : const_cast<Room&>(r).getBeds()) {
                rFile << "|" << bed.bedNumber << "," << bed.isOccupied << "," << bed.studentId << "," << bed.studentName;
            }
            rFile << endl;
        }
    }
    rFile.close();

    return true;
}

bool FileManager::loadBuildings(map<string, Building>& buildings) {
    // 加载宿舍楼
    ifstream bFile(buildingFile);
    if (bFile.is_open()) {
        string line;
        while (getline(bFile, line)) {
            if (line.empty()) continue;
            vector<string> parts = split(line, ',');
            if (parts.size() >= 2) {
                buildings[parts[0]] = Building(parts[0], parts[1]);
            }
        }
        bFile.close();
    }

    // 加载房间
    ifstream rFile(roomFile);
    if (rFile.is_open()) {
        string line;
        while (getline(rFile, line)) {
            if (line.empty()) continue;

            // 分割房间信息和床位信息
            size_t pipePos = line.find('|');
            string roomInfo = (pipePos != string::npos) ? line.substr(0, pipePos) : line;
            string bedInfo = (pipePos != string::npos) ? line.substr(pipePos + 1) : "";

            vector<string> parts = split(roomInfo, ',');
            if (parts.size() >= 4) {
                string bName = parts[0];
                string rNum = parts[1];
                int beds = stoi(parts[2]);

                if (buildings.find(bName) != buildings.end()) {
                    buildings[bName].addRoom(rNum, beds);
                    Room* room = buildings[bName].getRoom(rNum);

                    if (room && !bedInfo.empty()) {
                        // 解析床位信息
                        vector<string> bedParts = split(bedInfo, '|');
                        for (const string& bp : bedParts) {
                            vector<string> bedData = split(bp, ',');
                            if (bedData.size() >= 4) {
                                int bedNum = stoi(bedData[0]);
                                bool occupied = (bedData[1] == "1");
                                if (occupied) {
                                    room->assignBed(bedNum, bedData[2], bedData[3]);
                                }
                            }
                        }
                    }

                    if (parts.size() >= 5 && !parts[4].empty()) {
                        room->setMaintenanceStatus(true, parts[4]);
                    }
                }
            }
        }
        rFile.close();
    }

    return true;
}

bool FileManager::saveRecords(const vector<Student*>& students) {
    ensureDataFolder();
    ofstream file(recordFile);
    if (!file.is_open()) {
        cerr << "无法打开记录文件进行写入！" << endl;
        return false;
    }

    for (const auto& s : students) {
        for (const auto& record : const_cast<Student*>(s)->getCheckInHistory()) {
            file << s->getId() << "," << record.date << "," << record.buildingName << ",";
            file << record.roomNumber << "," << record.bedNumber << "," << record.isActive << endl;
        }
    }

    file.close();
    return true;
}

bool FileManager::loadRecords(vector<Student*>& students) {
    ifstream file(recordFile);
    if (!file.is_open()) {
        return true;  // 文件不存在不算错误
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        vector<string> parts = split(line, ',');
        if (parts.size() >= 6) {
            string studentId = parts[0];

            // 查找对应学生
            for (auto& s : students) {
                if (s->getId() == studentId) {
                    CheckInRecord record;
                    record.date = parts[1];
                    record.buildingName = parts[2];
                    record.roomNumber = parts[3];
                    record.bedNumber = stoi(parts[4]);
                    record.isActive = (parts[5] == "1");
                    s->addCheckInRecord(record);
                    break;
                }
            }
        }
    }

    file.close();
    return true;
}
// ==================== 报修数据保存 ====================
bool FileManager::saveRepairs(const vector<RepairRequest>& repairs) {
    ensureDataFolder();
    ofstream file(repairFile);
    if (!file.is_open()) {
        cerr << "无法保存报修数据！" << endl;
        return false;
    }

    for (const auto& req : repairs) {
        file << req.id << "|"
            << req.studentId << "|"
            << req.studentName << "|"
            << req.buildingName << "|"
            << req.roomNumber << "|"
            << req.description << "|"
            << req.requestDate << "|"
            << req.handleDate << "|"
            << req.handleResult << "|"
            << req.status << endl;
    }

    file.close();
    return true;
}

// ==================== 报修数据加载 ====================
bool FileManager::loadRepairs(vector<RepairRequest>& repairs, int& nextId) {
    ifstream file(repairFile);
    if (!file.is_open()) {
        return true;  // 文件不存在不算错误
    }

    string line;
    int maxId = 0;

    while (getline(file, line)) {
        if (line.empty()) continue;

        vector<string> p = split(line, '|');
        if (p.size() >= 10) {
            RepairRequest req;
            req.id = stoi(p[0]);
            req.studentId = p[1];
            req.studentName = p[2];
            req.buildingName = p[3];
            req.roomNumber = p[4];
            req.description = p[5];
            req.requestDate = p[6];
            req.handleDate = p[7];
            req.handleResult = p[8];
            req.status = stoi(p[9]);

            repairs.push_back(req);

            if (req.id > maxId) {
                maxId = req.id;
            }
        }
    }

    nextId = maxId + 1;
    file.close();
    return true;
}