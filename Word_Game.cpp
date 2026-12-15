#include "Word_Game.h"
#include <iostream>
#include <fstream>

using namespace std;

WordBoard::WordBoard() : bgf::Board<char>(3, 3, ' ') {
    // بنفتح ملف القاموس ونقرأ الكلمات نحطها في الفيكتور
    ifstream file("dic.txt");
    string w;
    while (file >> w) {
        // نحول الحروف لكابيتال عشان المقارنة تبقى مظبوطة
        for (int i = 0; i < w.size(); i++) {
            if (w[i] >= 'a' && w[i] <= 'z') {
                w[i] = w[i] - 32;
            }
        }
        words.push_back(w);
    }
    file.close();
}

// دالة بتدور على الكلمة في الفيكتور
bool WordBoard::check_word(string w) const {
    for (int i = 0; i < words.size(); i++) {
        if (words[i] == w) {
            return true;
        }
    }
    return false;
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = move.get_symbol();

    // لو الحرف سمول نحوله كابيتال
    if (letter >= 'a' && letter <= 'z') {
        letter = letter - 32;
    }

    // نتأكد إن الخانة جوه البورد وفاضية وإن المدخل حرف إنجليزي
    if (!in_bounds(x, y) || board[x][y] != ' ' || letter < 'A' || letter > 'Z') {
        return false;
    }

    board[x][y] = letter;
    n_moves++;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>& player) const {
    string w = "";

    // 1. بنشيك على الصفوف (أفقي)
    for (int i = 0; i < 3; i++) {
        w = "";
        w += board[i][0];
        w += board[i][1];
        w += board[i][2];
        if (check_word(w)) return true;
    }

    // 2. بنشيك على الأعمدة (رأسي)
    for (int j = 0; j < 3; j++) {
        w = "";
        w += board[0][j];
        w += board[1][j];
        w += board[2][j];
        if (check_word(w)) return true;
    }

    // 3. بنشيك على القطر الأول
    w = "";
    w += board[0][0];
    w += board[1][1];
    w += board[2][2];
    if (check_word(w)) return true;

    // 4. بنشيك على القطر التاني
    w = "";
    w += board[0][2];
    w += board[1][1];
    w += board[2][0];
    if (check_word(w)) return true;

    return false;
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 9 && !is_win(player));
}

vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                for (char c = 'A'; c <= 'Z'; c++) {
                    moves.push_back(bgf::Move<char>(i, j, c));
                }
            }
        }
    }
    return moves;
}

WordUI::WordUI() : bgf::ConsoleUI<char>(3) {
}

array<shared_ptr<bgf::Player<char>>, 2> WordUI::setup_players() {
    array<shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { '1', '2' };

    for (int i = 0; i < 2; i++) {
        string label = (i == 0) ? "Player 1" : "Player 2";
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

optional<bgf::Move<char>> WordUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    cout << player.get_name() << ", enter row (0-2), col (0-2), and a letter (A-Z): ";
    while (!(cin >> x >> y >> letter)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input! Enter row, col, and a letter: ";
    }
    return bgf::Move<char>(x, y, letter);
}