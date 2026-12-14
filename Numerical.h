
#ifndef ASSIGNMENT_OOP_BOARDGAMES_NUMERICAL_TIC_TAC_TOE_H
#define ASSIGNMENT_OOP_BOARDGAMES_NUMERICAL_TIC_TAC_TOE_H

#include "BoardGame_Framework.h"
#include <vector>
#include <array>
#include <memory>
#include <optional>

using namespace std;
using namespace bgf;

class NumericalTicTacToeBoard : public Board<int> {
private:
    static constexpr int BLANK = ' ';
    bool is_number_used(int number) const;
    bool got_a_15() const;
    vector<int> get_available_numbers(int player_symbol) const;

public:
    NumericalTicTacToeBoard();
    bool update_board(const Move<int>& move) override;
    bool is_win(const Player<int>& player) const override;
    bool is_draw(const Player<int>& player) const override;
    vector<Move<int>> get_valid_moves(int player_symbol) const override;
};

class NumericalTicTacToeUI : public ConsoleUI<int> {
public:
    NumericalTicTacToeUI();
    array<shared_ptr<Player<int>>, 2> setup_players() override;
    optional<Move<int>> get_human_move(const Player<int>& player) override;
    void display_board_matrix(const vector<vector<int>>& matrix) const override;
};

#endif
