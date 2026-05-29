#include "SQLiteJokeIterator.h"
#include "Anekdot.h"
#include "LifeStory.h"
#include "Podkol.h"

SQLiteJokeIterator::SQLiteJokeIterator(sqlite3* database) 
    : db(database), stmt(nullptr), hasCurrent(false), finished(false) {
    const char* sql = "SELECT type, joker_name, score, relevance, charisma FROM jokes ORDER BY id;";
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
}

SQLiteJokeIterator::~SQLiteJokeIterator() {
    if (stmt) sqlite3_finalize(stmt);
}

bool SQLiteJokeIterator::hasNext() const {
    if (finished) return false;
    if (hasCurrent) return true;
    
    int result = sqlite3_step(stmt);
    if (result == SQLITE_ROW) {
        const_cast<SQLiteJokeIterator*>(this)->hasCurrent = true;
        return true;
    } else {
        const_cast<SQLiteJokeIterator*>(this)->finished = true;
        return false;
    }
}

Joke* SQLiteJokeIterator::next() {
    if (!hasNext()) return nullptr;
    
    string type = (const char*)sqlite3_column_text(stmt, 0);
    string name = (const char*)sqlite3_column_text(stmt, 1);
    int score = sqlite3_column_int(stmt, 2);
    int relevance = sqlite3_column_int(stmt, 3);
    int charisma = sqlite3_column_int(stmt, 4);
    
    hasCurrent = false;
    
    if (type == "Anekdot") {
        return new Anekdot(name, score, relevance, charisma, "from_db");
    } else if (type == "LifeStory") {
        return new LifeStory(name, score, relevance, charisma, false);
    } else {
        return new Podkol(name, score, relevance, charisma, "target", 5);
    }
}

void SQLiteJokeIterator::reset() {
    sqlite3_reset(stmt);
    hasCurrent = false;
    finished = false;
}

unique_ptr<JokeIterator> SQLiteJokeIterator::copy() const {
    return make_unique<SQLiteJokeIterator>(db);
}