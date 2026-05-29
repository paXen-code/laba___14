#include "SortedJokeContainer.h"
#include "JokeIterator.h"

class SortedJokeIteratorImpl : public JokeIterator {
private:
    const SortedJokeContainer& container;
    size_t currentIndex;

public:
    SortedJokeIteratorImpl(const SortedJokeContainer& cont) : container(cont), currentIndex(0) {}
    bool hasNext() const override { return currentIndex < container.size(); }
    Joke* next() override { return hasNext() ? container.get(currentIndex++) : nullptr; }
    void reset() override { currentIndex = 0; }
    unique_ptr<JokeIterator> copy() const override {
        return make_unique<SortedJokeIteratorImpl>(container);
    }
};

SortedJokeContainer::SortedJokeContainer(const SortedJokeContainer& other) {
    for (const auto& joke : other.jokes) {
        if (joke) jokes.push_back(joke->copy());
    }
}

SortedJokeContainer& SortedJokeContainer::operator=(const SortedJokeContainer& other) {
    if (this != &other) {
        jokes.clear();
        for (const auto& joke : other.jokes) {
            if (joke) jokes.push_back(joke->copy());
        }
    }
    return *this;
}

void SortedJokeContainer::add(unique_ptr<Joke> joke) {
    int newLevel = joke->calculateFunnyLevel();
    auto it = jokes.begin();
    while (it != jokes.end() && (*it)->calculateFunnyLevel() < newLevel) ++it;
    jokes.insert(it, move(joke));
}

size_t SortedJokeContainer::size() const { return jokes.size(); }

unique_ptr<JokeIterator> SortedJokeContainer::createIterator() {
    return make_unique<SortedJokeIteratorImpl>(*this);
}

Joke* SortedJokeContainer::get(size_t index) const {
    return (index < jokes.size()) ? jokes[index].get() : nullptr;
}