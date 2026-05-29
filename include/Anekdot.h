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
    void printInfo() const override;
    
protected:
    void prepare() const override;
    void deliver() const override;
};

#endif