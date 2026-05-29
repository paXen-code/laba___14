#include "IteratorDecorator.h"
#include "Anekdot.h"
#include "LifeStory.h"
#include "Podkol.h"

IteratorDecorator::IteratorDecorator(unique_ptr<JokeIterator> it) : iterator(move(it)) {}

// ========== FunnyLevelFilterIterator ==========
FunnyLevelFilterIterator::FunnyLevelFilterIterator(unique_ptr<JokeIterator> it, int minLevel)
    : IteratorDecorator(move(it)), minFunnyLevel(minLevel), nextJoke(nullptr) {
    findNext();
}

void FunnyLevelFilterIterator::findNext() {
    while (iterator->hasNext()) {
        Joke* candidate = iterator->next();
        if (candidate->calculateFunnyLevel() >= minFunnyLevel) {
            nextJoke = candidate;
            return;
        }
    }
    nextJoke = nullptr;
}

bool FunnyLevelFilterIterator::hasNext() const { return nextJoke != nullptr; }
Joke* FunnyLevelFilterIterator::next() { Joke* result = nextJoke; findNext(); return result; }
void FunnyLevelFilterIterator::reset() { iterator->reset(); findNext(); }
unique_ptr<JokeIterator> FunnyLevelFilterIterator::copy() const {
    return make_unique<FunnyLevelFilterIterator>(iterator->copy(), minFunnyLevel);
}

// ========== JokerNameFilterIterator ==========
JokerNameFilterIterator::JokerNameFilterIterator(unique_ptr<JokeIterator> it, const string& name)
    : IteratorDecorator(move(it)), targetName(name), nextJoke(nullptr) {
    findNext();
}

void JokerNameFilterIterator::findNext() {
    while (iterator->hasNext()) {
        Joke* candidate = iterator->next();
        if (candidate->getJokerName() == targetName) {
            nextJoke = candidate;
            return;
        }
    }
    nextJoke = nullptr;
}

bool JokerNameFilterIterator::hasNext() const { return nextJoke != nullptr; }
Joke* JokerNameFilterIterator::next() { Joke* result = nextJoke; findNext(); return result; }
void JokerNameFilterIterator::reset() { iterator->reset(); findNext(); }
unique_ptr<JokeIterator> JokerNameFilterIterator::copy() const {
    return make_unique<JokerNameFilterIterator>(iterator->copy(), targetName);
}

// ========== TypeFilterIterator ==========
TypeFilterIterator::TypeFilterIterator(unique_ptr<JokeIterator> it, const type_info& type)
    : IteratorDecorator(move(it)), targetType(type), nextJoke(nullptr) {
    findNext();
}

void TypeFilterIterator::findNext() {
    while (iterator->hasNext()) {
        Joke* candidate = iterator->next();
        if (typeid(*candidate) == targetType) {
            nextJoke = candidate;
            return;
        }
    }
    nextJoke = nullptr;
}

bool TypeFilterIterator::hasNext() const { return nextJoke != nullptr; }
Joke* TypeFilterIterator::next() { Joke* result = nextJoke; findNext(); return result; }
void TypeFilterIterator::reset() { iterator->reset(); findNext(); }
unique_ptr<JokeIterator> TypeFilterIterator::copy() const {
    return make_unique<TypeFilterIterator>(iterator->copy(), targetType);
}