#include "Hand.hpp"

void Hand::addCard(const Card& card) { cards.push_back(card); }
void Hand::clear() { cards.clear(); }
int Hand::size() const { return static_cast<int>(cards.size()); }
const Card& Hand::at(int index) const { return cards.at(index); }

int Hand::value() const {
    int total = 0;
    int aces = 0;
    for (const Card& card : cards) {
        int rank = card.getRank();
        if (rank == 0) { total += 11; ++aces; }
        else if (rank >= 9) total += 10; // Ten, Jack, Queen, King
        else total += rank + 1;
    }
    while (total > 21 && aces > 0) { total -= 10; --aces; }
    return total;
}

bool Hand::isSoft() const {
    int total = 0;
    int aces = 0;
    for (const Card& card : cards) {
        int rank = card.getRank();
        if (rank == 0) { total += 11; ++aces; }
        else if (rank >= 9) total += 10;
        else total += rank + 1;
    }
    while (total > 21 && aces > 0) { total -= 10; --aces; }
    return aces > 0;
}
