#include "Deck.h"
#include <algorithm>
#include <ctime>

// Генерация стандартной колоды 52 карты
void Deck::generate52() {
    cards.clear();
    const std::vector<std::string> ranks =
    { "2","3","4","5","6","7","8","9","10","J","Q","K","A" };
    const std::vector<char> suits = { 'S', 'H', 'D', 'C' };

    for (char s : suits)
        for (auto& r : ranks)
            cards.emplace_back(r, s);
}

// Перемешивание колоды с внешним генератором
void Deck::shuffle(std::mt19937& rng) {
    std::shuffle(cards.begin(), cards.end(), rng);
}

// Взятие карты с конца колоды
Card Deck::draw() {
    Card c = cards.back();
    cards.pop_back();
    return c;
}

