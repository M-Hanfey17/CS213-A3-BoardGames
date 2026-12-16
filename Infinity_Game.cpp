#include "Infinity_Game.h"
#include <iostream>
#include <limits>

// ================= InfinityBoard =================

InfinityBoard::InfinityBoard() : bgf::Board<char>(3, 3, ' ') {}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    // التأكد إن المكان جوه البورد وفاضي
    if (!in_bounds(x, y) || board[x][y] != ' ') {
        return false;
    }

    // وضع العلامة الجديدة وتسجيل مكانها في الطابور
    board[x][y] = sym;
    move_history.push({ x, y });
    ++n_moves;

    // لو بقى فيه أكتر من 6 علامات على البورد، امسح أقدم علامة
    if (move_history.size() > 6) {
        std::pair<int, int> oldest = move_history.front();
        move_history.pop();
        board[oldest.first][oldest.second] = ' ';
        --n_moves;
    }

    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    // فحص الصفوف والأعمدة
    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    // فحص القطرين
    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    // اللعبة لا تنتهي بالتعادل أبداً لأن أقدم الحركات تختفي باستمرار
    return false;
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == ' ') {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ================= InfinityConsoleUI =================

InfinityConsoleUI::InfinityConsoleUI()
    : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        int type_choice;

        std::cout << "Choose " << label << " type (1 = Human, 2 = Random Computer): ";
        while (!(std::cin >> type_choice) || (type_choice != 1 && type_choice != 2)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1 or 2: ";
        }

        if (type_choice == 2) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
