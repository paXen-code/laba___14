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

int LifeStory::calculateFunnyLevel() const {
    return (score + relevance * 2 + charisma) / 4;
}

void LifeStory::printInfo() const {
    cout << (isReal ? "Реальная" : "Выдуманная") << " история, шутник: " << joker_name
         << ", смешной: " << calculateFunnyLevel() << "/10";
}