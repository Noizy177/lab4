#include "Card.h"
#include <iostream>

Card::Card(const std::string& rank_, char suit_) : rank(rank_), suit(suit_) {}

int Card::blackjackValue() const {
    if (rank == "A") return 11;
    if (rank == "K" || rank == "Q" || rank == "J" || rank == "10" || rank == "T") return 10;
    return std::stoi(rank);
}

std::ostream& operator<<(std::ostream& os, const Card& c) {
    std::string suitSym;
    switch (c.suit) {
    case 'S': suitSym = u8"\u2660"; break; // ♠
    case 'H': suitSym = u8"\u2665"; break; // ♥
    case 'D': suitSym = u8"\u2666"; break; // ♦
    case 'C': suitSym = u8"\u2663"; break; // ♣
    default:  suitSym = "?"; break;
    }
    os << c.rank << suitSym;
    return os;
}
