#include "dboperations.h"

DBOperations::DBOperations()
{
    OpenDB();
    const char *sql = "CREATE TABLE IF NOT EXISTS SERM ("
                      "Name TEXT NOT NULL, "
                      "Staff TEXT NOT NULL,"
                      "Price INTEGER NOT NULL,"
                      "DataOfRent DATETIME"");";

    char *error = nullptr;

    int res = sqlite3_exec(db,sql,nullptr,nullptr,&error);

    if(error){
        std::string errorMsg(error);
        sqlite3_free(error); 
        throw errorMsg;
    }
    else if(res != SQLITE_OK){
        throw std::string("Unknown error");
    }
}

DBOperations::~DBOperations()
{
    sqlite3_close(db);
    db = nullptr;
}
void DBOperations::OpenDB() {
    if(!(sqlite3_open("../SERM.db",&db) == SQLITE_OK)){
        throw std::string("Can't open db");
    }
}
