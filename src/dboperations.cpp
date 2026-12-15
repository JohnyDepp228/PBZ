#include "dboperations.h"
#include "sqlite/sqlite3.h"


DBOperations::DBOperations()
{
    OpenDB();
    const char *sql = "CREATE TABLE IF NOT EXISTS SERM ("
                      "Name TEXT, "
                      "Staff TEXT,"
                      "Price INTEGER,"
                      "Number TEXT,"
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

int DBOperations::UpdateInDB(const std::string &name, const std::string &newStaff, int newPrice, const std::string &number) {
    if (name.empty() || newStaff.empty() || newPrice < 0) {
        throw std::string("Invalid data for update");
    }

    sqlite3_stmt *stmt = nullptr;
    std::string sql = "UPDATE SERM SET Staff = ?, Price = ?, Number = ? WHERE Name = ?;";

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        return -1;
    }

    sqlite3_bind_text(stmt, 1, newStaff.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, newPrice);
    sqlite3_bind_text(stmt, 4, name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, number.c_str(), -1, SQLITE_TRANSIENT);

    int step_res = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return (step_res == SQLITE_DONE) ? 0 : -1;
}

int DBOperations::AddToDB(const std::string &name, const std::string &staff, int price, const std::string &number) {
    if (name.empty() || staff.empty() || price < 0) {
        throw std::string("Invalid data sent to DB");
    }

    sqlite3_stmt *stmt = nullptr;


    sqlite3_exec(db, "BEGIN TRANSACTION;", nullptr, nullptr, nullptr);

    std::string sql = "INSERT INTO SERM (Name, Staff, Price,Number) VALUES (?, ?, ?,?);";

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        throw std::string("Can't prepare sql injection");
    }

   
    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, staff.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 3, price);
    sqlite3_bind_text(stmt, 4, number.c_str(), -1, SQLITE_TRANSIENT);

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

DBData DBOperations::ReadFormDB(const std::string &name) {
    if (name.empty()) {
        throw std::string("Invalid param read to DB");
    }

    sqlite3_stmt *stmt = nullptr;
    std::string sql = "SELECT Staff, Price, DataOfRent, Number FROM SERM WHERE Name = ?;";

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        throw std::string("Can't prepare sql statement");
    }

    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);
    int step_res = sqlite3_step(stmt);

    DBData data;
    if (step_res == SQLITE_ROW) {
        data.name = name;
        if (sqlite3_column_text(stmt, 0)) {
            data.staff = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        }
        data.price = sqlite3_column_int(stmt, 1);
        if (sqlite3_column_text(stmt, 2)) {
            data.dateOfRent = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        }
        if (sqlite3_column_text(stmt, 3)) {
            data.number = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        }
        sqlite3_finalize(stmt);
        return data;
    } else if (step_res == SQLITE_DONE) {
        sqlite3_finalize(stmt);
        return {};
    } else {
        sqlite3_finalize(stmt);
        throw std::string("Error while read");
    }
}

int DBOperations::DelFromDB(const std::string &name) {
    if (name.empty()) {
        throw std::string("Invalid data sent to DB");
    }

    sqlite3_stmt *stmt = nullptr;


    sqlite3_exec(db, "BEGIN TRANSACTION;", nullptr, nullptr, nullptr);

    std::string sql = "DELETE FROM SERM WHERE Name = ?;";

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        throw std::string("Can't prepare sql injection");
    }

   
    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);

    int step_res = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (step_res == SQLITE_DONE) {
        sqlite3_exec(db, "COMMIT;", nullptr, nullptr, nullptr);
        return 0; 
    } else {
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        throw std::string("Can't delete form db");
    }
}

std::vector<DBData> DBOperations::ReadAllFromDB() {
    std::vector<DBData> results;
    sqlite3_stmt *stmt = nullptr;
    std::string sql = "SELECT Name, Staff, Price, DataOfRent, Number FROM SERM;";

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        throw std::string("Can't prepare sql statement");
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        DBData data;
        if (sqlite3_column_text(stmt, 0)) {
            data.name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        }
        if (sqlite3_column_text(stmt, 1)) {
            data.staff = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        }
        data.price = sqlite3_column_int(stmt, 2);
        if (sqlite3_column_text(stmt, 3)) {
            data.dateOfRent = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        }
        if (sqlite3_column_text(stmt, 4)) {
            data.number = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
        }
        results.push_back(data);
    }

    sqlite3_finalize(stmt);
    return results;
}



