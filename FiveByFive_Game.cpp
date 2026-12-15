#include "FiveByFive_Game.h"
#include <iostream>

using namespace std;

FiveByFiveBoard::FiveByFiveBoard() : bgf::Board<char>(5, 5, ' ') {
}

// دالة بتعد اللاعب معاه كام 3 في صف واحد
int FiveByFiveBoard::count_lines(char sym) const {
    int count = 0;

    // 1. بنعد الصفوف (أفقي)
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == sym && board[i][j + 1] == sym && board[i][j + 2] == sym) {
                count++;
            }
        }
    }

    // 2. بنعد الأعمدة (رأسي)
    for (int j = 0; j < 5; j++) {
        for (int i = 0; i < 3; i++) {
            if (board[i][j] == sym && board[i + 1][j] == sym && board[i + 2][j] == sym) {
                count++;
            }
        }
    }

    // 3. بنعد القطر الرئيسي (من فوق شمال لتحت يمين)
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == sym && board[i + 1][j + 1] == sym && board[i + 2][j + 2] == sym) {
                count++;
            }
        }
    }

    // 4. بنعد القطر العكسي (من فوق يمين لتحت شمال)
    for (int i = 0; i < 3; i++) {
        for (int j = 2; j < 5; j++) {
            if (board[i][j] == sym && board[i + 1][j - 1] == sym && board[i + 2][j - 2] == sym) {
                count++;
            }
        }
    }

    return count;
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    // نتأكد إن المكان جوه البورد وفاضي، وإننا لسه مخلصناش الـ 24 حركة
    if (!in_bounds(x, y) || board[x][y] != ' ' || n_moves >= 24) {
        return false;
    }

    board[x][y] = sym;
    n_moves++;
    return true;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false; // محدش بيكسب غير بعد 24 حركة

    char p1 = player.get_symbol();
    char p2 = (p1 == 'X') ? 'O' : 'X';

    return count_lines(p1) > count_lines(p2);
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;

    char p1 = player.get_symbol();
    char p2 = (p1 == 'X') ? 'O' : 'X';

    return count_lines(p1) < count_lines(p2);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;

    char p1 = player.get_symbol();
    char p2 = (p1 == 'X') ? 'O' : 'X';

    return count_lines(p1) == count_lines(p2);
}

vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    if (n_moves >= 24) return moves;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == ' ') {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}

FiveByFiveUI::FiveByFiveUI() : bgf::ConsoleUI<char>(3) {
}

array<shared_ptr<bgf::Player<char>>, 2> FiveByFiveUI::setup_players() {
    array<shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; i++) {
        string label = (i == 0) ? "Player 1 (X)" : "Player 2 (O)";
        string name = prompt_player_name(label);

        int choice;
        cout << "Choose " << label << " type (1. Human, 2. Random Computer): ";
        while (!(cin >> choice) || (choice != 1 && choice != 2)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid! Enter 1 or 2: ";
        }

        if (choice == 2) {
            players[i] = make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
        else {
            players[i] = make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}

optional<bgf::Move<char>> FiveByFiveUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    cout << player.get_name() << " (" << player.get_symbol() << "), enter row and col (0 to 4): ";
    while (!(cin >> x >> y)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input! Enter two numbers (0 to 4): ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}