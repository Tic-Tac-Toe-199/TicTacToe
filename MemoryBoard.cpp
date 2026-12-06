#include "MemoryBoard.h"
#include <limits>
#include <iostream>
#include <optional>

MemoryBoard::MemoryBoard() : bgf::Board<char>(3,3,BLANK) {}

bool MemoryBoard::update_board(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();
    if (!in_bounds(x,y)||board[x][y] != BLANK|| symbol == BLANK) {
        return false;
    }
    board[x][y] = symbol;
    ++n_moves;
    return true;
}

bool MemoryBoard::is_win(const bgf::Player<char> &player) const {
    char symbol = player.get_symbol();
    for (int x = 0; x < 3; ++x) {
        if ((board[x][0]==symbol && board[x][1]==symbol && board[x][2]==symbol)||(board[0][x]==symbol&&board[1][x]==symbol&&board[2][x]==symbol)) {
            return true;
        }
    }

        if ((board[0][0]==symbol && board[1][1]==symbol && board[2][2]==symbol)||(board[0][2]==symbol&&board[1][1]==symbol&&board[2][0]==symbol)) {
            return true;
    }
    return false;
}
bool MemoryBoard::is_draw(const bgf::Player<char> &player) const {
    return n_moves == 9 &&!is_win(player);

}
std::vector<std::vector<char>>MemoryBoard:: get_display_matrix() const {
    std::vector<std::vector<char>> displayed=board;
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            if(displayed[i][j] == 'X' || displayed[i][j] == 'O'){
                displayed[i][j] = '#';
            }
        }
    }
    return displayed;
}
std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
MemoryBoardConsoleUI::MemoryBoardConsoleUI()
    :ConsoleUI<char>(3) {
}
std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryBoardConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
           /* case bgf::PlayerType::AI:
                return std::make_shared<XOMinimaxPlayer>(name, symbol);a
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
            */
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>>MemoryBoardConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}