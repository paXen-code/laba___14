#ifndef JOKE_H
#define JOKE_H

#include <iostream>
#include <string>
#include <memory>

using namespace std;

class JokeRatingStrategy;

class Joke {
protected:
    string joker_name;
    int score;
    int relevance;
    int charisma;
    unique_ptr<JokeRatingStrategy> strategy;

public:
    Joke(string name, int s, int r, int c);
    virtual ~Joke();
    Joke(const Joke& other);

    string getJokerName() const { return joker_name; }
    int getScore() const { return score; }
    int getRelevance() const { return relevance; }
    int getCharisma() const { return charisma; }
    
    void setStrategy(unique_ptr<JokeRatingStrategy> newStrategy);
    virtual int calculateFunnyLevel() const;

    virtual unique_ptr<Joke> copy() const = 0;
    virtual bool operator<(const Joke& other) const;
    virtual bool operator==(const Joke& other) const;
    virtual void printInfo() const;
    
    // Шаблонный метод
    void performJoke() const;
    
protected:
    // Шаги, которые переопределяют наследники
    virtual void prepare() const = 0;
    virtual void deliver() const = 0;
    virtual void getReaction() const;
};

#endif