#include "Pyramid_Game.h"
#include <iostream>
#include <limits>

// ==================== PyramidBoard ====================

PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, ' ') {
    // قفل الخانات الـ 6 اللي بره الهرم
    board[0][0] = board[0][1] = board[0][3] = board[0][4] = '#';
    board[1][0] = board[1][4] = '#';
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    // التأكد إن الإحداثيات جوه الحدود والخانة فاضية (ليست '#' ولا محجوزة)
    if (!in_bounds(x, y) || board[x][y] != ' ') {
        return false;
    }

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();

    // الـ 4 خطوط الأفقية
    if (board[1][1] == sym && board[1][2] == sym && board[1][3] == sym) return true;
    if (board[2][0] == sym && board[2][1] == sym && board[2][2] == sym) return true;
    if (board[2][1] == sym && board[2][2] == sym && board[2][3] == sym) return true;
    if (board[2][2] == sym && board[2][3] == sym && board[2][4] == sym) return true;

    // الخط الرأسي الأوسط
    if (board[0][2] == sym && board[1][2] == sym && board[2][2] == sym) return true;

    // القطر الأيسر والقطر الأيمن
    if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym) return true;
    if (board[0][2] == sym && board[1][3] == sym && board[2][4] == sym) return true;

    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 9 && !is_win(player));
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (board[r][c] == ' ') {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (in_bounds(x, y) && board[x][y] != ' ' && board[x][y] != '#') {
        board[x][y] = ' ';
        n_moves--;
        return true;
    }
    return false;
}

// ==================== PyramidConsoleUI ====================

PyramidConsoleUI::PyramidConsoleUI()
    : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        int choice;

        std::cout << "Choose " << label << " type (1 = Human, 2 = Random Computer): ";
        while (!(std::cin >> choice) || (choice != 1 && choice != 2)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1 or 2: ";
        }

        if (choice == 2) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (x y): ";

    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
