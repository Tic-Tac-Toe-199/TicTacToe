#include "DiamondXO.h"
#include <algorithm>
#include <iostream>
#include <limits>
DiamondBoard::DiamondBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}
bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int i = move.get_x();
    int j = move.get_y();
    char sym = move.get_symbol();
    if (!in_bounds(i,j) || board[i][j] != BLANK) {
        return false;
    }
    board[i][j] = sym;
    ++n_moves;
    return true;
}
bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int i = move.get_x();
    int j = move.get_y();
    if (!in_bounds(i,j) || board[i][j] == BLANK) {
        return false;
    }
    board[i][j] = BLANK;
    --n_moves;
    return true;
}
bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    int z= 0,w= 0,f= 0,e= 0,k= 0,r = 0,a=0,b=0;
    for (int i = 0; i <5; i++) {
        for (int j = 0; j <5; j++) {
            if (board[i][j]==s) {
                if ((i+3<5 && board[i][j]==s && board[i+1][j]==s && board[i+2][j]==s && board[i+3][j]==s) || (i+2<5 && i>0 && board[i][j]==s && board[i+1][j]==s && board[i+2][j]==s && board[i-1][j]==s) ||(i+1<5 && i-2>=0 && board[i][j]==s && board[i+1][j]==s && board[i-2][j]==s && board[i-1][j]==s) ||(i-3>=0 && board[i][j]==s && board[i-1][j]==s && board[i-2][j]==s && board[i-3][j]==s)) {
                    z=1;
                }
                if ((j+3<5 && board[i][j]==s && board[i][j+1]==s && board[i][j+2]==s && board[i][j+3]==s) || (j+2<5 && j>0 && board[i][j]==s && board[i][j+1]==s && board[i][j+2]==s && board[i][j-1]==s) ||(j+1<5 && j-2>=0 && board[i][j]==s && board[i][j+1]==s && board[i][j-1]==s && board[i][j-2]==s) ||(j-3>=0 && board[i][j]==s && board[i][j-1]==s && board[i][j-2]==s && board[i][j-3]==s)) {
                    w=1;
                }
                if ((j+3<5 && i+3<5 && board[i][j]==s && board[i+1][j+1]==s && board[i+2][j+2]==s && board[i+3][j+3]==s) || (j+2<5 && j>0 && i+2<5 && i>0 && board[i][j]==s && board[i+1][j+1]==s && board[i+2][j+2]==s && board[i-1][j-1]==s) ||(j+1<5 && j-2>=0 && i+1<5 && i-2>=0 && board[i][j]==s && board[i+1][j+1]==s && board[i-1][j-1]==s && board[i-2][j-2]==s) ||( i-3>=0 && j-3>=0 && board[i][j]==s && board[i-1][j-1]==s && board[i-2][j-2]==s && board[i-3][j-3]==s)) {
                    f=1;
                }
                if ((i+3<5 && j-3>=0 && board[i][j]==s && board[i+1][j-1]==s && board[i+2][j-2]==s && board[i+3][j-3]==s) || (i+2<5 && j-2>=0 && j+1<5 && i-1>=0 &&  board[i][j]==s && board[i+1][j-1]==s && board[i+2][j-2]==s && board[i-1][j+1]==s) ||(i+1<5 && i-2>=0 && j+2<5 && j-1>=0 && board[i][j]==s && board[i+1][j-1]==s && board[i-1][j+1]==s && board[i-2][j+2]==s) ||(i-3>=0 && j+3<5 && board[i][j]==s && board[i-1][j+1]==s && board[i-2][j+2]==s && board[i-3][j+3]==s)) {
                    a=1;
                }
                if ((i+2<5 &&  board[i][j]==s && board[i+1][j]==s && board[i+2][j]==s ) || (i+1<5 && i-1>=0 &&  board[i][j]==s && board[i+1][j]==s && board[i-1][j]==s) ||(i-2>=0 && board[i][j]==s && board[i-2][j]==s && board[i-1][j]==s)) {
                    e=1;
                }
                if ((i+2<5 && j+2<5 && board[i][j]==s && board[i+1][j+1]==s && board[i+2][j+2]==s ) || (i+1<5 && i-1>=0 && j+1<5 && j-1>=0 && board[i][j]==s && board[i+1][j+1]==s && board[i-1][j-1]==s) ||(i-2>=0 && j-2>=0 && board[i][j]==s && board[i-2][j-2]==s && board[i-1][j-1]==s)) {
                    k=1;
                }
                if ((j+2<5 && board[i][j]==s && board[i][j+1]==s && board[i][j+2]==s ) || (j+1<5 && j-1>=0 && board[i][j]==s && board[i][j+1]==s && board[i][j-1]==s) ||(j-2>=0 && board[i][j]==s && board[i][j-2]==s && board[i][j-1]==s)) {
                    r=1;
                }
                if ((i+2<5 && j-2>=0 && board[i][j]==s && board[i+1][j-1]==s && board[i+2][j-2]==s ) || (i+1<5 && j-1>=0 && j+1<5 && i-1>=0 &&  board[i][j]==s && board[i+1][j-1]==s  && board[i-1][j+1]==s) ||(i-2>=0 && j+2<5 && board[i][j]==s && board[i-1][j+1]==s && board[i-2][j+2]==s) ) {
                    b=1;
                }
                if ((z==1 && k==1) ||(z==1 && r==1) ||(z==1 && b==1) ) {
                    return true;
                }
                if ((w==1 && e==1) ||(w==1 && k==1) ||(w==1 && b==1)||(a==1 && e==1)||(a==1 && k==1) ) {
                    return true;
                }
                if ((f==1 && e==1) ||(f==1 && r==1) ||(a==1 && r==1)||(b==1 && f==1) ) {
                    return true;
                }
            }
        }
    }
    return false;
}
bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 25 && !is_win(player);
}
std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
             if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

DiamondXOConsoleUI::DiamondXOConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}
std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondXOConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<DiamondAIPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };
    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}
std::optional<bgf::Move<char>> DiamondXOConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int i, j;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter i and j (0 to 4): ";
    while (!(std::cin >> i >> j) || i < 0 || i > 4 || j < 0 || j > 4){
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }
    return bgf::Move<char>(i, j, player.get_symbol());
}
DiamondAIPlayer::DiamondAIPlayer(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>> DiamondAIPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    auto valid_moves = board->get_valid_moves(this->symbol);
    if (valid_moves.empty()) return std::nullopt;

    char opp_symbol = (this->symbol == 'X') ? 'O' : 'X';
    for (const auto& m : valid_moves) {
        DiamondBoard temp = dynamic_cast<const DiamondBoard&>(*board);
        temp.update_board(m);
        if (temp.is_win(*this)) return m;
    }
    bgf::Player<char> opp("opp", opp_symbol, bgf::PlayerType::HUMAN);
    for (const auto& m : valid_moves) {
        DiamondBoard temp = dynamic_cast<const DiamondBoard&>(*board);
        bgf::Move<char> opp_move(m.get_x(), m.get_y(), opp_symbol);
        temp.update_board(opp_move);
        if (temp.is_win(opp)) return m;
    }
    for (const auto& m : valid_moves) {
        if (m.get_x() == 2 && m.get_y() == 2) return m;
    }
    return valid_moves[rand() % valid_moves.size()];
}


