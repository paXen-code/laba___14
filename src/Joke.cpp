#include "Joke.h"

Joke::Joke(string name, int s, int r, int c)
    : joker_name(name), score(s), relevance(r), charisma(c) {}

Joke::~Joke() {}

Joke::Joke(const Joke& other)
    : joker_name(other.joker_name), score(other.score),
      relevance(other.relevance), charisma(other.charisma) {}

bool Joke::operator<(const Joke& other) const {
    return calculateFunnyLevel() < other.calculateFunnyLevel();
}

bool Joke::operator==(const Joke& other) const {
    return calculateFunnyLevel() == other.calculateFunnyLevel();
}

int Joke::calculateFunnyLevel() const {
    return (score + relevance + charisma) / 3;
}

void Joke::printInfo() const {
    cout << "Шутник: " << joker_name << " | Уровень: " << calculateFunnyLevel() << "/10";
}