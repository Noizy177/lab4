#include "Dealer.h"
#include <iostream>

void Dealer::printUpCard() const {
    if (hand.empty()) {
        std::cout << "(no cards)\n";
        return;
    }

    std::cout << hand[0];

    for (size_t i = 1; i < hand.size(); ++i)
        std::cout << " ??";

    std::cout << "\n";
}
