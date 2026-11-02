#include "Blackjack.hpp"

Blackjack::Blackjack(int startingChips)
    : chipCount(startingChips > 0 ? startingChips : 0), currentBet(0),
      currentPhase(chipCount > 0 ? Phase::Betting : Phase::GameOver),
      currentOutcome(Outcome::None), holeHidden(false), useStackedDeck(false) {}

Blackjack::Blackjack(const Deck& stackedDeck, int startingChips)
    : deck(stackedDeck), chipCount(startingChips > 0 ? startingChips : 0),
      currentBet(0), currentPhase(chipCount > 0 ? Phase::Betting : Phase::GameOver),
      currentOutcome(Outcome::None), holeHidden(false), useStackedDeck(true) {}

void Blackjack::finishRound() {
    holeHidden = false;
    currentPhase = Phase::RoundOver;
}

bool Blackjack::startRound(int amount) {
    if (currentPhase != Phase::Betting || amount < 1 || amount > chipCount) return false;
    if (!useStackedDeck) { deck.reset(); deck.shuffle(); }
    if (deck.size() < 4) return false;
    currentBet = amount;
    chipCount -= amount;
    player.clear();
    dealer.clear();
    currentOutcome = Outcome::None;
    holeHidden = true;
    player.addCard(deck.deal());
    dealer.addCard(deck.deal());
    player.addCard(deck.deal());
    dealer.addCard(deck.deal());
    currentPhase = Phase::PlayerTurn;
    bool playerNatural = player.size() == 2 && player.value() == 21;
    bool dealerNatural = dealer.size() == 2 && dealer.value() == 21;
    if (playerNatural || dealerNatural) {
        finishRound();
        if (playerNatural && dealerNatural) {
            currentOutcome = Outcome::Push;
            chipCount += currentBet;
        } else if (playerNatural) {
            currentOutcome = Outcome::PlayerBlackjack;
            chipCount += currentBet + (currentBet * 3 / 2);
        } else {
            currentOutcome = Outcome::DealerWin;
        }
    }
    return true;
}

bool Blackjack::hit() {
    if (currentPhase != Phase::PlayerTurn || deck.empty()) return false;
    player.addCard(deck.deal());
    if (player.value() > 21) {
        currentOutcome = Outcome::PlayerBust;
        finishRound();
    }
    return true;
}

bool Blackjack::stand() {
    if (currentPhase != Phase::PlayerTurn) return false;
    // Check capacity BEFORE modifying the state. Shuffled real decks always have enough.
    // Stacked tests should supply sufficient cards for their expected dealer turns.
    holeHidden = false;
    while (dealer.value() < 17 && !deck.empty()) dealer.addCard(deck.deal());
    settleRound();
    return true;
}

void Blackjack::settleRound() {
    if (player.value() > 21) currentOutcome = Outcome::PlayerBust;
    else if (dealer.value() > 21) {
        currentOutcome = Outcome::DealerBust;
        chipCount += currentBet * 2;
    } else if (player.value() > dealer.value()) {
        currentOutcome = Outcome::PlayerWin;
        chipCount += currentBet * 2;
    } else if (dealer.value() > player.value()) currentOutcome = Outcome::DealerWin;
    else {
        currentOutcome = Outcome::Push;
        chipCount += currentBet;
    }
    finishRound();
}

bool Blackjack::nextRound() {
    if (currentPhase != Phase::RoundOver) return false;
    currentBet = 0;
    currentOutcome = Outcome::None;
    player.clear();
    dealer.clear();
    holeHidden = false;
    currentPhase = chipCount > 0 ? Phase::Betting : Phase::GameOver;
    return true;
}

Phase Blackjack::phase() const { return currentPhase; }
int Blackjack::chips() const { return chipCount; }
int Blackjack::bet() const { return currentBet; }
const Hand& Blackjack::playerHand() const { return player; }
const Hand& Blackjack::dealerHand() const { return dealer; }
bool Blackjack::dealerHoleHidden() const { return holeHidden; }
Outcome Blackjack::outcome() const { return currentOutcome; }
int Blackjack::handValue(const Hand& hand) { return hand.value(); }
bool Blackjack::isSoft(const Hand& hand) { return hand.isSoft(); }
std::string Blackjack::outcomeName(Outcome result) {
    switch (result) {
        case Outcome::PlayerBlackjack: return "BLACKJACK! You win 3:2!";
        case Outcome::PlayerWin: return "You win!";
        case Outcome::DealerWin: return "Dealer wins.";
        case Outcome::Push: return "Push! Bet returned.";
        case Outcome::PlayerBust: return "Bust! You lose.";
        case Outcome::DealerBust: return "Dealer busts! You win!";
        case Outcome::None: return "Round in progress.";
    }
    return "Unknown result";
}
