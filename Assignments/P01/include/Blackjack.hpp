#pragma once
#include "Deck.hpp"
#include "Hand.hpp"
#include <string>

enum class Phase { Betting, PlayerTurn, RoundOver, GameOver };
enum class Outcome { None, PlayerBlackjack, PlayerWin, DealerWin, Push, PlayerBust, DealerBust };

class Blackjack {
private:
    Deck deck;
    Hand player;
    Hand dealer;
    int chipCount;
    int currentBet;
    Phase currentPhase;
    Outcome currentOutcome;
    bool holeHidden;
    bool useStackedDeck;
    void settleRound();
    void finishRound();
public:
    explicit Blackjack(int startingChips = 100);
    // Testing constructor: use supplied cards in deal order without shuffling.
    Blackjack(const Deck& stackedDeck, int startingChips = 100);
    bool startRound(int bet);
    bool hit();
    bool stand();
    bool nextRound();
    Phase phase() const;
    int chips() const;
    int bet() const;
    const Hand& playerHand() const;
    const Hand& dealerHand() const;
    bool dealerHoleHidden() const;
    Outcome outcome() const;
    static int handValue(const Hand& hand);
    static bool isSoft(const Hand& hand);
    static std::string outcomeName(Outcome result);
};
