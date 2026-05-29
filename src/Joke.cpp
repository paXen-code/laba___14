#include "Joke.h"
#include "JokeRatingStrategy.h"

Joke::Joke(string name, int s, int r, int c)
    : joker_name(name), score(s), relevance(r), charisma(c) {
    strategy = make_unique<CombinedStrategy>();
}

Joke::~Joke() {}

Joke::Joke(const Joke& other)
    : joker_name(other.joker_name), score(other.score),
      relevance(other.relevance), charisma(other.charisma) {
    strategy = make_unique<CombinedStrategy>();
}

void Joke::setStrategy(unique_ptr<JokeRatingStrategy> newStrategy) {
    strategy = move(newStrategy);
}

int Joke::calculateFunnyLevel() const {
    return strategy->calculate(*this);
}

bool Joke::operator<(const Joke& other) const {
    return calculateFunnyLevel() < other.calculateFunnyLevel();
}

bool Joke::operator==(const Joke& other) const {
    return calculateFunnyLevel() == other.calculateFunnyLevel();
}

void Joke::printInfo() const {
    cout << "Шутник: " << joker_name << " | Уровень: " << calculateFunnyLevel() << "/10";
}

void Joke::getReaction() const {
    int level = calculateFunnyLevel();
    if (level >= 8) {
        cout << "  Реакция: Громкий смех и аплодисменты!" << endl;
    } else if (level >= 5) {
        cout << "  Реакция: Улыбка и лёгкий смех" << endl;
    } else {
        cout << "  Реакция: Тишина... Не смешно" << endl;
    }
}

void Joke::performJoke() const {
    cout << "\n=== Номер в исполнении " << joker_name << " ===" << endl;
    prepare();
    deliver();
    getReaction();
    cout << "=== Конец выступления ===" << endl;
}