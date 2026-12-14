
#ifndef ASSIGNMENT_OOP_BOARDGAMES_SUS_H
#define ASSIGNMENT_OOP_BOARDGAMES_SUS_H
#include "BoardGame_Framework.h"
#include <vector>
#include <optional>
#include <array>
#include <memory>

using namespace std;
using namespace bgf;

class SUSBoard : public Board<char> {
    private:
    static constexpr char BLANK = ' ';
    int sus_counter(const Move<char>& move) const;
    int S_Score=0;
    int U_Score=0;
    bool undo_move(const Move<char>& move) override;
    unique_ptr<Board<char>> clone() const override;
    public:
    SUSBoard();
    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    bool is_lose(const Player<char>& player) const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;

};

class SUSMinimaxPlayer : public Player<char> {
private:
    char opponent_symbol() const;
    int minimax(Board<char>& sim_board, int depth, bool is_maximizing) const;
public:
    SUSMinimaxPlayer(string name, char symbol);
    optional<Move<char>> choose_move() override;
};

class SUSUI : public ConsoleUI<char> {
public:
    SUSUI();
    array<shared_ptr<Player<char>>, 2>
    setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};

#endif