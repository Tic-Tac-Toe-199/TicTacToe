#ifndef BOARDGAMES_OOP_WORDTICTACTOE_H
#define BOARDGAMES_OOP_WORDTICTACTOE_H

#include "BoardGame_Framework.h"
#include <cctype>
#include <fstream>
#include <algorithm>
#include <set>
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;
using namespace bgf;

class WordBoard : public Board<char> {
private:
    static constexpr char BLANK = ' ';
    set<string> dic;
    void loadDic();

public:
    WordBoard();

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    bool undo_move(const Move<char>& move) override;

    unique_ptr<Board<char>> clone() const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};

class WordRandomPlayer : public RandomPlayer<char> {
private:
    mt19937 rng{random_device{}() };
public:
    WordRandomPlayer(string name);
    optional<Move<char>> choose_move() override;
};

class WordMinimaxPlayer : public Player<char> {
private:
    int minimax(Board<char>& sim_board, int depth, bool is_maximizing, int alpha, int beta) const;

public:
    WordMinimaxPlayer(string name, char symbol);
    optional<Move<char>> choose_move() override;
};

class WordConsoleUI : public ConsoleUI<char> {
public:
    WordConsoleUI();

    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};

#endif
