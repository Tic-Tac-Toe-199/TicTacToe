
#ifndef ASSIGNMENT_OOP_BOARDGAMES_FOUR_IN_A_ROW_H
#define ASSIGNMENT_OOP_BOARDGAMES_FOUR_IN_A_ROW_H
#include "BoardGame_Framework.h"
#include <vector>
#include <optional>
#include <array>
#include <memory>

using namespace std;
using namespace bgf;

class FourInRowBoard : public Board<char> {
private:
    static constexpr char BLANK = ' ';
    bool detect_four_in_row(const Player<char>& player) const;
    bool undo_move(const Move<char>& move) override;
    unique_ptr<Board<char>> clone() const override;
    public:
    FourInRowBoard();
    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};

class FourInRowMinimaxPlayer : public Player<char> {
private:
    char opponent_symbol() const;
    int evaluate_board(const Board<char>& sim_board) const;
    int minimax(Board<char>& sim_board, int depth, bool is_maximizing,
                int alpha, int beta) const;
public:
    FourInRowMinimaxPlayer(string name, char symbol);
    optional<Move<char>> choose_move() override;
};

class FourInRowUI : public ConsoleUI<char> {
public:
    FourInRowUI();
    array<shared_ptr<Player<char>>, 2>
    setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
    void display_board_matrix(const vector<vector<char>>& matrix) const override;
};
#endif