#pragma once
#include "Card.h"
#include <vector>

class Player {
public:
    std::vector<Card> hand;
    int score;
public:
    int bet;
    
    void updateScore(int newScore) {
        score = newScore;
    }

    Player() = default;
    virtual ~Player() = default;

    void takeCard(const Card& c);
    void clearHand();
    int getScore() const;
    void printHand(bool showScore = true) const;
    int handSize() const { return (int)hand.size(); }
};
