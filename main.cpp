#include <iostream>
#include <cstdlib>
#include <ctime>
#include <locale>
#include <vector>
#include <memory>
#include "include/Joke.h"
#include "include/Anekdot.h"
#include "include/LifeStory.h"
#include "include/Podkol.h"
#include "include/JokeRatingStrategy.h"

using namespace std;

// Фабричный метод для создания случайных шуток
unique_ptr<Joke> createRandomJoke(int index) {
    string name = "Шутник_" + to_string(rand() % 5 + 1);
    int type = rand() % 3;
    if (type == 0) {
        return make_unique<Anekdot>(name, rand()%10+1, rand()%10+1, rand()%10+1, "Анекдот_"+to_string(index));
    }
    if (type == 1) {
        return make_unique<LifeStory>(name, rand()%10+1, rand()%10+1, rand()%10+1, rand()%2==0);
    }
    return make_unique<Podkol>(name, rand()%10+1, rand()%10+1, rand()%10+1, "Цель_"+to_string(index), rand()%10+1);
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(0));
    
    cout << "========== ЛР13 КОММИТ 4: Интеллектуальные указатели + Финальная демонстрация ==========" << endl;
    
    // ===== 1. Паттерн Стратегия =====
    cout << "\n=== 1. Паттерн Стратегия ===" << endl;
    auto joke = createRandomJoke(99);
    cout << "Исходная шутка: ";
    joke->printInfo();
    cout << "\n  Параметры: Оценка=" << joke->getScore() 
         << " | Уместность=" << joke->getRelevance() 
         << " | Харизма=" << joke->getCharisma() << endl;
    
    cout << "\nПрименение разных стратегий:" << endl;
    
    joke->setStrategy(make_unique<ScoreStrategy>());
    cout << "  Стратегия (только оценка): " << joke->calculateFunnyLevel() << "/10" << endl;
    
    joke->setStrategy(make_unique<RelevanceStrategy>());
    cout << "  Стратегия (только уместность): " << joke->calculateFunnyLevel() << "/10" << endl;
    
    joke->setStrategy(make_unique<CharismaStrategy>());
    cout << "  Стратегия (только харизма): " << joke->calculateFunnyLevel() << "/10" << endl;
    
    joke->setStrategy(make_unique<CombinedStrategy>());
    cout << "  Стратегия (комбинированная): " << joke->calculateFunnyLevel() << "/10" << endl;
    
    // ===== 2. Паттерн Шаблонный метод =====
    cout << "\n=== 2. Паттерн Шаблонный метод ===" << endl;
    
    vector<unique_ptr<Joke>> jokes;
    for (int i = 0; i < 3; i++) {
        jokes.push_back(createRandomJoke(i+1));
    }
    
    cout << "\nДемонстрация performJoke() для разных типов:" << endl;
    for (auto& j : jokes) {
        cout << "\n--- ";
        j->printInfo();
        cout << " ---" << endl;
        j->performJoke();
    }
    
    // ===== 3. Демонстрация интеллектуальных указателей (автоматическое удаление) =====
    cout << "\n=== 3. Демонстрация интеллектуальных указателей ===" << endl;
    cout << "Создаём unique_ptr на шутку во вложенном блоке:" << endl;
    {
        cout << "  Вход в блок {" << endl;
        auto tempJoke = createRandomJoke(200);
        cout << "  Создана шутка: ";
        tempJoke->printInfo();
        cout << endl;
        cout << "  Выход из блока } -> деструктор вызовется автоматически" << endl;
    }
    cout << "  После блока: шутка уже уничтожена" << endl;
    
    // ===== 4. Демонстрация работы со стратегией и шаблонным методом вместе =====
    cout << "\n=== 4. Совместная работа Стратегии и Шаблонного метода ===" << endl;
    auto specialJoke = createRandomJoke(300);
    cout << "Шутка с комбинированной стратегией:" << endl;
    specialJoke->printInfo();
    cout << endl;
    specialJoke->performJoke();
    
    cout << "\nМеняем стратегию на оценку и повторяем:" << endl;
    specialJoke->setStrategy(make_unique<ScoreStrategy>());
    specialJoke->printInfo();
    cout << endl;
    specialJoke->performJoke();
    
    // ===== 5. Копирование через copy() =====
    cout << "\n=== 5. Копирование через copy() ===" << endl;
    auto original = createRandomJoke(400);
    cout << "Оригинал: ";
    original->printInfo();
    cout << endl;
    
    auto cloned = original->copy();
    cout << "Копия: ";
    cloned->printInfo();
    cout << endl;
    
    cout << "\n========== КОНЕЦ ДЕМОНСТРАЦИИ ==========" << endl;
    
    return 0;
}