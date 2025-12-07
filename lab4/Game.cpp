#include "Game.h"
#include <iostream>
#include <algorithm>
#include <limits>
#include <random>
#include <ctime>

void Game::init() {
    decks.clear();
    std::mt19937 rng(static_cast<unsigned>(time(nullptr))); // генератор дл€ всех колод

    for (int i = 0; i < 4; i++) {
        Deck d;
        d.generate52();
        d.shuffle(rng);
        decks.push_back(std::move(d));
    }
}

Card Game::drawCard() {
    std::vector<int> available;

    for (int i = 0; i < (int)decks.size(); i++)
        if (!decks[i].empty())
            available.push_back(i);

    if (available.empty())
        throw std::runtime_error("No cards left!");

    static std::mt19937 rng(static_cast<unsigned>(time(nullptr)));

    std::uniform_int_distribution<int> dist(0, (int)available.size() - 1);
    int idx = available[dist(rng)];

    return decks[idx].draw();
}

void Game::start() {
    init();
    std::cout << "=== Blackjack (European rules, 17+4, Double allowed) ===\n";
    std::cout << "Balance: " << balance << " RUB\n\n";

    std::cout << "Your bet: ";
    int stake;
    while (!(std::cin >> stake) || stake <= 0 || stake > balance) {
        std::cout << "Enter a valid bet (1Ц" << balance << "): ";
        std::cin.clear();
        std::cin.ignore(99999, '\n');
    }
    player.bet = stake;

    player.clearHand();
    dealer.clearHand();

    player.takeCard(drawCard());
    player.takeCard(drawCard());
    dealer.takeCard(drawCard());

    std::cout << "Decks: ";
    for (auto& d : decks) std::cout << "[" << d.size() << "] ";
    std::cout << "\n\n";

    std::cout << "Dealer:\n";
    dealer.printUpCard();

    std::cout << "You:\n";
    player.printHand();

    try {
        bool playerDone = false;

        while (!playerDone) {
            std::cout << "\n1. Stand\n2. Hit\n3. Double\nChoose: ";
            int ch;
            if (!(std::cin >> ch)) {
                std::cin.clear();
                std::cin.ignore(99999, '\n');
                continue;
            }

            if (ch == 1) {
                playerDone = true;
            }
            else if (ch == 2) {
                player.takeCard(drawCard());
                std::cout << "You: ";
                player.printHand();
                if (player.getScore() > 21)
                    throw BustException();
            }
            else if (ch == 3) {
                if (player.bet * 2 > balance) {
                    std::cout << "Not enough money for double.\n";
                    continue;
                }
                player.bet *= 2;
                player.takeCard(drawCard());
                std::cout << "You (after double): ";
                player.printHand();
                if (player.getScore() > 21)
                    throw BustException();
                playerDone = true;
            }
        }

        std::cout << "\nDecks: ";
        for (auto& d : decks) std::cout << "[" << d.size() << "] ";
        std::cout << "\n";

        std::cout << "\nDealer reveals:\n";
        dealer.printHand();

        while (dealer.getScore() < 17 && dealer.handSize() < 4) {
            Card c = drawCard();
            dealer.takeCard(c);
            std::cout << "Dealer draws: " << c << "\n";
            dealer.printHand();
            if (dealer.getScore() > 21)
                throw BustException();
        }

        int p = player.getScore();
        int d = dealer.getScore();

        std::cout << "\nFinal - You: " << p << ", Dealer: " << d << "\n";

        if (p > d) {
            balance += player.bet;
            std::cout << "You win! +" << player.bet << " RUB\n";
        }
        else if (p < d) {
            balance -= player.bet;
            std::cout << "You lose. -" << player.bet << " RUB\n";
        }
        else {
            std::cout << "Push. Bet returned.\n";
        }

        std::cout << "Balance: " << balance << " RUB\n";
    }
    catch (const BustException&) {
        if (player.getScore() > 21) {
            balance -= player.bet;
            std::cout << "\nBust! You lose. -" << player.bet
                << " RUB\nBalance: " << balance << "\n";
        }
        else {
            balance += player.bet;
            std::cout << "Dealer busts! You win +" << player.bet
                << " RUB\nBalance: " << balance << "\n";
        }
    }
}
