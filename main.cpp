#include <iostream>
#include <cstdlib>
#include <ctime>
#include <locale>
#include "include/Joke.h"
#include "include/Anekdot.h"
#include "include/LifeStory.h"
#include "include/Podkol.h"
#include "include/SQLiteJokeContainer.h"
#include "include/SQLiteJokeIterator.h"

using namespace std;

unique_ptr<Joke> createRandomJoke(int index) {
    string name = "Шутник_" + to_string(rand() % 5 + 1);
    int type = rand() % 3;
    if (type == 0) return make_unique<Anekdot>(name, rand()%10+1, rand()%10+1, rand()%10+1, "Анекдот_"+to_string(index));
    if (type == 1) return make_unique<LifeStory>(name, rand()%10+1, rand()%10+1, rand()%10+1, rand()%2==0);
    return make_unique<Podkol>(name, rand()%10+1, rand()%10+1, rand()%10+1, "Цель_"+to_string(index), rand()%10+1);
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

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(0));
    cout << "========== ЛР13 КОММИТ 1: SQLite контейнер с итератором ==========" << endl;
    
    SQLiteJokeContainer sqlContainer("jokes.db");
    
    int N = 5;
    cout << "\nДобавляем " << N << " шуток в SQLite БД:" << endl;
    for (int i = 0; i < N; i++) {
        auto joke = createRandomJoke(i+1);
        cout << "  Шутка " << i+1 << ": ";
        joke->printInfo();
        cout << endl;
        sqlContainer.add(move(joke));
    }
    
    cout << "\nВсего шуток в БД: " << sqlContainer.size() << endl;
    
    cout << "\nЧтение шуток из БД через итератор:" << endl;
    auto it = sqlContainer.createIterator();
    printAllJokes(*it, "Шутки из SQLite:");
    
    return 0;
}