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
    
    cout << "========== ЛР13 КОММИТ 3: Паттерн Шаблонный метод ==========" << endl;
    
    vector<unique_ptr<Joke>> jokes;
    for (int i = 0; i < 3; i++) {
        jokes.push_back(createRandomJoke(i+1));
    }
    
    cout << "\nДемонстрация шаблонного метода performJoke() для разных типов шуток:" << endl;
    
    for (auto& joke : jokes) {
        cout << "\nТип: ";
        joke->printInfo();
        cout << endl;
        joke->performJoke();
    }
    
    cout << "\n========== КОНЕЦ ДЕМОНСТРАЦИИ ==========" << endl;
    
    return 0;
}