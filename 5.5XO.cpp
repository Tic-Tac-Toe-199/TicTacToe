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

bool XOBoard55::is_win(const Player<char> &player) const {
    char s = player.get_symbol();
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
           if (i+2<5 && board[i][j]==s && board[i+1][j]==s && board[i+2][j]==s) {
               return true;
           }
           if (j+2<5&& board[i][j]==s && board[i][j+1]==s && board[i][j+2]==s) {
               return true;
           }
           if (i+2<5 && j+2<5 && board[i][j]==s && board [i+1][j+1]==s && board[i+2][j+2]==s) {
                return true;
           }
           if (i+2<5 && j-2>=0 && board[i][j]==s && board[i+1][j-1]==s && board[i+2][j-2]==s) {
                return true;
           }

        }
    }
    return false;
}

bool XOBoard55::is_draw(const Player<char>& player) const {
    return n_moves==24 && !is_win(player);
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

XOConsoleUI55::XOConsoleUI55() :ConsoleUI<char>(5) {}

array<shared_ptr<Player<char>>, 2> XOConsoleUI55:: setup_players() {
    auto create_player = [this](const string& label, char symbol) ->shared_ptr<Player<char>> {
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


