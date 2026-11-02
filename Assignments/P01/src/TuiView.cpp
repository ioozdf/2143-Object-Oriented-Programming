#include "TuiView.hpp"
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <string>
#include <vector>

using namespace ftxui;

static Element drawCard(const Card& card) {
    Color c = card.isRed() ? Color::Red : Color::White;
    return vbox({
        hbox({text(card.rankSymbol()), filler()}),
        filler(),
        text(card.suitSymbol()) | bold | center,
        filler(),
        hbox({filler(), text(card.rankSymbol())}),
    }) | color(c) | size(WIDTH, EQUAL, 9) | size(HEIGHT, EQUAL, 7) | border;
}
static Element hiddenCard() {
    return vbox({filler(), text("░░░") | center, text("░░░") | center, filler()})
        | color(Color::Cyan) | size(WIDTH, EQUAL, 9)
        | size(HEIGHT, EQUAL, 7) | border;
}
static Element drawHand(const Hand& hand, bool hideSecond) {
    Elements cards;
    for (int i = 0; i < hand.size(); ++i) {
        if (i > 0) cards.push_back(text(" "));
        cards.push_back(hideSecond && i == 1 ? hiddenCard() : drawCard(hand.at(i)));
    }
    if (cards.empty()) cards.push_back(text("Cards will appear here"));
    return hbox(std::move(cards));
}

TuiView::TuiView(Blackjack& game) : game(game) {}

void TuiView::run() {
    auto screen = ScreenInteractive::TerminalOutput();
    std::string message = "Welcome! Use + / - to set the bet, then Enter to deal.";
    int selectedBet = 10;
    auto renderer = Renderer([&] {
        Phase phase = game.phase();
        std::string keys = phase == Phase::Betting ? "+/- adjust bet   Enter deal   q quit"
            : phase == Phase::PlayerTurn ? "h hit   s stand   q quit"
            : phase == Phase::RoundOver ? "Enter next round   q quit" : "q quit";
        std::string dealerTotal = game.dealerHoleHidden() ? "?" : std::to_string(game.dealerHand().value());
        Elements sections;
        sections.push_back(text("BLACKJACK") | bold | color(Color::Yellow) | center);
        sections.push_back(separator());
        sections.push_back(hbox({text("Chips: " + std::to_string(game.chips())), filler(),
            text("Bet: " + std::to_string(phase == Phase::Betting ? selectedBet : game.bet()))}));
        sections.push_back(separator());
        if (phase != Phase::Betting && phase != Phase::GameOver) {
            sections.push_back(text("DEALER  (" + dealerTotal + ")") | bold);
            sections.push_back(drawHand(game.dealerHand(), game.dealerHoleHidden()) | center);
            sections.push_back(separator());
            sections.push_back(text("YOU  (" + std::to_string(game.playerHand().value()) + ")") | bold);
            sections.push_back(drawHand(game.playerHand(), false) | center);
        } else {
            sections.push_back(text(phase == Phase::GameOver ? "GAME OVER - out of chips" : "Place your bet to begin") | center);
        }
        sections.push_back(separator());
        std::string displayMessage = (phase == Phase::RoundOver)
            ? Blackjack::outcomeName(game.outcome()) : message;
        sections.push_back(text(displayMessage) | bold | center);
        sections.push_back(text(keys) | dim | center);
        return vbox(std::move(sections)) | border | size(WIDTH, GREATER_THAN, 48);
    });
    auto app = CatchEvent(renderer, [&](Event event) {
        if (event == Event::Character('q')) { screen.Exit(); return true; }
        Phase phase = game.phase();
        if (phase == Phase::Betting) {
            if (event == Event::Character('+') || event == Event::ArrowUp) {
                if (selectedBet < game.chips()) ++selectedBet;
                return true;
            }
            if (event == Event::Character('-') || event == Event::ArrowDown) {
                if (selectedBet > 1) --selectedBet;
                return true;
            }
            if (event == Event::Return) {
                if (!game.startRound(selectedBet)) message = "Not enough chips, adjust bet.";
                else message = "Your turn: hit or stand.";
                return true;
            }
        } else if (phase == Phase::PlayerTurn) {
            if (event == Event::Character('h')) { game.hit(); return true; }
            if (event == Event::Character('s')) { game.stand(); return true; }
        } else if (phase == Phase::RoundOver && event == Event::Return) {
            game.nextRound();
            if (game.chips() > 0 && selectedBet > game.chips()) selectedBet = game.chips();
            message = "Choose a bet and press Enter.";
            return true;
        }
        return false;
    });
    screen.Loop(app);
}
