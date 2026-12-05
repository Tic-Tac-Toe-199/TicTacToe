#include "MemoryBoard.h"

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
