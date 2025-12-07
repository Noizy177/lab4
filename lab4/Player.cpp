#include "Player.h"
#include <iostream>

void Player::takeCard(const Card& c) {
    hand.push_back(c);
}

void Player::clearHand() {
    hand.clear();
}


int Player::getScore() const {
    int sum = 0;
    int aces = 0;

    // Считаем все карты
    for (const Card& c : hand) {
        if (c.rank == "A") {
            sum += 11;   // Туз пока как 11
            aces++;
        }
        else if (c.rank == "J" || c.rank == "Q" || c.rank == "K") {
            sum += 10;
        }
        else {
            sum += std::stoi(c.rank); // "2"-"10"
        }
    }

    // Если перебор, переводим тузы из 11 в 1
    while (sum > 21 && aces > 0) {
        sum -= 10;
        aces--;
    }

    return sum;
}

void Player::printHand(bool showScore) const {
    for (auto& c : hand)
        std::cout << c << " ";

    if (showScore)
        std::cout << "(score: " << getScore() << ")";

    std::cout << "\n";
}

