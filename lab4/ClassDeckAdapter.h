#pragma once
#include "Deck.h"
#include "IFormattable.h"
#include <sstream>

class ClassDeckAdapter : public Deck, public IFormattable {
public:
    // форматируем колоду в строку
    std::string format() const override {
        std::ostringstream ss;
        ss << "ClassAdapter: cards = " << this->size() << "\n";
        // выводим первые, скажем, 10 карт (чтобы не захламлять вывод)
        int limit = static_cast<int>(this->size());
        if (limit > 10) limit = 10;
        for (int i = 0; i < limit; ++i) {
            ss << this->cards[i] << " ";
        }
        if (this->size() > 10) ss << "...";
        return ss.str();
    }
};

