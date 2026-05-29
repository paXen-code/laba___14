#ifndef JOKECONTAINERINTERFACE_H
#define JOKECONTAINERINTERFACE_H

#include <memory>
#include "Joke.h"

class JokeIterator;

class JokeContainerInterface {
public:
    virtual ~JokeContainerInterface() = default;
    virtual void add(unique_ptr<Joke> joke) = 0;
    virtual size_t size() const = 0;
    virtual unique_ptr<JokeIterator> createIterator() = 0;
};

#endif