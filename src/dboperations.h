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
private:
    sqlite3 *db  = nullptr;
};

#endif