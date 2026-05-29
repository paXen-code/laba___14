#ifndef JOKECONTAINER_H
#define JOKECONTAINER_H

#include <memory>
#include <vector>
#include "Joke.h"

class JokeIterator;

class JokeContainerInterface {
public:
    virtual ~JokeContainerInterface() = default;
    virtual void add(unique_ptr<Joke> joke) = 0;
    virtual size_t size() const = 0;
    virtual unique_ptr<JokeIterator> createIterator() = 0;
};

class JokeContainer : public JokeContainerInterface {
private:
    vector<unique_ptr<Joke>> jokes;

public:
    JokeContainer() = default;
    JokeContainer(const JokeContainer& other);
    JokeContainer& operator=(const JokeContainer& other);

    void add(unique_ptr<Joke> joke) override;
    size_t size() const override;
    unique_ptr<JokeIterator> createIterator() override;
    Joke* get(size_t index) const;
};

#endif