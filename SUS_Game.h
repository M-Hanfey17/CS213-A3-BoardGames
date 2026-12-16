#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// SUS Tic-Tac-Toe (Game 1)
// ------------------------
// Board is 3x3. Player 1 always plays 'S', Player 2 always plays 'U'.
// Every time a player completes an "S-U-S" line (row / column /
// diagonal), he scores 1 point. One move can complete two lines
// at once and score 2 points.
// The game ends when the board is full. The player with more
// points wins; equal points is a draw.

class SUSBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    int score_s = 0;   // points of the 'S' player
    int score_u = 0;   // points of the 'U' player

    // How many complete S-U-S lines pass through cell (x, y)?
    int count_sus_lines(int x, int y) const;

public:
    SUSBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int get_score_s() const { return score_s; }
    int get_score_u() const { return score_u; }
};

class SUSConsoleUI : public bgf::ConsoleUI<char> {
public:
    SUSConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
