#ifndef SORTEDJOKECONTAINER_H
#define SORTEDJOKECONTAINER_H

#include <memory>
#include <vector>
#include "JokeContainer.h"

class SortedJokeContainer : public JokeContainerInterface {
private:
    vector<unique_ptr<Joke>> jokes;

public:
    SortedJokeContainer() = default;
    SortedJokeContainer(const SortedJokeContainer& other);
    SortedJokeContainer& operator=(const SortedJokeContainer& other);

    void add(unique_ptr<Joke> joke) override;
    size_t size() const override;
    unique_ptr<JokeIterator> createIterator() override;
    Joke* get(size_t index) const;
};

#endif