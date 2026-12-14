#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>
class PyramidBoard: public bgf::Board<char> {
    private:
    static constexpr char BLANK = ' ';
    static constexpr char UNPLAYABLE = '#';
    bool JustWon(char symbol) const;
    public:
    PyramidBoard();
    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
class PyramidConsoleUI: public bgf::ConsoleUI<char> {
    public:
    PyramidConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
class PyramidSmartAI : public bgf::Player<char> {
private:
    char ai_symbol;
    char human_symbol;

    static char opponent_of(char sym) {
        return (sym == 'X') ? 'O' : 'X';
    }

    bool check_win_grid(const std::array<std::array<char, 5>, 3>& grid, char sym) const;
    int minimax(std::array<std::array<char, 5>, 3>& grid, int moves_count,int depth, bool is_maximizing, int alpha, int beta) const;

public:
    PyramidSmartAI(const std::string& name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};
