#ifndef BOARDGAMES_OOP_5_5XO_H
#define BOARDGAMES_OOP_5_5XO_H

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;
using namespace bgf;

class XOBoard55 : public Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    XOBoard55();

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;

    unique_ptr<Board<char>> clone() const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};


class XOConsoleUI55 : public ConsoleUI<char> {
public:
    XOConsoleUI55();

    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};
#endif