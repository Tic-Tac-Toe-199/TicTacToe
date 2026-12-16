#include "5.5XO.h"
using namespace std;
using namespace bgf;

XOBoard55::XOBoard55() : Board<char>(5,5,BLANK) {}

bool XOBoard55::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

int XOBoard55::countThrees(char s) const {
    int count = 0;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
           if (i+2<5 && board[i][j]==s && board[i+1][j]==s && board[i+2][j]==s) {
               count++;
           }
           if (j+2<5&& board[i][j]==s && board[i][j+1]==s && board[i][j+2]==s) {
               count++;
           }
           if (i+2<5 && j+2<5 && board[i][j]==s && board [i+1][j+1]==s && board[i+2][j+2]==s) {
                count++;
           }
           if (i+2<5 && j-2>=0 && board[i][j]==s && board[i+1][j-1]==s && board[i+2][j-2]==s) {
                count++;
           }

        }
    }
    return count;
}

bool XOBoard55::is_win(const Player<char> &player) const {
    if (n_moves < 24)
        return false;
    char s = player.get_symbol();
    char opponent = (s == 'X') ? 'O' : 'X';
    return countThrees(s) > countThrees(opponent);
}

bool XOBoard55::is_lose(const Player<char>& player) const {
    if (n_moves < 24)
        return false;
    char s = player.get_symbol();
    char opponent = (s == 'X') ? 'O' : 'X';
    return countThrees(s) < countThrees(opponent);

}

bool XOBoard55::is_draw(const Player<char>& player) const {
    return n_moves==24 && countThrees('X') == countThrees('O');;
}

unique_ptr<Board<char>> XOBoard55::clone() const {
    return make_unique<XOBoard55>(*this);
};

vector<Move<char>> XOBoard55 :: get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

bool XOBoard55:: undo_move(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

XOConsoleUI55::XOConsoleUI55() :ConsoleUI<char>(5) {}

array<shared_ptr<Player<char>>, 2> XOConsoleUI55:: setup_players() {
    auto create_player = [this](const string& label, char symbol) ->shared_ptr<Player<char>> {
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        switch (type) {
            case PlayerType::RANDOM:
                return make_shared<RandomPlayer<char>>(name, symbol);
            case PlayerType::AI:
                return make_shared<XOMinimaxPlayer55>(name, symbol);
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

optional<Move<char>> XOConsoleUI55:: get_human_move(const Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()<< "), enter x and y (0 to 4): ";

    while (!(cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return Move<char>(x, y, player.get_symbol());
}

XOMinimaxPlayer55::XOMinimaxPlayer55(string name, char symbol):Player<char>(move(name), symbol, PlayerType::AI) {}

char XOMinimaxPlayer55::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int XOMinimaxPlayer55::minimax(Board<char>& sim_board, int depth, bool is_maximizing, int alpha, int beta) const {
    Player<char> self_probe(this->name, this->symbol, PlayerType::AI);
    Player<char> opp_probe("Opponent", opponent_symbol(), PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_lose(self_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe)) return 0;
    if (depth >= 4) return 0;

    if (is_maximizing) {
        int best_score = numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, false, alpha, beta);
            sim_board.undo_move(move);
            best_score = max(best_score, score);
            alpha = max(alpha, best_score);
            if (beta <= alpha)
                break;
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
            if (beta <= alpha)
                break;
        }
        return best_score;
    }
}


optional<Move<char>> XOMinimaxPlayer55::choose_move() {
    const Board<char>* board = this->get_board_ptr();
    if (!board) return nullopt;

    unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return nullopt;

    vector<Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return nullopt;

    int best_score =numeric_limits<int>::min();
    optional<Move<char>> best_move = nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false,numeric_limits<int>::min(),numeric_limits<int>::max());
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

