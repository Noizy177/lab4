#pragma once
#include "Deck.h"
#include "Player.h"
#include "Dealer.h"
#include <vector>
#include <exception>

class BustException : public std::exception {
    const char* what() const noexcept override { return "Bust"; }
};

class Game {
private:
    std::vector<Deck> decks;
    Player player;
    Dealer dealer;
    int balance = 10000;

    Card drawCard();

public:
    Game() = default;

    void init();
    void start();

    void showState(bool revealDealer = false);
};

