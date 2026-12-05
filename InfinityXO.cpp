#include "BoardGame_Framework.h"
#include "InfinityXO.h"
#include <limits>
#include <optional>
#include <string>
using namespace std;
using namespace bgf;

InfinityXOBoard::InfinityXOBoard() : Board<char>(3, 3, BLANK) {}
bool InfinityXOBoard::justWon(char symbol) const {
    for (int i = 0; i < 3; i++) {
        if ((board[i][0]==symbol&&board[i][1]==symbol&&board[i][2]==symbol)||
            (board[0][i]==symbol&&board[1][i]==symbol&&board[2][i]==symbol)) {
            return true;
        }
    }
    if ((board[0][0]==symbol&&board[1][1]==symbol&&board[2][2]==symbol)||
            (board[0][2]==symbol&&board[1][1]==symbol&&board[2][0]==symbol)) {
        return true;
    }
    return false;
}

void InfinityXOBoard::deleteOldestMove() {
    Move<char> oldestMove = movesHistory.front();
    int x = oldestMove.get_x();
    int y = oldestMove.get_y();
    board[x][y] = BLANK;
    movesHistory.pop_front();
    n_moves--;
}

bool InfinityXOBoard::update_board(const Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    ++totalMoves;
    movesHistory.push_back(move);
    if (justWon(sym)) {
        return true;
    }
    if (totalMoves > 6) {
       deleteOldestMove();
    }
   return true;
}

bool InfinityXOBoard::is_win(const Player<char>& player) const {
     return justWon(player.get_symbol());
}

bool InfinityXOBoard::is_draw(const Player<char> &player) const {
    return false;
}
vector<Move<char>> InfinityXOBoard::get_valid_moves(char symbol) const {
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
InfinityXOUI::InfinityXOUI() : ConsoleUI<char>(3) {}
array<shared_ptr<Player<char>>, 2>
InfinityXOUI::setup_players() {
        auto create_player = [this](const string& label, char symbol) -> shared_ptr<Player<char>> {
            string name = prompt_player_name(label);
            PlayerType type = prompt_player_type(label);

            switch (type) {
                case PlayerType::RANDOM:
                    return make_shared<RandomPlayer<char>>(name, symbol);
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
optional<Move<char>> InfinityXOUI::get_human_move(const Player<char>& player) {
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
