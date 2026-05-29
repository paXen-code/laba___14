#include "Anekdot.h"

Anekdot::Anekdot(string name, int s, int r, int c, string na)
    : Joke(name, s, r, c), name_anekdot(na) {}

Anekdot::Anekdot(const Anekdot& other)
    : Joke(other), name_anekdot(other.name_anekdot) {
    cout << "Копирование анекдота \"" << name_anekdot << "\"" << endl;
}

Anekdot::~Anekdot() {}

unique_ptr<Joke> Anekdot::copy() const {
    return make_unique<Anekdot>(*this);
}

int Anekdot::calculateFunnyLevel() const {
    return (score * 2 + relevance + charisma) / 4;
}

void Anekdot::printInfo() const {
    cout << "Анекдот \"" << name_anekdot << "\", шутник: " << joker_name
         << ", смешной: " << calculateFunnyLevel() << "/10";
}