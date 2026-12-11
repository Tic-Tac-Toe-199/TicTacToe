#include "BoardGame_Framework.h"
#include "Pyramid.h"



PyramidBoard::PyramidBoard(): bgf::Board<char>(3,5,BLANK) {
    board[0][0]=UNPLAYABLE;
    board[0][1]=UNPLAYABLE;
    board[0][3]=UNPLAYABLE;
    board[0][4]=UNPLAYABLE;
    board[1][0]=UNPLAYABLE;
    board[1][4]=UNPLAYABLE;
}

bool PyramidBoard::JustWon(char symbol) const {
    if ((board[0][2]==symbol&&board[1][2]==symbol&&board[2][2]==symbol)||(board[1][1]==symbol&&board[1][2]==symbol&&board[1][3]==symbol)||(board[2][0]==symbol&&board[2][1]==symbol&&board[2][2]==symbol)||(board[2][1]==symbol&&board[2][2]==symbol&&board[2][3]==symbol)||(board[2][2]==symbol&&board[2][3]==symbol&&board[2][4]==symbol)||(board[0][2]==symbol&&board[1][3]==symbol&&board[2][4]==symbol)||(board[0][2]==symbol&&board[1][1]==symbol&&board[2][0]==symbol)) {
        return true;
    }
    return false;
}

bool PyramidBoard::is_win(const bgf::Player<char> &player) const {
    return JustWon(player.get_symbol());
}

bool PyramidBoard::is_draw(const bgf::Player<char> &player) const {
    return n_moves==9&&!is_win(player);
}

bool PyramidBoard::update_board(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();
    if (!in_bounds(x,y)||board[x][y] != BLANK|| symbol == BLANK||board[x][y] ==UNPLAYABLE||symbol == UNPLAYABLE) {
        return false;
    }
    board[x][y] = symbol;
    ++n_moves;
    return true;
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

PyramidConsoleUI::PyramidConsoleUI() : ConsoleUI<char>(5) {}

std::optional<bgf::Move<char> > PyramidConsoleUI::get_human_move(const bgf::Player<char> &player) {
    int x,y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << "), enter X , Y  (X is 0 to 2) (Y is 0 to 4): ";
    while (!(std::cin >> x >> y) || x<0 || x>2 || y<0 || y>4) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Invalid input. Please enter X (0-2) and Y (0-4): ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
std::array<std::shared_ptr<bgf::Player<char> >, 2> PyramidConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType Type = prompt_player_type(label);

        switch (Type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char>>(name, symbol,bgf::PlayerType::HUMAN);
        }
    };
    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}
