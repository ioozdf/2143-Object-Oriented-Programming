#include "ConsoleView.hpp"
#include <iostream>
#include <sstream>
#include <string>

ConsoleView::ConsoleView(Blackjack& game) : game(game) {}
void ConsoleView::showHand(const Hand& hand, bool hideSecond) {
    for (int i = 0; i < hand.size(); ++i) {
        if (hideSecond && i == 1) std::cout << "[HIDDEN] ";
        else std::cout << hand.at(i).toString() << " ";
    }
    std::cout << "\n";
}
void ConsoleView::showGame() {
    std::cout << "\n============================\n         BLACKJACK\n============================\n";
    std::cout << "Chips: " << game.chips() << "\nCurrent bet: " << game.bet() << "\n";
    if (game.phase() == Phase::Betting || game.phase() == Phase::GameOver) return;
    bool hidden = game.dealerHoleHidden();
    std::cout << "\nDealer cards: "; showHand(game.dealerHand(), hidden);
    if (!hidden) std::cout << "Dealer total: " << game.dealerHand().value() << "\n";
    std::cout << "\nYour cards: "; showHand(game.playerHand(), false);
    std::cout << "Your total: " << game.playerHand().value() << "\n";
}
void ConsoleView::showResult() {
    std::cout << "\n" << Blackjack::outcomeName(game.outcome())
              << "\nChips remaining: " << game.chips() << "\n";
}
void ConsoleView::run() {
    std::string input;
    std::cout << "Welcome to Blackjack!\n";
    while (true) {
        showGame();
        if (game.phase() == Phase::GameOver) { std::cout << "Game over!\n"; break; }
        if (game.phase() == Phase::Betting) {
            std::cout << "Bet (1-" << game.chips() << ", Q to quit): ";
            if (!std::getline(std::cin, input) || input == "q" || input == "Q") break;
            std::istringstream stream(input);
            int bet; std::string extra;
            if (!(stream >> bet) || (stream >> extra) || !game.startRound(bet))
                std::cout << "Invalid bet. Enter an affordable whole number.\n";
        } else if (game.phase() == Phase::PlayerTurn) {
            std::cout << "[H]it, [S]tand, [Q]uit: ";
            if (!std::getline(std::cin, input) || input == "q" || input == "Q") break;
            if (input == "h" || input == "H") game.hit();
            else if (input == "s" || input == "S") game.stand();
            else std::cout << "Please type H or S.\n";
        } else {
            showResult();
            std::cout << "Press Enter for next round or Q to quit: ";
            if (!std::getline(std::cin, input) || input == "q" || input == "Q") break;
            game.nextRound();
        }
    }
    std::cout << "Thanks for playing!\n";
}
