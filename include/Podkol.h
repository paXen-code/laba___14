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
    void printInfo() const override;
    
protected:
    void prepare() const override;
    void deliver() const override;
};

#endif