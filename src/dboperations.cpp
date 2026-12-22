#include "dboperations.h"
#include "sqlite/sqlite3.h"

namespace {


const char *SCHEMA = R"SQL(
CREATE TABLE IF NOT EXISTS Agent(id INTEGER PRIMARY KEY,
 label TEXT NOT NULL CHECK(trim(label)<>''));
CREATE TABLE IF NOT EXISTS Client(id INTEGER PRIMARY KEY,
 label TEXT NOT NULL CHECK(trim(label)<>''),
 phone TEXT UNIQUE CHECK(phone IS NULL OR length(phone)=13));
CREATE TABLE IF NOT EXISTS Category(id INTEGER PRIMARY KEY,
 label TEXT NOT NULL UNIQUE CHECK(trim(label)<>''));
CREATE TABLE IF NOT EXISTS Equipment(id INTEGER PRIMARY KEY,
 code TEXT NOT NULL UNIQUE CHECK(trim(code)<>''),
 title TEXT NOT NULL CHECK(trim(title)<>''),
 group_id INTEGER NOT NULL REFERENCES Category(id));
CREATE TABLE IF NOT EXISTS Rental(id INTEGER PRIMARY KEY,
 person_id INTEGER NOT NULL REFERENCES Client(id),
 agent_id INTEGER NOT NULL REFERENCES Agent(id),
 opened TEXT NOT NULL CHECK(date(opened,'+0 days') IS opened),
 closed TEXT CHECK(closed IS NULL OR
 (date(closed,'+0 days') IS closed AND closed>=opened)));
CREATE TABLE IF NOT EXISTS RentalLine(
 doc_id INTEGER NOT NULL REFERENCES Rental(id),
 item_id INTEGER NOT NULL REFERENCES Equipment(id),
 byn INTEGER NOT NULL CHECK(typeof(byn)='integer' AND byn>=0),
 PRIMARY KEY(doc_id,item_id));
CREATE TABLE IF NOT EXISTS History(id INTEGER PRIMARY KEY,
 doc_id INTEGER NOT NULL REFERENCES Rental(id),
 action TEXT NOT NULL CHECK(action IN ('OPEN','CLOSE')),
 stamp TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,
 UNIQUE(doc_id,action));
CREATE INDEX IF NOT EXISTS ix_period ON Rental(opened,agent_id);
CREATE INDEX IF NOT EXISTS ix_item ON RentalLine(item_id);
CREATE VIEW IF NOT EXISTS Journal AS
 SELECT e.id,p.label AS person,a.label AS agent,
 g.label AS grp,i.code,d.byn,e.opened,e.closed
 FROM Rental e JOIN Client p ON p.id=e.person_id
 JOIN Agent a ON a.id=e.agent_id
 JOIN RentalLine d ON d.doc_id=e.id
 JOIN Equipment i ON i.id=d.item_id JOIN Category g ON g.id=i.group_id;
CREATE TRIGGER IF NOT EXISTS reserve BEFORE INSERT ON RentalLine
 WHEN EXISTS(SELECT 1 FROM RentalLine d JOIN Rental e ON d.doc_id=e.id
 JOIN Rental n ON n.id=NEW.doc_id WHERE d.item_id=NEW.item_id
 AND (e.closed IS NULL OR e.closed>=n.opened))
 OR EXISTS(SELECT 1 FROM Rental WHERE id=NEW.doc_id AND closed IS NOT NULL)
 BEGIN SELECT RAISE(ABORT,'Ресурс занят или документ закрыт'); END;
CREATE TRIGGER IF NOT EXISTS log_open AFTER INSERT ON Rental
 BEGIN INSERT INTO History(doc_id,action) VALUES(NEW.id,'OPEN'); END;
CREATE TRIGGER IF NOT EXISTS log_close AFTER UPDATE OF closed ON Rental
 WHEN OLD.closed IS NULL AND NEW.closed IS NOT NULL
 BEGIN INSERT INTO History(doc_id,action) VALUES(NEW.id,'CLOSE'); END;
CREATE TRIGGER IF NOT EXISTS lock_doc BEFORE UPDATE ON Rental
 WHEN OLD.closed IS NOT NULL OR NEW.opened<>OLD.opened
 BEGIN SELECT RAISE(ABORT,'Изменение запрещено'); END;
CREATE TRIGGER IF NOT EXISTS lock_ref BEFORE UPDATE ON RentalLine
 WHEN NEW.doc_id<>OLD.doc_id OR NEW.item_id<>OLD.item_id
 OR EXISTS(SELECT 1 FROM Rental WHERE id=OLD.doc_id AND closed IS NOT NULL)
 BEGIN SELECT RAISE(ABORT,'Позиция защищена'); END;
CREATE TRIGGER IF NOT EXISTS keep_line BEFORE DELETE ON RentalLine
 WHEN EXISTS(SELECT 1 FROM Rental WHERE id=OLD.doc_id AND closed IS NOT NULL)
 BEGIN SELECT RAISE(ABORT,'Удаление позиции запрещено'); END;
)SQL";


