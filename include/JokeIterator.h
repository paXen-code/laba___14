#ifndef JOKEITERATOR_H
#define JOKEITERATOR_H

#include <memory>
#include "Joke.h"

class JokeIterator {
public:
    virtual ~JokeIterator() = default;
    virtual bool hasNext() const = 0;
    virtual Joke* next() = 0;
    virtual void reset() = 0;
    virtual unique_ptr<JokeIterator> copy() const = 0;
};

#endif