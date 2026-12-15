#pragma once
#include "BoardGame_Framework.h"
#include <vector>
#include <array>
#include <memory>
#include <string>

using namespace std;

class WordBoard : public bgf::Board<char> {
private:
    vector<string> words; // ?????? ???? ????? ??? ????? ???????

public:
    WordBoard();

    bool check_word(string w) const;
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class WordUI : public bgf::ConsoleUI<char> {
public:
    WordUI();
    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
