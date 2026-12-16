#include "FourInARow_Game.h"
#include <iostream>
#include <limits>

// ==================== FourInARowBoard ====================

FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    // Gravity rule: the cell must be the lowest empty one in its
    // column, so the cell below it is either outside the board
    // (bottom row) or already occupied.
    if (x != rows - 1 && board[x + 1][y] == BLANK) {
        return false;
    }

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool FourInARowBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] != s) {
                continue;
            }

            // Right: (i,j) (i,j+1) (i,j+2) (i,j+3)
            if (j + 3 < columns &&
                board[i][j + 1] == s && board[i][j + 2] == s && board[i][j + 3] == s) {
                return true;
            }

            // Down: (i,j) (i+1,j) (i+2,j) (i+3,j)
            if (i + 3 < rows &&
                board[i + 1][j] == s && board[i + 2][j] == s && board[i + 3][j] == s) {
                return true;
            }

            // Diagonal down-right
            if (i + 3 < rows && j + 3 < columns &&
                board[i + 1][j + 1] == s && board[i + 2][j + 2] == s && board[i + 3][j + 3] == s) {
                return true;
            }

            // Diagonal down-left
            if (i + 3 < rows && j - 3 >= 0 &&
                board[i + 1][j - 1] == s && board[i + 2][j - 2] == s && board[i + 3][j - 3] == s) {
                return true;
            }
        }
    }

    return false;
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == rows * columns && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const {
    return std::make_unique<FourInARowBoard>(*this);
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    // One move per column: the lowest empty cell in that column.
    for (int j = 0; j < columns; j++) {
        for (int i = rows - 1; i >= 0; i--) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
                break;
            }
        }
    }
    return moves;
}

// ==================== FourInARowConsoleUI ====================

FourInARowConsoleUI::FourInARowConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players() {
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
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    const bgf::Board<char>* board = player.get_board_ptr();

    while (true) {
        int column;
        std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
                  << "), enter column (0 to 6): ";

        if (!(std::cin >> column) || column < 0 || column > 6) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number between 0 and 6.";
            continue;
        }

        // Find where the mark will land: lowest empty cell in the column.
        int row = -1;
        for (int i = board->get_rows() - 1; i >= 0; i--) {
            if (board->get_cell(i, column) == ' ') {
                row = i;
                break;
            }
        }

        if (row == -1) {
            std::cout << "This column is full. Choose another column.";
            continue;
        }

        return bgf::Move<char>(row, column, player.get_symbol());
    }
}
