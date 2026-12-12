#include "Four_in_a_row.h"
#include <iostream>
#include <limits>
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

FourInRowUI::FourInRowUI() : ConsoleUI<char>(3) {}
array<shared_ptr<Player<char>>, 2>
FourInRowUI::setup_players() {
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
