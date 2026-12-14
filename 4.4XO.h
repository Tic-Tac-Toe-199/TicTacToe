#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>
class FourByFourBoard : public bgf::Board<char>{
    private:
    bool is_adjacent_orthogonal(int from_x, int from_y, int to_x, int to_y) const;
    bool JustWon(char symbol) const;
    public:
    static constexpr char BLANK = '.';
    FourByFourBoard();
    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
class FourByFourConsoleUI : public bgf::ConsoleUI<char> {
    public:
    FourByFourConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>,2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};
class FourByFourSmartAI : public bgf::Player<char> {
private:
    char ai_symbol;
    char human_symbol;
    int max_depth;

    static char opponent_of(char sym) {
        return (sym == 'X') ? 'O' : 'X';
    }

    bool check_win_grid(const std::array<std::array<char, 4>, 4>& g, char sym) const;
    int evaluate_grid(const std::array<std::array<char, 4>, 4>& g) const;
    std::vector<bgf::Move<char>> generate_moves_for_grid(const std::array<std::array<char, 4>, 4>& g, char sym) const;
    int minimax(std::array<std::array<char, 4>, 4>& g, int move_count,int depth, bool is_maximizing, int alpha, int beta) const;

public:
    FourByFourSmartAI(const std::string& name, char symbol, int depth = 4);
    std::optional<bgf::Move<char>> choose_move() override;
};