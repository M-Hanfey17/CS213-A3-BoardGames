#pragma once
#include "BoardGame_Framework.h"
#include <vector>
#include <array>
#include <memory>

using namespace std;

class FiveByFiveBoard : public bgf::Board<char> {
public:
    FiveByFiveBoard();

    int count_lines(char sym) const;
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FiveByFiveUI : public bgf::ConsoleUI<char> {
public:
    FiveByFiveUI();
    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
