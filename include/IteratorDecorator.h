#ifndef ITERATORDECORATOR_H
#define ITERATORDECORATOR_H

#include <memory>
#include <typeinfo>
#include "JokeIterator.h"

class IteratorDecorator : public JokeIterator {
protected:
    unique_ptr<JokeIterator> iterator;

public:
    IteratorDecorator(unique_ptr<JokeIterator> it);
    virtual ~IteratorDecorator() = default;
};

class FunnyLevelFilterIterator : public IteratorDecorator {
private:
    int minFunnyLevel;
    Joke* nextJoke;
    void findNext();

public:
    FunnyLevelFilterIterator(unique_ptr<JokeIterator> it, int minLevel);
    bool hasNext() const override;
    Joke* next() override;
    void reset() override;
    unique_ptr<JokeIterator> copy() const override;
};

class JokerNameFilterIterator : public IteratorDecorator {
private:
    string targetName;
    Joke* nextJoke;
    void findNext();

public:
    JokerNameFilterIterator(unique_ptr<JokeIterator> it, const string& name);
    bool hasNext() const override;
    Joke* next() override;
    void reset() override;
    unique_ptr<JokeIterator> copy() const override;
};

class TypeFilterIterator : public IteratorDecorator {
private:
    const type_info& targetType;
    Joke* nextJoke;
    void findNext();

public:
    TypeFilterIterator(unique_ptr<JokeIterator> it, const type_info& type);
    bool hasNext() const override;
    Joke* next() override;
    void reset() override;
    unique_ptr<JokeIterator> copy() const override;
};

#endif