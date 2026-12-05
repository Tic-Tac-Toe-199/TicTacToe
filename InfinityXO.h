
#ifndef BOARDGAMES_OOP_INFINITYXO_H
#define BOARDGAMES_OOP_INFINITYXO_H
#include "BoardGame_Framework.h"
#include <deque>
#include <array>
#include <memory>
#include <vector>
#include <optional>
using namespace std;
using namespace bgf;

class InfinityXOBoard : public Board<char> {
private:
    static constexpr char BLANK = ' ';
    deque<Move<char>> movesHistory;
    int totalMoves = 0;
    bool justWon(char symbol) const;
    void deleteOldestMove();

public:
    InfinityXOBoard();
    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};

class InfinityXOUI : public ConsoleUI<char> {
public:
    InfinityXOUI();
    array<shared_ptr<Player<char>>, 2>
    setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};
#endif
