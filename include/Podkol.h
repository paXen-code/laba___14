#ifndef PODKOL_H
#define PODKOL_H

#include "Joke.h"

class Podkol : public Joke {
private:
    string target;
    int offensiveness;

public:
    Podkol(string name, int s, int r, int c, string t, int o);
    Podkol(const Podkol& other);
    ~Podkol();

    unique_ptr<Joke> copy() const override;
    int calculateFunnyLevel() const override;
    void printInfo() const override;
};

#endif