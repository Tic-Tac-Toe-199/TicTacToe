#include "Four_in_a_row.h"
#include <iostream>
#include <limits>
#include <algorithm>
using namespace std;
using namespace bgf;

FourInRowBoard::FourInRowBoard() : Board<char>(6 , 7, BLANK) {}

bool FourInRowBoard::update_board(const Move<char>& move) {
    int y = move.get_y();
    char smbl = move.get_symbol();
    if (y < 0 || y >= 7) {
        return false;
    }
    for (int i = 5; i >= 0; i--) {
        if (board[i][y] == BLANK) {
            board[i][y] = smbl;
            ++n_moves;
            return true;
        }
    }
    return false;
}

vector<Move<char>> FourInRowBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    for (int j = 0; j < 7; j++) {
        if (board[0][j] == BLANK) {
            moves.emplace_back(0, j, symbol);
        }
    }
    return moves;
}

unique_ptr<Board<char>> FourInRowBoard::clone() const {
    return make_unique<FourInRowBoard>(*this);
}

bool FourInRowBoard::undo_move(const Move<char>& move) {
    int y = move.get_y();
    char smbl = move.get_symbol();
    if (y < 0 || y >= 7) {
        return false;
    }
    for (int i = 0; i < 6; i++) {
        if (board[i][y] != BLANK) {

            if (board[i][y] != smbl) {
                return false;
            }
            board[i][y] = BLANK;
            --n_moves;
            return true;
        }
    }
    return false;
}

bool FourInRowBoard::detect_four_in_row(const Player<char> &player) const {
    char s = player.get_symbol();
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
          if (i<=2 && board[i][j]==s && board[i+1][j]==s && board[i+2][j]==s && board[i+3][j]==s) {
              return true;
          }
          if (j<=3 && board[i][j]==s && board[i][j+1]==s && board[i][j+2]==s && board[i][j+3]==s) {
              return true;
          }
          if (i>=3 && j<=3 && board[i][j]==s && board[i-1][j+1]==s && board[i-2][j+2]==s && board[i-3][j+3]==s ) {
              return true;
          }
          if (i<=2 && j<=3 && board[i][j]==s && board[i+1][j+1]==s && board[i+2][j+2]==s && board[i+3][j+3]==s) {
              return true;
          }
        }
    }
    return false;
}

bool FourInRowBoard::is_win(const Player<char> &player) const {
   return detect_four_in_row(player);

}

bool FourInRowBoard::is_draw(const Player<char> &player) const {
    if (n_moves==42 && !is_win(player)) {
        return true;
    }
    return false;
}

FourInRowMinimaxPlayer::FourInRowMinimaxPlayer(string name, char symbol)
    : Player<char>(move(name), symbol, PlayerType::AI) {
}

char FourInRowMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}
int FourInRowMinimaxPlayer::evaluate_board(const Board<char>& sim_board) const {

    int score = 0;
    char opponent = opponent_symbol();
    for (int i = 0; i < 6; i++) {
        if (sim_board.get_cell(i, 3) == this->symbol) {
            score += 6;
        }
        else if (sim_board.get_cell(i, 3) == opponent) {
            score -= 6;
        }
    }
    auto evaluate_window = [&](int ai_count, int opp_count, int empty_count) {

        if (ai_count == 4) score += 100000;
        else if (ai_count == 3 && empty_count == 1) score += 100;
        else if (ai_count == 2 && empty_count == 2) score += 10;

        if (opp_count == 4) score -= 100000;
        else if (opp_count == 3 && empty_count == 1) score -= 120;
        else if (opp_count == 2 && empty_count == 2) score -= 10;
    };
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j <= 3; j++) {
            int ai = 0, opp = 0, empty = 0;
            for (int k = 0; k < 4; k++) {
                char cell = sim_board.get_cell(i, j + k);
                if (cell == this->symbol) ai++;
                else if (cell == opponent) opp++;
                else empty++;
            }
            evaluate_window(ai, opp, empty);
        }
    }
    for (int i = 0; i <= 2; i++) {
        for (int j = 0; j < 7; j++) {
            int ai = 0, opp = 0, empty = 0;
            for (int k = 0; k < 4; k++) {
                char cell = sim_board.get_cell(i + k, j);

                if (cell == this->symbol) ai++;
                else if (cell == opponent) opp++;
                else empty++;
            }
            evaluate_window(ai, opp, empty);
        }
    }
    for (int i = 3; i < 6; i++) {
        for (int j = 0; j <= 3; j++) {
            int ai = 0, opp = 0, empty = 0;
            for (int k = 0; k < 4; k++) {
                char cell = sim_board.get_cell(i - k, j + k);
                if (cell == this->symbol) ai++;
                else if (cell == opponent) opp++;
                else empty++;
            }
            evaluate_window(ai, opp, empty);
        }
    }
    for (int i = 0; i <= 2; i++) {
        for (int j = 0; j <= 3; j++) {
            int ai = 0, opp = 0, empty = 0;
            for (int k = 0; k < 4; k++) {
                char cell = sim_board.get_cell(i + k, j + k);
                if (cell == this->symbol) ai++;
                else if (cell == opponent) opp++;
                else empty++;
            }
            evaluate_window(ai, opp, empty);
        }
    }
    return score;
}

