#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// Memory Tic-Tac-Toe (Game 13)
// ----------------------------
// Normal 3x3 X-O rules, with ONE difference:
// every mark is HIDDEN as soon as it is played.
// The board keeps the real X/O values inside it (so win/draw
// checks work normally), but what the players SEE is all '?'.
//
// The hiding is done in the Board itself, in get_display_matrix(),
// NOT in the UI. That is exactly why the framework has this function.

class MemoryBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    MemoryBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    // Returns a copy of the board where every PLAYED cell is '?'
    // (empty cells stay empty), so the players can see where marks
    // were played but must remember whether each one is X or O.
    std::vector<std::vector<char>> get_display_matrix() const override;
};

class MemoryConsoleUI : public bgf::ConsoleUI<char> {
public:
    MemoryConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
