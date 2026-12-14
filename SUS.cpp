#include "SUS.h"
#include <iostream>
#include <limits>
#include <algorithm>
using namespace std;
using namespace bgf;

SUSBoard::SUSBoard() : Board<char>(3, 3, BLANK) {}

int SUSBoard::sus_counter(const Move<char> &move) const {
    int counter = 0;
    int x = move.get_x();
    int y = move.get_y();

        if (board[x][0]=='S'&&board[x][1]=='U'&&board[x][2]=='S') {
            counter++;
        }
        if (board[0][y]=='S'&&board[1][y]=='U'&&board[2][y]=='S') {
            counter++;
        }
        if (x==y) {
            if (board[0][0]=='S'&&board[1][1]=='U'&&board[2][2]=='S') {
                counter++;
            }
        }
        if (x+y==2) {
            if (board[0][2]=='S'&&board[1][1]=='U'&&board[2][0]=='S') {
                counter++;
            }
        }
    return counter;
}

bool SUSBoard::update_board(const Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();
    char smbl = move.get_symbol();
    if (smbl=='S'||smbl=='U') {
        if (!in_bounds(x, y) || board[x][y] != BLANK) {
            return false;
        }
        board[x][y] = smbl;
        ++n_moves;
        int score=0;
        score+=sus_counter(move);
        if (smbl == 'S') {
            S_Score+=score;
        }
        else if (smbl == 'U') {
            U_Score+=score;
        }
        return true;
    }
    return false;
}

bool SUSBoard::is_win(const Player<char> &player) const {
    char x = player.get_symbol();
    if (n_moves==9) {
        if (x=='S'&& S_Score>U_Score) {
            return true;
        }
        if (x=='U'&& S_Score<U_Score) {
            return true;
        }
    }
    return false;
}

bool SUSBoard::is_draw(const Player<char> &player) const {
    if (n_moves==9 && S_Score==U_Score) {
        return true;
    }
    return false;
}

bool SUSBoard::is_lose(const Player<char> &player) const {
    if (n_moves==9 && !is_win(player) && !is_draw(player)) {
        return true;
    }
    return false;
}
vector<Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
SUSUI::SUSUI() : ConsoleUI<char>(3) {}
array<shared_ptr<Player<char>>, 2>
SUSUI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<Player<char>> {
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        switch (type) {
            case PlayerType::RANDOM:
                return make_shared<RandomPlayer<char>>(name, symbol);
            case PlayerType::AI:
                return make_shared<SUSMinimaxPlayer>(name, symbol);
            case PlayerType::HUMAN:
            default:
                return make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
        }
    };
    return {
        create_player("Player S", 'S'),
        create_player("Player U", 'U')
    };
}
optional<Move<char>> SUSUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << "), enter x and y (0 to 2): ";
    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }
    return Move<char>(x, y, player.get_symbol());
}
unique_ptr<Board<char>> SUSBoard::clone() const {
    return make_unique<SUSBoard>(*this);
}
bool SUSBoard::undo_move(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char smbl = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != smbl) {
        return false;
    }
    int score = sus_counter(move);
    if (smbl == 'S') {
        S_Score -= score;
    }
    else if (smbl == 'U') {
        U_Score -= score;
    }
    else {
        return false;
    }
    board[x][y] = BLANK;
    --n_moves;
    return true;
}
SUSMinimaxPlayer::SUSMinimaxPlayer(string name, char symbol)
    : Player<char>(move(name), symbol, PlayerType::AI) {
}

char SUSMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'S') ? 'U' : 'S';
}

int SUSMinimaxPlayer::minimax(Board<char>& sim_board, int depth, bool is_maximizing) const {
    Player<char> self_probe(this->name, this->symbol, PlayerType::AI);
    Player<char> opp_probe("Opponent", opponent_symbol(), PlayerType::HUMAN);
    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe)) return 0;
    if (is_maximizing) {
        int best_score = numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        int best_score = numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

optional<Move<char>> SUSMinimaxPlayer::choose_move() {
    const Board<char>* board = this->get_board_ptr();
    if (!board) return nullopt;
    unique_ptr<Board<char>> sim_board = board->clone();
    if (!sim_board) return nullopt;
    vector<Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return nullopt;
    int best_score = numeric_limits<int>::min();
    optional<Move<char>> best_move = nullopt;
    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);
        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}


