#include "Numerical.h"
#include <iostream>
#include <limits>
#include <algorithm>
#include <iomanip>
using namespace std;
using namespace bgf;

NumericalTicTacToeBoard::NumericalTicTacToeBoard(): Board<int>(3, 3, BLANK) {}

bool NumericalTicTacToeBoard::is_number_used(int number) const {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == number) {
                return true;
            }
        }
    }
    return false;
}

bool NumericalTicTacToeBoard::got_a_15() const {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] + board[i][1] + board[i][2] == 15) {
            return true;
        }
        if (board[0][i] + board[1][i] + board[2][i] == 15) {
            return true;
        }
    }
    if (board[0][0] + board[1][1] + board[2][2] == 15) {
        return true;
    }
    if (board[0][2] + board[1][1] + board[2][0] == 15) {
        return true;
    }
    return false;
}


vector<int> NumericalTicTacToeBoard::get_available_numbers(int player_symbol) const {
    vector<int> available_numbers;
    int start = (player_symbol == 'O') ? 1 : 2;
    for (int i = start; i <= 9; i += 2) {
        if (!is_number_used(i)) {
            available_numbers.push_back(i);
        }
    }
    return available_numbers;
}


bool NumericalTicTacToeBoard::update_board(const Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int number = move.get_symbol();
    if (!in_bounds(x, y)) {
        return false;
    }
    if (board[x][y] != BLANK) {
        return false;
    }
    if (number < 1 || number > 9 || is_number_used(number)) {
        return false;
    }
    if ((n_moves % 2 == 0 && number % 2 == 0) ||
        (n_moves % 2 != 0 && number % 2 != 0)) {
        return false;
        }
    board[x][y] = number;
    ++n_moves;
    return true;
}

bool NumericalTicTacToeBoard::is_win(const Player<int> &player) const {
    return got_a_15();
}

bool NumericalTicTacToeBoard::is_draw(const Player<int> &player) const {
    if (n_moves==9 && !got_a_15()) {
        return true;
    }
    return false;
}

vector<Move<int>> NumericalTicTacToeBoard::get_valid_moves(int player_symbol) const {
    vector<Move<int>> moves;

    vector<int> available_numbers = get_available_numbers(player_symbol);

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == BLANK) {
                for (int number : available_numbers) {
                    moves.push_back(Move<int>(i, j, number));
                }
            }
        }
    }

    return moves;
}

NumericalTicTacToeUI::NumericalTicTacToeUI() : ConsoleUI<int>(3) {}
array<shared_ptr<Player<int>>, 2>
NumericalTicTacToeUI::setup_players() {
    auto create_player = [this](const string& label, int symbol) -> shared_ptr<Player<int>> {
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        switch (type) {
            case PlayerType::RANDOM:
                return make_shared<RandomPlayer<int>>(name, symbol);

            case PlayerType::HUMAN:
            default:
                return make_shared<Player<int>>(name, symbol, PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player O", 'O'),
        create_player("Player E", 'E')
    };
}

optional<Move<int>> NumericalTicTacToeUI::get_human_move(const Player<int>& player) {
    int x, y, number;
    cout << "\n" << player.get_name() << " ("
      << static_cast<char>(player.get_symbol())
      << "), enter x and y (0 to 2) and your number: ";
    while (!(cin >> x >> y >> number) ||
           x < 0 || x > 2 || y < 0 || y > 2 ||
           number < 1 || number > 9) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter x, y (0 to 2) and a number (1 to 9): ";
           }
    return Move<int>(x, y, number);
}

void NumericalTicTacToeUI::display_board_matrix(const vector<vector<int>>& matrix) const {
    cout << "\n      0     1     2\n";
    cout << "   +-----+-----+-----+\n";
    for (int i = 0; i < 3; i++) {
        cout << " " << i << " |";
        for (int j = 0; j < 3; j++) {
            if (matrix[i][j] == ' ') {
                cout << "  .  |";
            }
            else {
                cout << setw(3) << matrix[i][j] << "  |";
            }
        }
        cout << "\n   +-----+-----+-----+\n";
    }
    cout << endl;
}