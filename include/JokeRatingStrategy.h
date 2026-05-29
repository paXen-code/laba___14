#ifndef JOKERATINGSTRATEGY_H
#define JOKERATINGSTRATEGY_H

#include "Joke.h"

class JokeRatingStrategy {
public:
    virtual ~JokeRatingStrategy() = default;
    virtual int calculate(const Joke& joke) const = 0;
};

class ScoreStrategy : public JokeRatingStrategy {
public:
    int calculate(const Joke& joke) const override {
        return joke.getScore();
    }
};

class RelevanceStrategy : public JokeRatingStrategy {
public:
    int calculate(const Joke& joke) const override {
        return joke.getRelevance();
    }
};

class CharismaStrategy : public JokeRatingStrategy {
public:
    int calculate(const Joke& joke) const override {
        return joke.getCharisma();
    }
};

class CombinedStrategy : public JokeRatingStrategy {
public:
    int calculate(const Joke& joke) const override {
        return (joke.getScore() + joke.getRelevance() + joke.getCharisma()) / 3;
    }
};

#endif