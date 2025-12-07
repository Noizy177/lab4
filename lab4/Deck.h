#pragma once
#include "Card.h"
#include <vector>
#include <random>

class Deck {
public:
    std::vector<Card> cards;

    void generate52();
    void shuffle(std::mt19937& rng);
    Card draw();
    bool empty() const { return cards.empty(); }
    size_t size() const { return cards.size(); }
};

