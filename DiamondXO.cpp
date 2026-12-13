#include "DiamondXO.h"
#include "XO_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
DiamondBoard::DiamondBoard()
    : bgf::Board<char>(9, 9, BLANK) {
}
bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int i = move.get_i();
    int j = move.get_j();
    char sym = move.get_symbol();
    if (!in_bounds(i,j) || board[i][j] != BLANK) {
        return false;
    }
    if(i==8 || j==0 || i==0 || j==8|| (i==1&&j==3) || (i==1&&j==1) || (i==1&&j==2) || (i==1&&j==6) || (i==1&&j==7)|| (i==2&&j==2)|| (i==2&&j==1)|| (i==2&&j==7)|| (i==5&&j==7)|| (i==6&&j==1)|| (i==6&&j==7)|| (i==7&&j==5)|| (i==7&&j==1)|| (i==7&&j==2)|| (i==7&&j==3)|| (i==7&&j==6)|| (i==7&&j==7)|| (i==3&&j==1)|| (i==5&&j==1)|| (i==6&&j==2)|| (i==1&&j==5)|| (i==6&&j==6)|| (i==3&&j==7)|| (i==2&&j==6)){
        return false;
    }
    board[i][j] = sym;
    ++n_moves;
    return true;
}
bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int i = move.get_i();
    int j = move.get_j();
    if (!in_bounds(i,j) || board[i][j] == BLANK) {
        return false;
    }
    if(i==8 || j==0 || i==0 || j==8|| (i==1&&j==3) || (i==1&&j==1) || (i==1&&j==2) || (i==1&&j==6) || (i==1&&j==7)|| (i==2&&j==2)|| (i==2&&j==1)|| (i==2&&j==7)|| (i==5&&j==7)|| (i==6&&j==1)|| (i==6&&j==7)|| (i==7&&j==5)|| (i==7&&j==1)|| (i==7&&j==2)|| (i==7&&j==3)|| (i==7&&j==6)|| (i==7&&j==7)|| (i==3&&j==1)|| (i==5&&j==1)|| (i==6&&j==2)|| (i==1&&j==5)|| (i==6&&j==6)|| (i==3&&j==7)|| (i==2&&j==6)){
        return false;
    }
    board[i][j] = BLANK;
    --n_moves;
    return true;
}
bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    int z= 0,w= 0,f= 0,e= 0,k= 0,r = 0,a=0,b=0;
    for (int i = 0; i <9; i++) {
        for (int j = 0; j <9; j++) {
            if (board[i][j]) {
                if (!(i==8 || j==0 || i==0 || j==8|| (i==1&&j==3) || (i==1&&j==1) || (i==1&&j==2) || (i==1&&j==6) || (i==1&&j==7)|| (i==2&&j==2)|| (i==2&&j==1)|| (i==2&&j==7)|| (i==5&&j==7)|| (i==6&&j==1)|| (i==6&&j==7)|| (i==7&&j==5)|| (i==7&&j==1)|| (i==7&&j==2)|| (i==7&&j==3)|| (i==7&&j==6)|| (i==7&&j==7)|| (i==3&&j==1)|| (i==5&&j==1)|| (i==6&&j==2)|| (i==1&&j==5)|| (i==6&&j==6)|| (i==3&&j==7)|| (i==2&&j==6))){
                    if ((i+3<9 && board[i][j]==s && board[i+1][j]==s && board[i+2][j]==s && board[i+3][j]==s) || (i+2<9 && i>0 && board[i][j]==s && board[i+1][j]==s && board[i+2][j]==s && board[i-1][j]==s) ||(i+1<9 && i-2>=0 && board[i][j]==s && board[i+1][j]==s && board[i-2][j]==s && board[i-1][j]==s) ||(i-3>=0 && board[i][j]==s && board[i-1][j]==s && board[i-2][j]==s && board[i-3][j]==s)) {
                        z=1;
                    }
                    if ((j+3<9 && board[i][j]==s && board[i][j+1]==s && board[i][j+2]==s && board[i][j+3]==s) || (j+2<9 && j>0 && board[i][j]==s && board[i][j+1]==s && board[i][j+2]==s && board[i][j-1]==s) ||(j+1<9 && j-2>=0 && board[i][j]==s && board[i][j+1]==s && board[i][j-1]==s && board[i][j-2]==s) ||(j-3>=0 && board[i][j]==s && board[i][j-1]==s && board[i][j-2]==s && board[i][j-3]==s)) {
                        w=1;
                    }
                    if ((j+3<9 && i+3<9 && board[i][j]==s && board[i+1][j+1]==s && board[i+2][j+2]==s && board[i+3][j+3]==s) || (j+2<9 && j>0 && i+2<9 && i>0 && board[i][j]==s && board[i+1][j+1]==s && board[i+2][j+2]==s && board[i-1][j-1]==s) ||(j+1<9 && j-2>=0 && i+1<9 && i-2>=0 && board[i][j]==s && board[i+1][j+1]==s && board[i-1][j-1]==s && board[i-2][j-2]==s) ||( i-3>=0 && j-3>=0 && board[i][j]==s && board[i-1][j-1]==s && board[i-2][j-2]==s && board[i-3][j-3]==s)) {
                        f=1;
                    }
                    if ((i+3<9 && j-3>=0 && board[i][j]==s && board[i+1][j-1]==s && board[i+2][j-2]==s && board[i+3][j-3]==s) || (i+2<9 && j-2>=0 && j+1<9 && i-1>=0 &&  board[i][j]==s && board[i+1][j-1]==s && board[i+2][j-2]==s && board[i-1][j+1]==s) ||(i+1<9 && i-2>=0 && j+2<9 && j-1>=0 && board[i][j]==s && board[i+1][j-1]==s && board[i-1][j+1]==s && board[i-2][j+2]==s) ||(i-3>=0 && j+3<9 && board[i][j]==s && board[i-1][j+1]==s && board[i-2][j+2]==s && board[i-3][j+3]==s)) {
                        a=1;
                    }
                    if ((i+2<9 &&  board[i][j]==s && board[i+1][j]==s && board[i+2][j]==s ) || (i+1<9 && i-1>=0 &&  board[i][j]==s && board[i+1][j]==s && board[i-1][j]==s) ||(i-2>=0 && board[i][j]==s && board[i-2][j]==s && board[i-1][j]==s)) {
                        e=1;
                    }
                    if ((i+2<9 && j+2<9 && board[i][j]==s && board[i+1][j+1]==s && board[i+2][j+2]==s ) || (i+1<9 && i-1>=0 && j+1<9 && j-1>=0 && board[i][j]==s && board[i+1][j+1]==s && board[i-1][j-1]==s) ||(i-2>=0 && j-2>=0 && board[i][j]==s && board[i-2][j-2]==s && board[i-1][j-1]==s)) {
                        k=1;
                    }
                    if ((j+2<9 && board[i][j]==s && board[i][j+1]==s && board[i][j+2]==s ) || (j+1<9 && j-1>=0 && board[i][j]==s && board[i][j+1]==s && board[i][j-1]==s) ||(j-2>=0 && board[i][j]==s && board[i][j-2]==s && board[i][j-1]==s)) {
                        r=1;
                    }
                    if ((i+2<9 && j-2>=0 && board[i][j]==s && board[i+1][j-1]==s && board[i+2][j-2]==s ) || (i+1<9 && j-1>=0 && j+1<9 && i-1>=0 &&  board[i][j]==s && board[i+1][j-1]==s  && board[i-1][j+1]==s) ||(i-2>=0 && j+2<9 && board[i][j]==s && board[i-1][j+1]==s && board[i-2][j+2]==s) ) {
                        b=1;
                    }
                    if ((z==1 && k==1) ||(z==1 && r==1) ||(z==1 && b==1) ) {
                        return true;
                    }
                    if ((w==1 && e==1) ||(w==1 && k==1) ||(w==1 && b==1)||(a==1 && e==1) ) {
                        return true;
                    }
                    if ((f==1 && e==1) ||(f==1 && r==1) ||(a==1 && f==1) ||(a==1 && r==1) ) {
                        return true;
                    }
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
            if(!(i==8 || j==0 || i==0 || j==8|| (i==1&&j==3) || (i==1&&j==1) || (i==1&&j==2) || (i==1&&j==6) || (i==1&&j==7)|| (i==2&&j==2)|| (i==2&&j==1)|| (i==2&&j==7)|| (i==5&&j==7)|| (i==6&&j==1)|| (i==6&&j==7)|| (i==7&&j==5)|| (i==7&&j==1)|| (i==7&&j==2)|| (i==7&&j==3)|| (i==7&&j==6)|| (i==7&&j==7)|| (i==3&&j==1)|| (i==5&&j==1)|| (i==6&&j==2)|| (i==1&&j==5)|| (i==6&&j==6)|| (i==3&&j==7)|| (i==2&&j==6))){
               if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
            }
        }
    }
    return moves;
}
DiamondXOConsoleUI::DiamondXOConsoleUI()
    : bgf::ConsoleUI<char>(9) {
}
std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondXOConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<XOMinimaxPlayer>(name, symbol);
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
        << "), enter i and j (0 to 8): ";
    while (!(std::cin >> i >> j) || i < 0 || i > 8 || j < 0 || j > 8 || i==8 || j==0 || i==0 || j==8|| (i==1&&j==3) || (i==1&&j==1) || (i==1&&j==2) || (i==1&&j==6) || (i==1&&j==7)|| (i==2&&j==2)|| (i==2&&j==1)|| (i==2&&j==7)|| (i==5&&j==7)|| (i==6&&j==1)|| (i==6&&j==7)|| (i==7&&j==5)|| (i==7&&j==1)|| (i==7&&j==2)|| (i==7&&j==3)|| (i==7&&j==6)|| (i==7&&j==7)|| (i==3&&j==1)|| (i==5&&j==1)|| (i==6&&j==2)|| (i==1&&j==5)|| (i==6&&j==6)|| (i==3&&j==7)|| (i==2&&j==6)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 8: ";
    }
    return bgf::Move<char>(i, j, player.get_symbol());
}


