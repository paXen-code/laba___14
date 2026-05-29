#ifndef ANEKDOT_H
#define ANEKDOT_H

#include "Joke.h"

class Anekdot : public Joke {
private:
    string name_anekdot;

public:
    Anekdot(string name, int s, int r, int c, string na);
    Anekdot(const Anekdot& other);
    ~Anekdot();

    unique_ptr<Joke> copy() const override;
    int calculateFunnyLevel() const override;
    void printInfo() const override;
};

#endif