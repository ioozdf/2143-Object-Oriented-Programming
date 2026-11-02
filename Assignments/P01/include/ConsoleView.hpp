#pragma once
#include "Blackjack.hpp"
#include "GameView.hpp"

class ConsoleView : public GameView {
private:
    Blackjack& game;
    void showHand(const Hand& hand, bool hideSecond);
    void showGame();
    void showResult();
public:
    explicit ConsoleView(Blackjack& game);
    void run() override;
};
