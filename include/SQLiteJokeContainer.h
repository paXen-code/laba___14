#ifndef SQLITEJOKECONTAINER_H
#define SQLITEJOKECONTAINER_H

#include <memory>
#include <sqlite3.h>
#include "JokeContainer.h"

class SQLiteJokeContainer : public JokeContainerInterface {
private:
    sqlite3* db;
    string dbPath;
    void createTable();
    string getTypeString(const Joke* joke) const;
    string getSpecificFields(const Joke* joke) const;

public:
    SQLiteJokeContainer(const string& path);
    ~SQLiteJokeContainer();
    
    void add(unique_ptr<Joke> joke) override;
    size_t size() const override;
    unique_ptr<JokeIterator> createIterator() override;
    
    sqlite3* getDB() const { return db; }
};

#endif