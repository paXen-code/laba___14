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

void Podkol::prepare() const {
    cout << "  Подготовка: Выбираю момент, когда " << target << " расслаблен" << endl;
    if (offensiveness > 6) {
        cout << "  (Осторожно! Подкол может быть обидным, лучше смягчить тон)" << endl;
    } else {
        cout << "  (Дружеский подкол, должно быть весело)" << endl;
    }
}

void Podkol::deliver() const {
    cout << "  Подкол: - Слушай, " << target << ", я тут подумал..." << endl;
    cout << "           - Ты такой медленный, что черепахи тебя обгоняют!" << endl;
    cout << "           (хитрая улыбка и подмигивание)" << endl;
}