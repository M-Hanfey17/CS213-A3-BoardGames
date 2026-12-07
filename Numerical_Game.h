#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// Numerical Tic-Tac-Toe (Game 9)
// ------------------------------
// Board is 3x3 and stores numbers (int), not X/O.
// Empty cell = 0.
// Player 1 plays ODD  numbers only: 1, 3, 5, 7, 9
// Player 2 plays EVEN numbers only: 2, 4, 6, 8
// Each number can be used only once in the whole game.
// A player wins when he completes a line (row / column / diagonal)
// whose 3 numbers add up to exactly 15.
//
// Trick we use with the framework:
// Player 1's "symbol" is 1 (= odd) and Player 2's "symbol" is 0 (= even).
// The symbol here is NOT what is written on the board.
// What is written on the board is the number inside the Move itself.

class NumericalBoard : public bgf::Board<int> {
private:
    static constexpr int BLANK = 0;

    bool is_used(int number) const;   // is this number already on the board?

public:
    NumericalBoard();

    bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;

    std::unique_ptr<bgf::Board<int>> clone() const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};

class NumericalConsoleUI : public bgf::ConsoleUI<int> {
public:
    NumericalConsoleUI();

    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};
