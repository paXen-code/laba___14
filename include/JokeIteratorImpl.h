#ifndef JOKEITERATORIMPL_H
#define JOKEITERATORIMPL_H

#include "JokeIterator.h"
#include "JokeContainer.h"

class JokeIteratorImpl : public JokeIterator {
private:
    const JokeContainer& container;
    size_t currentIndex;

public:
    JokeIteratorImpl(const JokeContainer& cont);
    bool hasNext() const override;
    Joke* next() override;
    void reset() override;
    unique_ptr<JokeIterator> copy() const override;
};

#endif