#ifndef DBOPERATIONS_H
#define DBOPERATIONS_H

#pragma once
#include "sqlite/sqlite3.h"
#include <string>

class DBOperations
{
public:
    DBOperations();
    ~DBOperations();
    void OpenDB();

    int AddToDB(const std::string &name,const std::string &staff,int price);
    int ADDToDB(int data);
private:
    sqlite3 *db  = nullptr;
};

#endif