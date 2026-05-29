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

void Anekdot::printInfo() const {
    cout << "Анекдот \"" << name_anekdot << "\", шутник: " << joker_name
         << ", смешной: " << calculateFunnyLevel() << "/10";
}

void Anekdot::prepare() const {
    cout << "  Подготовка: Продумываю интонацию и паузы" << endl;
    cout << "  (анекдот требует точного тайминга)" << endl;
}

void Anekdot::deliver() const {
    cout << "  Рассказ: - Знаешь анекдот про " << name_anekdot << "?" << endl;
    cout << "           - Идёт мужик по лесу... А там медведь ему говорит..." << endl;
    cout << "           - БАХ! Панчлайн!!! (все смеются)" << endl;
}