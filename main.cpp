#include <iostream>
#include <cstdlib>
#include <ctime>
#include <locale>
#include "include/Joke.h"
#include "include/Anekdot.h"
#include "include/LifeStory.h"
#include "include/Podkol.h"
#include "include/JokeContainer.h"
#include "include/SortedJokeContainer.h"
#include "include/JokeIterator.h"
#include "include/IteratorDecorator.h"

using namespace std;

double averageFunnyLevel(JokeIterator& it) {
    int sum = 0, count = 0;
    it.reset();
    while (it.hasNext()) { sum += it.next()->calculateFunnyLevel(); count++; }
    it.reset();
    return count ? (double)sum / count : 0;
}

void printAllJokes(JokeIterator& it, const string& title) {
    cout << title << endl;
    it.reset();
    int cnt = 1;
    while (it.hasNext()) {
        cout << "  " << cnt++ << ". ";
        it.next()->printInfo();
        cout << endl;
    }
    it.reset();
}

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
    cout << "========== ЛР13 КОММИТ 0: Начальная структура ==========" << endl;
    
    JokeContainer normal;
    SortedJokeContainer sorted;
    int N = 5;
    for (int i = 0; i < N; i++) {
        auto joke = createRandomJoke(i+1);
        normal.add(move(joke->copy()));
        sorted.add(move(joke->copy()));
    }
    
    auto it1 = normal.createIterator();
    auto it2 = sorted.createIterator();
    printAllJokes(*it1, "Обычный контейнер:");
    printAllJokes(*it2, "Отсортированный контейнер:");
    cout << "Средний уровень: " << averageFunnyLevel(*it1) << "/10" << endl;
    
    return 0;
}