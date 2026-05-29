#include "JokeContainer.h"
#include "JokeIteratorImpl.h"

JokeContainer::JokeContainer(const JokeContainer& other) {
    for (const auto& joke : other.jokes) {
        if (joke) jokes.push_back(joke->copy());
    }
}

JokeContainer& JokeContainer::operator=(const JokeContainer& other) {
    if (this != &other) {
        jokes.clear();
        for (const auto& joke : other.jokes) {
            if (joke) jokes.push_back(joke->copy());
        }
    }
    return *this;
}

void JokeContainer::add(unique_ptr<Joke> joke) {
    jokes.push_back(move(joke));
}

size_t JokeContainer::size() const {
    return jokes.size();
}

unique_ptr<JokeIterator> JokeContainer::createIterator() {
    return make_unique<JokeIteratorImpl>(*this);
}

Joke* JokeContainer::get(size_t index) const {
    return (index < jokes.size()) ? jokes[index].get() : nullptr;
}