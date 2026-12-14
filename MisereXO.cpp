#include "MisereXO.h"
#include<limits>
using namespace std;
using namespace bgf;

misereboard::misereboard() : Board<char>(3,3,BLANK) {}
bool misereboard::update_board(const Move<char>& move) {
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
bool misereboard::undo_move(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }
    board[x][y] = BLANK;
    --n_moves;
    return true;
}
bool misereboard::is_win(const Player<char> &player) const{
    return false;
}
bool misereboard::is_draw(const Player<char>& player) const {
    return n_moves==9 && !is_lose(player);
}
bool misereboard::is_lose(const Player<char> &player) const {
    char s = player.get_symbol();
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
           if (i+2<3 && board[i][j]==s && board[i+1][j]==s && board[i+2][j]==s) {
               return true;
           }
           if (j+2<3&& board[i][j]==s && board[i][j+1]==s && board[i][j+2]==s) {
               return true;
           }
           if (i+2<3 && j+2<3 && board[i][j]==s && board [i+1][j+1]==s && board[i+2][j+2]==s) {
                return true;
           }
           if (i+2<3 && j-2>=0 && board[i][j]==s && board[i+1][j-1]==s && board[i+2][j-2]==s) {
                return true;
           }
        }
    }
    return false;
}
vector<Move<char>> misereboard :: get_valid_moves(char symbol) const {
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
misereConsoleUI::misereConsoleUI() :ConsoleUI<char>(3) {}
array<shared_ptr<Player<char>>, 2> misereConsoleUI:: setup_players() {
    auto create_player = [this](const string& label, char symbol) ->shared_ptr<Player<char>> {
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        switch (type) {
            case PlayerType::RANDOM:
                return make_shared<RandomPlayer<char>>(name, symbol);
            case PlayerType::AI:
                return make_shared<XOMinimaxPlayer>(name, symbol);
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
optional<Move<char>> misereConsoleUI:: get_human_move(const Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()<< "), enter x and y (0 to 2): ";
    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }
    return Move<char>(x, y, player.get_symbol());
}
std::unique_ptr<bgf::Board<char>> misereboard::clone() const {
    return std::make_unique<misereboard>(*this);
}