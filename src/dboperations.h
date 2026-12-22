#ifndef DBOPERATIONS_H
#define DBOPERATIONS_H

#pragma once
extern "C" {
    #include "sqlite/sqlite3.h"
}
#include <string>
#include <vector>

struct DBData{
    std::string name;
    std::string staff;
    std::string number;
    int price;
    std::string dateOfRent;
};

class DBOperations
{
public:
    explicit DBOperations(const std::string &path = "../SERM.db");
    ~DBOperations();
    void OpenDB(const std::string &path);

    int AddToDB(const std::string &name,const std::string &staff,int price,const std::string &number);

    DBData ReadFormDB(const std::string &name);

    int DelFromDB(const std::string &name);

    int UpdateInDB(const std::string &name, const std::string &newStaff, int newPrice,const std::string &number);

    std::vector<DBData> ReadAllFromDB();

private:
    sqlite3 *db  = nullptr;

    bool Exec(const char *sql);
    long long FindId(const char *sql, const std::string &value);
    bool Run(const char *sql, const std::vector<std::string> &params);
    long long EquipmentId(const std::string &code, const std::string &title, bool allowRename);
};

#endif
