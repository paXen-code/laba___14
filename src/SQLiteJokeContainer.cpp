#include "SQLiteJokeContainer.h"
#include "SQLiteJokeIterator.h"
#include "Anekdot.h"
#include "LifeStory.h"
#include "Podkol.h"
#include <iostream>
#include <sstream>

SQLiteJokeContainer::SQLiteJokeContainer(const string& path) : dbPath(path), db(nullptr) {
    sqlite3_open(dbPath.c_str(), &db);
    createTable();
    cout << "[SQLite] База данных открыта: " << dbPath << endl;
}

SQLiteJokeContainer::~SQLiteJokeContainer() {
    if (db) sqlite3_close(db);
    cout << "[SQLite] База данных закрыта" << endl;
}

void SQLiteJokeContainer::createTable() {
    const char* sql = R"(
        CREATE TABLE IF NOT EXISTS jokes (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            type TEXT NOT NULL,
            joker_name TEXT NOT NULL,
            score INTEGER,
            relevance INTEGER,
            charisma INTEGER,
            specific_fields TEXT
        );
    )";
    char* errMsg = nullptr;
    sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
    if (errMsg) {
        cout << "[SQLite] Ошибка создания таблицы: " << errMsg << endl;
        sqlite3_free(errMsg);
    } else {
        cout << "[SQLite] Таблица jokes создана/существует" << endl;
    }
}

string SQLiteJokeContainer::getTypeString(const Joke* joke) const {
    if (dynamic_cast<const Anekdot*>(joke)) return "Anekdot";
    if (dynamic_cast<const LifeStory*>(joke)) return "LifeStory";
    if (dynamic_cast<const Podkol*>(joke)) return "Podkol";
    return "Unknown";
}

string SQLiteJokeContainer::getSpecificFields(const Joke* joke) const {
    stringstream ss;
    if (auto a = dynamic_cast<const Anekdot*>(joke)) {
        ss << "name_anekdot:" << a->getJokerName();
    }
    return ss.str();
}

void SQLiteJokeContainer::add(unique_ptr<Joke> joke) {
    string typeStr = getTypeString(joke.get());
    string sql = "INSERT INTO jokes (type, joker_name, score, relevance, charisma, specific_fields) VALUES (?, ?, ?, ?, ?, ?);";
    
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, typeStr.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, joke->getJokerName().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 3, joke->getScore());
    sqlite3_bind_int(stmt, 4, joke->getRelevance());
    sqlite3_bind_int(stmt, 5, joke->getCharisma());
    sqlite3_bind_text(stmt, 6, getSpecificFields(joke.get()).c_str(), -1, SQLITE_STATIC);
    
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    cout << "[SQLite] Добавлена шутка типа " << typeStr << endl;
}

size_t SQLiteJokeContainer::size() const {
    const char* sql = "SELECT COUNT(*) FROM jokes;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_step(stmt);
    int count = sqlite3_column_int(stmt, 0);
    sqlite3_finalize(stmt);
    return count;
}

unique_ptr<JokeIterator> SQLiteJokeContainer::createIterator() {
    return make_unique<SQLiteJokeIterator>(db);
}