const std::string CARD =
    "SELECT p.label, i.title, d.byn, h.stamp, i.code "
    "FROM Rental r JOIN Client p ON p.id = r.person_id "
    "JOIN RentalLine d ON d.doc_id = r.id "
    "JOIN Equipment i ON i.id = d.item_id "
    "JOIN History h ON h.doc_id = r.id AND h.action = 'OPEN' "
    "WHERE r.closed IS NULL";


const std::string OPEN_DOCS =
    "SELECT r.id FROM Rental r JOIN Client p ON p.id = r.person_id "
    "WHERE p.label = ?1 AND r.closed IS NULL";

std::string Text(sqlite3_stmt *stmt, int column) {
    const unsigned char *value = sqlite3_column_text(stmt, column);
    return value ? reinterpret_cast<const char*>(value) : "";
}

DBData ReadCard(sqlite3_stmt *stmt) {
    DBData data;
    data.name = Text(stmt, 0);
    data.staff = Text(stmt, 1);
    data.price = sqlite3_column_int(stmt, 2);
    data.dateOfRent = Text(stmt, 3);
    data.number = Text(stmt, 4);
    return data;
}

}

DBOperations::DBOperations(const std::string &path)
{
    OpenDB(path);
    if (!Exec("PRAGMA foreign_keys = ON;") || !Exec(SCHEMA)) {
        std::string errorMsg = sqlite3_errmsg(db);
        sqlite3_close(db);
        throw errorMsg;
    }
}

DBOperations::~DBOperations()
{
    sqlite3_close(db);
    db = nullptr;
}

void DBOperations::OpenDB(const std::string &path) {
    if (sqlite3_open(path.c_str(), &db) != SQLITE_OK) {
        throw std::string("Can't open db");
    }
}

bool DBOperations::Exec(const char *sql) {
    return sqlite3_exec(db, sql, nullptr, nullptr, nullptr) == SQLITE_OK;
}


bool DBOperations::Run(const char *sql, const std::vector<std::string> &params) {
    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return false;
    }
    for (size_t i = 0; i < params.size(); ++i) {
        sqlite3_bind_text(stmt, static_cast<int>(i) + 1, params[i].c_str(), -1, SQLITE_TRANSIENT);
    }
    bool ok = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);
    return ok;
}


long long DBOperations::FindId(const char *sql, const std::string &value) {
    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        throw std::string("Can't prepare sql statement");
    }
    sqlite3_bind_text(stmt, 1, value.c_str(), -1, SQLITE_TRANSIENT);
    long long id = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        id = sqlite3_column_int64(stmt, 0);
    }
    sqlite3_finalize(stmt);
    return id;
}


long long DBOperations::EquipmentId(const std::string &code, const std::string &title, bool allowRename) {
    long long id = FindId("SELECT id FROM Equipment WHERE code = ?;", code);
    if (id != 0) {
        if (allowRename) {
            return Run("UPDATE Equipment SET title = ?1 WHERE code = ?2;", {title, code}) ? id : 0;
        }
        long long match = FindId("SELECT id FROM Equipment WHERE code || char(31) || title = ?;",
                                 code + '\x1f' + title);
        return match == id ? id : 0;
    }
    if (!Exec("INSERT OR IGNORE INTO Category(label) VALUES('Без категории');")
        || !Run("INSERT INTO Equipment(code, title, group_id) "
                "SELECT ?1, ?2, id FROM Category WHERE label = 'Без категории';", {code, title})) {
        return 0;
    }
    return sqlite3_last_insert_rowid(db);
}

