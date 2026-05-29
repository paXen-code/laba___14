#include "LifeStory.h"

LifeStory::LifeStory(string name, int s, int r, int c, bool ir)
    : Joke(name, s, r, c), isReal(ir) {}

LifeStory::LifeStory(const LifeStory& other)
    : Joke(other), isReal(other.isReal) {
    cout << "Копирование " << (isReal ? "реальной" : "выдуманной") << " истории" << endl;
}

LifeStory::~LifeStory() {}

unique_ptr<Joke> LifeStory::copy() const {
    return make_unique<LifeStory>(*this);
}

void LifeStory::printInfo() const {
    cout << (isReal ? "Реальная" : "Выдуманная") << " история, шутник: " << joker_name
         << ", смешной: " << calculateFunnyLevel() << "/10";
}

void LifeStory::prepare() const {
    cout << "  Подготовка: Вспоминаю детали, настраиваюсь на доверительный тон" << endl;
    if (isReal) {
        cout << "  (это реальная история, нужно звучать убедительно)" << endl;
    } else {
        cout << "  (выдуманная история, но должна быть правдоподобной)" << endl;
    }
}

void LifeStory::deliver() const {
    cout << "  Рассказ: - А вот со мной однажды приключилась такая история..." << endl;
    if (isReal) {
        cout << "           - И это чистая правда, я сам был свидетелем!" << endl;
    } else {
        cout << "           - Ладно, признаюсь, немного приукрасил..." << endl;
    }
}