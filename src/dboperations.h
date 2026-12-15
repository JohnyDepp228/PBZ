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
    DBOperations();
    ~DBOperations();
    void OpenDB();

    int AddToDB(const std::string &name,const std::string &staff,int price,const std::string &number);

    DBData ReadFormDB(const std::string &name);

    int DelFromDB(const std::string &name);

    int UpdateInDB(const std::string &name, const std::string &newStaff, int newPrice,const std::string &number);

    std::vector<DBData> ReadAllFromDB();

private:
    sqlite3 *db  = nullptr;
};

#endif