int DBOperations::AddToDB(const std::string &name, const std::string &staff, int price, const std::string &number) {
    if (name.empty() || staff.empty() || number.empty() || price < 0) {
        throw std::string("Invalid data sent to DB");
    }
    if (!Exec("BEGIN IMMEDIATE;")) {
        return -1;
    }

    bool ok = Exec("INSERT INTO Agent(label) SELECT 'Не назначен' "
                   "WHERE NOT EXISTS(SELECT 1 FROM Agent WHERE label = 'Не назначен');");

    long long client = FindId("SELECT id FROM Client WHERE label = ?;", name);
    if (ok && client == 0) {
        ok = Run("INSERT INTO Client(label) VALUES(?1);", {name});
        client = sqlite3_last_insert_rowid(db);
    }

    long long item = ok ? EquipmentId(number, staff, false) : 0;
    ok = item != 0
         && Run("INSERT INTO Rental(person_id, agent_id, opened) "
                "SELECT ?1, id, date('now') FROM Agent WHERE label = 'Не назначен' LIMIT 1;",
                {std::to_string(client)});
    if (ok) {
        long long doc = sqlite3_last_insert_rowid(db);
        
        ok = Run("INSERT INTO RentalLine VALUES(?1, ?2, CAST(?3 AS INTEGER));",
                 {std::to_string(doc), std::to_string(item), std::to_string(price)});
    }

    if (ok && Exec("COMMIT;")) {
        return 0;
    }
    Exec("ROLLBACK;");
    return -1;
}

int DBOperations::UpdateInDB(const std::string &name, const std::string &newStaff, int newPrice, const std::string &number) {
    if (name.empty() || newStaff.empty() || number.empty() || newPrice < 0) {
        throw std::string("Invalid data for update");
    }
    if (!Exec("BEGIN IMMEDIATE;")) {
        return -1;
    }

    
    long long lines = FindId(("SELECT count(*) FROM RentalLine WHERE doc_id IN (" + OPEN_DOCS + ");").c_str(), name);
    bool ok = lines == 1;
    if (ok) {
        long long doc = FindId(("SELECT doc_id FROM RentalLine WHERE doc_id IN (" + OPEN_DOCS + ");").c_str(), name);
        long long oldItem = FindId("SELECT item_id FROM RentalLine WHERE doc_id = ?;", std::to_string(doc));
        bool sameCode = FindId("SELECT id FROM Equipment WHERE code = ?;", number) == oldItem;
        long long item = EquipmentId(number, newStaff, sameCode);
        ok = item != 0;
        if (ok && sameCode) {
            ok = Run("UPDATE RentalLine SET byn = CAST(?1 AS INTEGER) WHERE doc_id = ?2;",
                     {std::to_string(newPrice), std::to_string(doc)});
        } else if (ok) {
           
            ok = Run("DELETE FROM RentalLine WHERE doc_id = ?1;", {std::to_string(doc)})
                 && Run("INSERT INTO RentalLine VALUES(?1, ?2, CAST(?3 AS INTEGER));",
                        {std::to_string(doc), std::to_string(item), std::to_string(newPrice)});
        }
    }

    if (ok && Exec("COMMIT;")) {
        return 0;
    }
    Exec("ROLLBACK;");
    return -1;
}

DBData DBOperations::ReadFormDB(const std::string &name) {
    if (name.empty()) {
        throw std::string("Invalid param read to DB");
    }

    sqlite3_stmt *stmt = nullptr;
    std::string sql = CARD + " AND p.label = ? ORDER BY r.id LIMIT 1;";

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        throw std::string("Can't prepare sql statement");
    }

    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);
    int step_res = sqlite3_step(stmt);

    DBData data{};
    if (step_res == SQLITE_ROW) {
        data = ReadCard(stmt);
    }
    sqlite3_finalize(stmt);
    if (step_res != SQLITE_ROW && step_res != SQLITE_DONE) {
        throw std::string("Error while read");
    }
    return data;
}


int DBOperations::DelFromDB(const std::string &name) {
    if (name.empty()) {
        throw std::string("Invalid data sent to DB");
    }
    if (!Exec("BEGIN IMMEDIATE;")) {
        throw std::string("Can't delete form db");
    }

    bool ok = Run(("DELETE FROM RentalLine WHERE doc_id IN (" + OPEN_DOCS + ");").c_str(), {name})
              && Run(("DELETE FROM History WHERE doc_id IN (" + OPEN_DOCS + ");").c_str(), {name})
              && Run(("DELETE FROM Rental WHERE id IN (" + OPEN_DOCS + ");").c_str(), {name})
              && Run("DELETE FROM Client WHERE label = ?1 AND NOT EXISTS"
                     "(SELECT 1 FROM Rental WHERE person_id = Client.id);", {name});

    if (ok && Exec("COMMIT;")) {
        return 0;
    }
    Exec("ROLLBACK;");
    throw std::string("Can't delete form db");
}

std::vector<DBData> DBOperations::ReadAllFromDB() {
    std::vector<DBData> results;
    sqlite3_stmt *stmt = nullptr;
    std::string sql = CARD + " ORDER BY r.id;";

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        throw std::string("Can't prepare sql statement");
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        results.push_back(ReadCard(stmt));
    }

    sqlite3_finalize(stmt);
    return results;
}
