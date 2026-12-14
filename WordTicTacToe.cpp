#include "WordTicTacToe.h"
using namespace std;
using namespace bgf;

WordBoard::WordBoard():Board<char>(3,3,BLANK) {
    loadDic();
}
void WordBoard::loadDic() {
    ifstream file("dic.txt");
    string word;
    while (file >> word) {
        dic.insert(word);
    }
    file.close();
}

bool WordBoard::update_board(const Move<char>& move) {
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

bool WordBoard::is_win(const Player<char> &player) const {
    for (int i = 0; i < 3; i++) {
        string horizontal;
        horizontal += board[i][0];
        horizontal += board[i][1];
        horizontal += board[i][2];
        string reversed = horizontal;
        reverse(reversed.begin(), reversed.end());
        if (dic.count(horizontal)||dic.count(reversed)) {
            return true;
        }
    }
    for (int i = 0; i < 3; i++) {
        string vertical;
        vertical += board[0][i];
        vertical += board[1][i];
        vertical += board[2][i];
        string reversed = vertical;
        reverse(reversed.begin(), reversed.end());
        if (dic.count(vertical)||dic.count(reversed)) {
            return true;
        }
    }

    string diagonalToRight = "";
    diagonalToRight += board[0][0];
    diagonalToRight += board[1][1];
    diagonalToRight += board[2][2];
    string reversed = diagonalToRight;
    reverse(reversed.begin(), reversed.end());
    if (dic.count(diagonalToRight)||dic.count(reversed)) {
        return true;
    }

    string diagonalToLeft = "";
    diagonalToLeft += board[0][2];
    diagonalToLeft += board[1][1];
    diagonalToLeft += board[2][0];
    reversed = diagonalToLeft;
    reverse(reversed.begin(), reversed.end());
    if (dic.count(diagonalToLeft)||dic.count(reversed)) {
        return true;
    }
    return false;
}

bool WordBoard::is_draw(const Player<char>& player) const {
    return n_moves==9 && !is_win(player);
}

bool WordBoard::undo_move(const Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

unique_ptr<Board<char>> WordBoard::clone() const {
    return make_unique<WordBoard>(*this);
};

vector<Move<char>> WordBoard :: get_valid_moves(char symbol) const {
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

WordRandomPlayer::WordRandomPlayer(string name) : RandomPlayer <char>(name, ' ') {}
optional<Move<char>> WordRandomPlayer::choose_move() {
    const Board<char>* board = this->get_board_ptr();
    if (!board) return nullopt;

    vector<Move<char>> moves = board->get_valid_moves(this->symbol);
    if (moves.empty()) return nullopt;

    uniform_int_distribution<int> dist(0, static_cast<int>(moves.size()) - 1);
    Move<char> selected=moves[dist(rng)];

    uniform_int_distribution<int> letterDist(0, 25);
    char letter = 'A' + letterDist(rng);

    return Move<char>(selected.get_x(),selected.get_y(), letter);

}

WordMinimaxPlayer::WordMinimaxPlayer(string name, char symbol): Player<char>(move(name), symbol, PlayerType::AI) {}
int WordMinimaxPlayer::minimax(Board<char>& sim_board, int depth,bool is_maximizing, int alpha, int beta) const {
    Player<char> probe(this->name, this->symbol, PlayerType::AI);
    if (sim_board.is_win(probe)) {
        return is_maximizing ? -10 + depth : 10 - depth;
    }
    if (sim_board.is_draw(probe)) {
        return 0;
    }
    if (depth >= 2) {
        return 0;
    }

    vector<Move<char>> cells = sim_board.get_valid_moves(' ');
    if (is_maximizing) {
        int best_score = numeric_limits<int>::min();
        for (const auto& cell : cells) {
            for (char letter = 'A'; letter <= 'Z'; letter++) {
                Move<char> move(cell.get_x(), cell.get_y(), letter);
                sim_board.update_board(move);
                int score = minimax(sim_board, depth + 1, false, alpha, beta);
                sim_board.undo_move(move);
                best_score = max(best_score, score);
                alpha = max(alpha, best_score);
                if (beta <= alpha) {
                    break;
                }
            }
            if (beta <= alpha) {
                break;
            }
        }
        return best_score;
    }
    else {
        int best_score = numeric_limits<int>::max();
        for (const auto& cell : cells) {
            for (char letter = 'A'; letter <= 'Z'; letter++) {
                Move<char> move(cell.get_x(), cell.get_y(), letter);
                sim_board.update_board(move);
                int score = minimax(sim_board, depth + 1, true, alpha, beta);
                sim_board.undo_move(move);
                best_score = min(best_score, score);
                beta = min(beta, best_score);
                if (beta <= alpha) {
                    break;
                }
            }
            if (beta <= alpha) {
                break;
            }
        }
        return best_score;
    }
}

optional<Move<char>> WordMinimaxPlayer::choose_move() {
    const Board<char>* board = this->get_board_ptr();
    if (!board) return nullopt;

    unique_ptr<Board<char>> sim_board = board->clone();
    if (!sim_board) return nullopt;

    vector<Move<char>> cells = sim_board->get_valid_moves('A');
    if (cells.empty()) return nullopt;

    int best_score = numeric_limits<int>::min();
    optional<Move<char>> best_move = nullopt;

    for (const auto& cell : cells) {
        for (char letter = 'A'; letter <= 'Z'; letter++) {
            Move<char> move(cell.get_x(), cell.get_y(), letter);
            sim_board->update_board(move);
            int score = minimax(*sim_board,1, false,numeric_limits<int>::min(),numeric_limits<int>::max());
            sim_board->undo_move(move);
            if (score > best_score) {
                best_score = score;
                best_move = move;
            }
        }
    }
    return best_move;
}

WordConsoleUI::WordConsoleUI() :ConsoleUI<char>(3) {}
array<shared_ptr<Player<char>>, 2> WordConsoleUI:: setup_players() {
    auto create_player = [this](const string& label, char symbol) ->shared_ptr<Player<char>> {
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        switch (type) {
            case PlayerType::RANDOM:
                return make_shared<WordRandomPlayer>(name);
            case PlayerType::AI:
                return make_shared<WordMinimaxPlayer>(name, symbol);
            case PlayerType::HUMAN:
            default:
                return make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player 1", '1'),
        create_player("Player 2", '2')
    };
}

optional<Move<char>> WordConsoleUI:: get_human_move(const Player<char>& player) {
    int x, y;
    char letter;
    cout << "\n" << player.get_name() <<  ", enter x and y (0 to 2): ";

    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    cout << "Enter the letter: ";
    cin >> letter;
    letter = toupper(letter);

    return Move<char>(x, y, letter);
}