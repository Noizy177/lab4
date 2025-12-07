#pragma once
#include <string>
#include <ostream>

class Card {
public:
    std::string rank;
    char suit;

    Card() = default;
    Card(const std::string& rank_, char suit_);

    int blackjackValue() const;

    friend std::ostream& operator<<(std::ostream& os, const Card& c);
};
