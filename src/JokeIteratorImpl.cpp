#include "JokeIteratorImpl.h"

JokeIteratorImpl::JokeIteratorImpl(const JokeContainer& cont)
    : container(cont), currentIndex(0) {}

bool JokeIteratorImpl::hasNext() const {
    return currentIndex < container.size();
}

Joke* JokeIteratorImpl::next() {
    if (hasNext()) {
        return container.get(currentIndex++);
    }
    return nullptr;
}

void JokeIteratorImpl::reset() {
    currentIndex = 0;
}

unique_ptr<JokeIterator> JokeIteratorImpl::copy() const {
    return make_unique<JokeIteratorImpl>(container);
}