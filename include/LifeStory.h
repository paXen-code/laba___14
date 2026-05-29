#ifndef LIFESTORY_H
#define LIFESTORY_H

#include "Joke.h"

class LifeStory : public Joke {
private:
    bool isReal;

public:
    LifeStory(string name, int s, int r, int c, bool ir);
    LifeStory(const LifeStory& other);
    ~LifeStory();

    unique_ptr<Joke> copy() const override;
    int calculateFunnyLevel() const override;
    void printInfo() const override;
};

#endif