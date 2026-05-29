#include <iostream>
#include <cstdlib>
#include <ctime>
#include <locale>
#include "include/Joke.h"
#include "include/Anekdot.h"
#include "include/LifeStory.h"
#include "include/Podkol.h"
#include "include/JokeRatingStrategy.h"

using namespace std;

unique_ptr<Joke> createRandomJoke(int index) {
    string name = "Шутник_" + to_string(rand() % 5 + 1);
    int type = rand() % 3;
    if (type == 0) return make_unique<Anekdot>(name, rand()%10+1, rand()%10+1, rand()%10+1, "Анекдот_"+to_string(index));
    if (type == 1) return make_unique<LifeStory>(name, rand()%10+1, rand()%10+1, rand()%10+1, rand()%2==0);
    return make_unique<Podkol>(name, rand()%10+1, rand()%10+1, rand()%10+1, "Цель_"+to_string(index), rand()%10+1);
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(0));
    
    cout << "========== ЛР13 КОММИТ 2: Паттерн Стратегия ==========" << endl;
    
    auto joke = createRandomJoke(1);
    
    cout << "\nИсходная шутка:" << endl;
    joke->printInfo();
    cout << "\n  Оценка: " << joke->getScore() 
         << " | Уместность: " << joke->getRelevance() 
         << " | Харизма: " << joke->getCharisma() << endl;
    
    cout << "\nПрименение разных стратегий:" << endl;
    
    joke->setStrategy(make_unique<ScoreStrategy>());
    cout << "  Стратегия (оценка): " << joke->calculateFunnyLevel() << "/10" << endl;
    
    joke->setStrategy(make_unique<RelevanceStrategy>());
    cout << "  Стратегия (уместность): " << joke->calculateFunnyLevel() << "/10" << endl;
    
    joke->setStrategy(make_unique<CharismaStrategy>());
    cout << "  Стратегия (харизма): " << joke->calculateFunnyLevel() << "/10" << endl;
    
    joke->setStrategy(make_unique<CombinedStrategy>());
    cout << "  Стратегия (комбинированная): " << joke->calculateFunnyLevel() << "/10" << endl;
    
    cout << "\n========== КОНЕЦ ДЕМОНСТРАЦИИ ==========" << endl;
    
    return 0;
}