int FourInRowMinimaxPlayer::minimax(Board<char>& sim_board, int depth,bool is_maximizing, int alpha, int beta) const {

    Player<char> self_probe(this->name, this->symbol, PlayerType::AI);
    Player<char> opp_probe("Opponent", opponent_symbol(), PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 100000 - depth;
    if (sim_board.is_win(opp_probe)) return -100000 + depth;
    if (sim_board.is_draw(self_probe)) return 0;
    if (depth == 5) {
        return evaluate_board(sim_board);
    }
    if (is_maximizing) {
        int best_score = numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, false, alpha, beta);
            sim_board.undo_move(move);
            best_score = max(best_score, score);
            alpha = max(alpha, best_score);
            if (beta <= alpha) {
                break;
            }
        }
        return best_score;
    }
    else {
        int best_score = numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, true, alpha, beta);
            sim_board.undo_move(move);
            best_score = min(best_score, score);
            beta = min(beta, best_score);
            if (beta <= alpha) {
                break;
            }
        }
        return best_score;
    }
}

optional<Move<char>> FourInRowMinimaxPlayer::choose_move() {

    const Board<char>* board = this->get_board_ptr();
    if (!board) return nullopt;
    unique_ptr<Board<char>> sim_board = board->clone();
    if (!sim_board) return nullopt;
    vector<Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return nullopt;
    int best_score = numeric_limits<int>::min();

    optional<Move<char>> best_move = nullopt;
    int alpha = numeric_limits<int>::min();
    int beta = numeric_limits<int>::max();

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 1, false, alpha, beta);
        sim_board->undo_move(move);
        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
        alpha = max(alpha, best_score);
    }
    return best_move;
}

FourInRowUI::FourInRowUI() : ConsoleUI<char>(3) {}
array<shared_ptr<Player<char>>, 2>
FourInRowUI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<Player<char>> {
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        switch (type) {
            case PlayerType::RANDOM:
                return make_shared<RandomPlayer<char>>(name, symbol);
            case PlayerType::AI:
                return make_shared<FourInRowMinimaxPlayer>(name, symbol);
            case PlayerType::HUMAN:
            default:
                return make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
        }
    };
    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<Move<char>> FourInRowUI::get_human_move(const Player<char>& player) {
    int y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << "), enter y (0 to 6): ";
    while (!(cin >> y) || y < 0 || y > 6) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid input. Please enter one number between 0 and 6: ";
    }
    return Move<char>(0, y, player.get_symbol());
}


void FourInRowUI::display_board_matrix(const vector<vector<char>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;
    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());
    cout << "\n    ";
    for (int j = 0; j < cols; ++j) {
        cout << string(cell_width / 2, ' ')
             << j
             << string(cell_width - cell_width / 2 - 1, ' ')
             << " |";
    }
    cout << "\n   " << string((cell_width + 2) * cols, '-') << "\n";
    for (int i = 0; i < rows; ++i) {
        cout << setw(2) << i << " |";
        for (int j = 0; j < cols; ++j)
            cout << setw(cell_width) << matrix[i][j] << " |";
        cout << "\n   " << string((cell_width + 2) * cols, '-') << "\n";
    }
    cout << endl;
}
