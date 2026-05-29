#ifndef SQLITEJOKEITERATOR_H
#define SQLITEJOKEITERATOR_H

#include <sqlite3.h>
#include "JokeIterator.h"

class SQLiteJokeIterator : public JokeIterator {
private:
    sqlite3* db;
    sqlite3_stmt* stmt;
    mutable bool hasCurrent;
    mutable bool finished;

public:
    SQLiteJokeIterator(sqlite3* database);
    ~SQLiteJokeIterator();
    
    bool hasNext() const override;
    Joke* next() override;
    void reset() override;
    unique_ptr<JokeIterator> copy() const override;
};

#endif