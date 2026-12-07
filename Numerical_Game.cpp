#include "Numerical_Game.h"
#include <iostream>
#include <limits>

// ==================== NumericalBoard ====================

NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, BLANK) {
}

bool NumericalBoard::is_used(int number) const {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == number) {
                return true;
            }
        }
    }
    return false;
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int number = move.get_symbol();   // in this game the "symbol" IS the number

    if (!in_bounds(x, y)) return false;        // outside the board
    if (board[x][y] != BLANK) return false;    // cell not empty
    if (number < 1 || number > 9) return false; // number must be 1..9
    if (is_used(number)) return false;          // number played before

    board[x][y] = number;
    ++n_moves;
    return true;
}

bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    // A line wins if it is FULL (no zeros) and its sum is 15.
    // We do not check whose numbers they are: the GameEngine asks
    // is_win() about the player who just moved, and a line of 15
    // can only have been completed by his last move.

    // Rows and columns
    for (int i = 0; i < 3; i++) {
        int row_sum = board[i][0] + board[i][1] + board[i][2];
        int col_sum = board[0][i] + board[1][i] + board[2][i];

        if (board[i][0] != 0 && board[i][1] != 0 && board[i][2] != 0 && row_sum == 15) {
            return true;
        }
        if (board[0][i] != 0 && board[1][i] != 0 && board[2][i] != 0 && col_sum == 15) {
            return true;
        }
    }

    // Main diagonal
    if (board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0 &&
        board[0][0] + board[1][1] + board[2][2] == 15) {
        return true;
    }

    // Other diagonal
    if (board[0][2] != 0 && board[1][1] != 0 && board[2][0] != 0 &&
        board[0][2] + board[1][1] + board[2][0] == 15) {
        return true;
    }

    return false;
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>(*this);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    // symbol here is the player's marker: 1 = odd player, 0 = even player.
    // A valid move = (any empty cell) x (any unused number of his parity).
    std::vector<bgf::Move<int>> moves;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] != BLANK) continue;

            for (int number = 1; number <= 9; number++) {
                if (symbol == 1 && number % 2 == 0) continue;  // odd player: skip even numbers
                if (symbol == 0 && number % 2 == 1) continue;  // even player: skip odd numbers
                if (is_used(number)) continue;

                moves.emplace_back(i, j, number);
            }
        }
    }
    return moves;
}

// ==================== NumericalConsoleUI ====================

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int marker) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
            // Part 1 has no smart AI for this game yet,
            // so AI choice falls back to a random player for now.
            return std::make_shared<bgf::RandomPlayer<int>>(name, marker);
        }
        return std::make_shared<bgf::Player<int>>(name, marker, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player 1 (Odd numbers)", 1),   // marker 1 = odd
        create_player("Player 2 (Even numbers)", 0)   // marker 0 = even
    };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int x, y, number;
    bool odd_player = (player.get_symbol() == 1);

    std::cout << "\n" << player.get_name()
              << (odd_player ? " (Odd: 1 3 5 7 9)" : " (Even: 2 4 6 8)")
              << ", enter x, y and your number: ";

    while (true) {
        if (!(std::cin >> x >> y >> number)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter x, y and number: ";
            continue;
        }
        if (x < 0 || x > 2 || y < 0 || y > 2 || number < 1 || number > 9) {
            std::cout << "Out of range. x,y must be 0 to 2 and number 1 to 9: ";
            continue;
        }
        if (odd_player && number % 2 == 0) {
            std::cout << "You play ODD numbers only. Try again: ";
            continue;
        }
        if (!odd_player && number % 2 == 1) {
            std::cout << "You play EVEN numbers only. Try again: ";
            continue;
        }
        break;  // everything is fine
    }

    return bgf::Move<int>(x, y, number);
}
