#include "Tests.hpp"
#include "Blackjack.hpp"
#include <iostream>
#include <stdexcept>
#include <initializer_list>
#include <string>
#include <vector>

namespace {
int passed = 0;
int failed = 0;
void check(const std::string& label, bool success) {
    std::cout << (success ? "PASS: " : "FAIL: ") << label << '\n';
    if (success) ++passed; else ++failed;
}
Card card(int rank, int suit = 0) { return Card(suit * 13 + rank); }
Hand hand(std::initializer_list<Card> cards) {
    Hand h;
    for (const auto& c : cards) h.addCard(c);
    return h;
}
Deck stack(std::initializer_list<Card> cards) { return Deck(std::vector<Card>(cards)); }
}

int runTests() {
    passed = 0; failed = 0;
    // 0=A, 1=2, ..., 9=10, 10=J, 11=Q, 12=K.
    Hand natural = hand({card(0), card(12)});
    check("A+K = 21", natural.value() == 21);
    check("A+K two cards is natural", natural.size() == 2 && natural.value() == 21);
    Hand soft17 = hand({card(0), card(5)});
    check("A+6 = soft 17", soft17.value() == 17 && soft17.isSoft());
    Hand hard17 = hand({card(0), card(5), card(9)});
    check("A+6+10 = hard 17", hard17.value() == 17 && !hard17.isSoft());
    check("A+A+9 = 21", hand({card(0), card(0,1), card(8)}).value() == 21);
    check("K+Q+5 busts", hand({card(12), card(11), card(4)}).value() == 25);
    check("10 counts as ten", hand({card(9),card(1)}).value() == 12);
    Hand h;
    check("Empty hand value zero", h.value() == 0);
    bool threw = false;
    try { (void)h.at(0); } catch (const std::out_of_range&) { threw = true; }
    check("Hand index out of range throws", threw);
    h.addCard(card(7)); h.clear();
    check("Hand clear removes cards", h.size() == 0);

    Blackjack invalid;
    check("Hit during betting returns false", !invalid.hit());
    check("Hit during betting changes nothing", invalid.phase() == Phase::Betting && invalid.chips() == 100);
    check("Stand during betting returns false", !invalid.stand());
    check("Reject zero bet", !invalid.startRound(0));
    check("Reject unaffordable bet", !invalid.startRound(101));
    check("Reject negative bet", !invalid.startRound(-1));
    check("Next round during betting rejected", !invalid.nextRound());

    // Order: player, dealer, player, dealer, dealer hit card(s).
    Blackjack softDealer(stack({card(9),card(0),card(7),card(5),card(2)}));
    check("Start soft 17 round", softDealer.startRound(10));
    check("Hole card hidden during turn", softDealer.dealerHoleHidden());
    check("Dealer stands on soft 17", softDealer.stand() && softDealer.dealerHand().size() == 2);
    check("Hole card revealed after stand", !softDealer.dealerHoleHidden());
    Blackjack dealer16(stack({card(9),card(8),card(7),card(6),card(1)}));
    dealer16.startRound(10); dealer16.stand();
    check("Dealer hits on 16", dealer16.dealerHand().size() == 3);
    check("Dealer reaches 18", dealer16.dealerHand().value() == 18);

    Blackjack playerBJ(stack({card(0),card(7),card(12),card(5)}));
    playerBJ.startRound(10);
    check("Player natural pays 3:2 on 10", playerBJ.chips() == 115);
    check("Player natural round immediately over", playerBJ.phase() == Phase::RoundOver && playerBJ.outcome() == Outcome::PlayerBlackjack);
    check("Hit after natural rejected", !playerBJ.hit());
    check("Next round returns to betting", playerBJ.nextRound() && playerBJ.phase() == Phase::Betting);

    Blackjack bothBJ(stack({card(0),card(0,1),card(12),card(11)}));
    bothBJ.startRound(10);
    check("Both naturals push", bothBJ.outcome() == Outcome::Push && bothBJ.chips() == 100);
    Blackjack dealerBJ(stack({card(8),card(0),card(7),card(12)}));
    dealerBJ.startRound(10);
    check("Dealer-only natural wins", dealerBJ.outcome() == Outcome::DealerWin && dealerBJ.chips() == 90);
    Blackjack bust(stack({card(12),card(1),card(7),card(5),card(11)}));
    bust.startRound(10); bust.hit();
    check("Player bust ends round", bust.outcome() == Outcome::PlayerBust && bust.phase() == Phase::RoundOver);
    check("Cannot stand after bust", !bust.stand());
    Blackjack win(stack({card(9),card(7),card(8),card(8)}));
    win.startRound(10); win.stand();
    check("Normal win pays 1:1", win.outcome() == Outcome::PlayerWin && win.chips() == 110);
    Blackjack push(stack({card(9),card(8),card(7),card(8)}));
    push.startRound(10); push.stand();
    check("Equal totals push", push.outcome() == Outcome::Push && push.chips() == 100);
    Blackjack dealerBust(stack({card(9),card(8),card(7),card(6),card(9)}));
    dealerBust.startRound(10); dealerBust.stand();
    check("Dealer bust pays 1:1", dealerBust.outcome() == Outcome::DealerBust && dealerBust.chips() == 110);
    Blackjack broke(stack({card(12),card(9),card(1),card(8)}), 10);
    broke.startRound(10); broke.stand(); broke.nextRound();
    check("Zero chips ends game", broke.phase() == Phase::GameOver);
    std::cout << "\n" << passed << " passed, " << failed << " failed.\n";
    return failed == 0 ? 0 : 1;
}
