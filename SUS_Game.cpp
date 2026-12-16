#include "SUS_Game.h"
#include <iostream>
#include <limits>

// ==================== SUSBoard ====================

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

int SUSBoard::count_sus_lines(int x, int y) const {
    int count = 0;

    // The 8 lines of the board, checked one by one.
    // A line counts only if it is S-U-S AND passes through (x, y),
    // because we only want lines created by the move just played.

    // Rows
    for (int i = 0; i < 3; i++) {
        if (x == i && board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S') {
            count++;
        }
    }

    // Columns
    for (int j = 0; j < 3; j++) {
        if (y == j && board[0][j] == 'S' && board[1][j] == 'U' && board[2][j] == 'S') {
            count++;
        }
    }

    // Main diagonal (0,0) (1,1) (2,2)
    if (x == y && board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') {
        count++;
    }

    // Other diagonal (0,2) (1,1) (2,0)
    if (x + y == 2 && board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') {
        count++;
    }

    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = move.get_symbol();
    ++n_moves;

    // Add the points of any S-U-S line this move completed.
    int points = count_sus_lines(x, y);
    if (move.get_symbol() == 'S') {
        score_s += points;
    } else {
        score_u += points;
    }

    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    // Take back the points this move had added, then clear the cell.
    int points = count_sus_lines(x, y);
    if (board[x][y] == 'S') {
        score_s -= points;
    } else {
        score_u -= points;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    // Nobody wins before the board is full.
    if (n_moves != 9) {
        return false;
    }
    if (player.get_symbol() == 'S') {
        return score_s > score_u;
    }
    return score_u > score_s;
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && score_s == score_u;
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== SUSConsoleUI ====================

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
            // No smart AI for this game yet, AI choice plays random.
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player S", 'S'),
        create_player("Player U", 'U')
    };
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    // Show the current score before asking for the move.
    const SUSBoard* sus_board = dynamic_cast<const SUSBoard*>(player.get_board_ptr());
    if (sus_board != nullptr) {
        std::cout << "\nScore: S = " << sus_board->get_score_s()
                  << " , U = " << sus_board->get_score_u();
    }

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
