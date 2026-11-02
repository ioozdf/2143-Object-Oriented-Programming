#pragma once
#include "Card.hpp"
#include <vector>

class Hand {
private:
    std::vector<Card> cards;
public:
    void addCard(const Card& card);
    void clear();
    int size() const;
    const Card& at(int index) const;
    int value() const;
    bool isSoft() const;
};
