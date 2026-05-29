#include "Podkol.h"

Podkol::Podkol(string name, int s, int r, int c, string t, int o)
    : Joke(name, s, r, c), target(t), offensiveness(o) {}

Podkol::Podkol(const Podkol& other)
    : Joke(other), target(other.target), offensiveness(other.offensiveness) {
    cout << "Копирование подкола на " << target << endl;
}

Podkol::~Podkol() {}

unique_ptr<Joke> Podkol::copy() const {
    return make_unique<Podkol>(*this);
}

void Podkol::printInfo() const {
    cout << "Подкол на " << target << ", шутник: " << joker_name
         << ", смешной: " << calculateFunnyLevel() << "/10";
}