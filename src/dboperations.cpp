#include "dboperations.h"
#include "sqlite/sqlite3.h"

DBOperations::DBOperations()
{
    OpenDB();
    const char *sql = "CREATE TABLE IF NOT EXISTS SERM ("
                      "Name TEXT, "
                      "Staff TEXT,"
                      "Price INTEGER,"
                      "DataOfRent DATETIME DEFAULT CURRENT_TIMESTAMP"");";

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

int DBOperations::AddToDB(const std::string &name,const std::string &staff,int price) {
    if (name.empty() || staff.empty() || price < 0) {
        throw std::string("Invalid data sent to DB");
    }

    sqlite3_stmt *stmt = nullptr;


    sqlite3_exec(db, "BEGIN TRANSACTION;", nullptr, nullptr, nullptr);

    std::string sql = "INSERT INTO SERM (Name, Staff, Price) VALUES (?, ?, ?);";

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return -1; 
    }

   
    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, staff.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 3, price);

    int step_res = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (step_res == SQLITE_DONE) {
        sqlite3_exec(db, "COMMIT;", nullptr, nullptr, nullptr);
        return 0; 
    } else {
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return -1; 
    }
}



int DBOperations::ADDToDB(int data) {

    sqlite3_stmt *stmt = nullptr;


    sqlite3_exec(db, "BEGIN TRANSACTION;", nullptr, nullptr, nullptr);

    std::string sql = "INSERT INTO SERM (Price) VALUES (?);";

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return -1; 
    }

   
    sqlite3_bind_int(stmt, 1, data);

    int step_res = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (step_res == SQLITE_DONE) {
        sqlite3_exec(db, "COMMIT;", nullptr, nullptr, nullptr);
        return 0; 
    } else {
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return -1; 
    }
}

