#pragma once
#include "Deck.h"
#include "IFormattable.h"
#include <sstream>

class ObjectDeckAdapter : public IFormattable {
private:
    const Deck& deck;
public:
    explicit ObjectDeckAdapter(const Deck& d) : deck(d) {}

    std::string format() const override {
        std::ostringstream ss;
        ss << "ObjectAdapter: cards = " << deck.size() << "\n";
        int limit = static_cast<int>(deck.size());
        if (limit > 10) limit = 10;
        for (int i = 0; i < limit; ++i) {
            ss << deck.cards[i] << " ";
        }
        if (deck.size() > 10) ss << "...";
        return ss.str();
    }
};

