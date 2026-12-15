#include "Diamond_Game.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>

namespace {
    struct LineSegment {
        int dir;
        std::vector<std::pair<int, int>> cells;
    };
}

// ==================== DiamondBoard ====================

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(5, 5, BLOCKED) {
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            if (is_inside_diamond(i, j)) {
                board[i][j] = BLANK;
            }
        }
    }
}

bool DiamondBoard::is_inside_diamond(int x, int y) const {
    return std::abs(x - 2) + std::abs(y - 2) <= 2;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || !is_inside_diamond(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || !is_inside_diamond(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    // 4 directions: Horizontal, Vertical, Main Diagonal, Anti-Diagonal
    const int dx[4] = { 0, 1, 1,  1 };
    const int dy[4] = { 1, 0, 1, -1 };

    std::vector<LineSegment> lines_of_3;
    std::vector<LineSegment> lines_of_4;

    for (int d = 0; d < 4; ++d) {
        for (int r = 0; r < 5; ++r) {
            for (int c = 0; c < 5; ++c) {
                std::vector<std::pair<int, int>> run3;
                for (int k = 0; k < 3; ++k) {
                    int nr = r + k * dx[d];
                    int nc = c + k * dy[d];
                    if (in_bounds(nr, nc) && board[nr][nc] == s) {
                        run3.emplace_back(nr, nc);
                    } else {
                        break;
                    }
                }
                if (run3.size() == 3) {
                    lines_of_3.push_back({ d, run3 });
                }

                std::vector<std::pair<int, int>> run4;
                for (int k = 0; k < 4; ++k) {
                    int nr = r + k * dx[d];
                    int nc = c + k * dy[d];
                    if (in_bounds(nr, nc) && board[nr][nc] == s) {
                        run4.emplace_back(nr, nc);
                    } else {
                        break;
                    }
                }
                if (run4.size() == 4) {
                    lines_of_4.push_back({ d, run4 });
                }
            }
        }
    }

    // Must have one line of 3 and one line of 4 in different directions sharing at most 1 cell
    for (const auto& l3 : lines_of_3) {
        for (const auto& l4 : lines_of_4) {
            if (l3.dir == l4.dir) continue;

            int shared_cells = 0;
            for (const auto& p3 : l3.cells) {
                for (const auto& p4 : l4.cells) {
                    if (p3 == p4) {
                        ++shared_cells;
                    }
                }
            }

            if (shared_cells <= 1) {
                return true;
            }
        }
    }

    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 13 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(13 - n_moves);

    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== DiamondAIPlayer ====================

DiamondAIPlayer::DiamondAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char DiamondAIPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int DiamondAIPlayer::evaluate(const bgf::Board<char>& sim_board) const {
    int score = 0;
    const auto& mat = sim_board.get_board_matrix();
    char opp = opponent_symbol();

    // Favor central diamond cells (more intersecting lines of 3 and 4)
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            int centrality = 4 - (std::abs(i - 2) + std::abs(j - 2));
            if (mat[i][j] == this->symbol) score += centrality;
            else if (mat[i][j] == opp) score -= centrality;
        }
    }
    return score;
}

int DiamondAIPlayer::minimax(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 1000 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 1000;
    if (sim_board.is_draw(self_probe)) return 0;
    if (depth >= MAX_DEPTH) return evaluate(sim_board);

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, alpha, beta, false));
            sim_board.undo_move(move);

            alpha = std::max(alpha, best_score);
            if (beta <= alpha) break;
        }
        return best_score;
    } else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, alpha, beta, true));
            sim_board.undo_move(move);

            beta = std::min(beta, best_score);
            if (beta <= alpha) break;
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> DiamondAIPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== DiamondConsoleUI ====================

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::AI:
                return std::make_shared<DiamondAIPlayer>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 4, inside the diamond): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}