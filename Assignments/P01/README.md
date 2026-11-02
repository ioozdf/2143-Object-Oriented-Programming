# Blackjack - Terminal Card Game (P01)

## Game selected
Blackjack. Start with 100 chips, bet an amount from 1 to your available chips, and play against the dealer.

## Build (Windows, MSYS2 UCRT64)
Open the `starter` folder in VS Code and in its PowerShell terminal run:

```powershell
$env:Path = "C:\msys64\ucrt64\bin;C:\msys64\usr\bin;" + $env:Path
cmake -S . -B build -G Ninja
cmake --build build
```

## Run

```powershell
.\build\game.exe --text
.\build\game.exe --test
.\build\game.exe
```

* `--text` is an ASCII-only console game; enter a bet and choose H (hit) or S (stand).
* `--test` prints PASS/FAIL for Blackjack rules and returns nonzero on a failure.
* With no flags, FTXUI starts. Use `+` / `-` (or Up / Down) to change bet, Enter to deal, H to hit, S to stand, Enter for the next round, Q to quit.

## Rules
Aces count as 11, or 1 to avoid busting. Face cards and tens count as 10. A natural blackjack wins 3:2, ties push, and ordinary wins pay 1:1. The dealer hits through 16 and stands on 17 including soft 17. The dealer's hole card stays hidden until their turn or natural blackjack check.

## OOP structure
`Hand` owns a vector of `Card` objects. `Blackjack` owns the deck and two hands and enforces its `Phase` rules without any input or output. `ConsoleView` and `TuiView` both inherit from `GameView`, take a `Blackjack&`, and display the same game through separate interfaces. `main.cpp` chooses the view using a `std::unique_ptr<GameView>`.

## Tests
`src/Tests.cpp` checks hand scores, soft/hard totals, busts, natural payouts, pushes, dealer soft-17, dealer hit on 16, and invalid phase transitions. Stacked decks make rule tests reproducible.

## Card/Deck changes
None. The project uses the instructor-supplied Card and Deck classes.

## Screenshots
### Milestone 0: Toolchain Check
![Milestone 0 Screenshot](Milestone0.png)

### Milestone 2: Blackjack Game
![Blackjack TUI Screenshot](Blackjack_TUI.png)
## Known limitations
No extra-credit double down, split, or persistent score file. If a test or display fails on the target machine, document it here after checking the results.
