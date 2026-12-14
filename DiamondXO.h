#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
class DiamondBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
public:
    DiamondBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
class DiamondXOConsoleUI : public bgf::ConsoleUI<char> {
public:
    DiamondXOConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
class DiamondAIPlayer : public bgf::Player<char> {
public:
    DiamondAIPlayer(const std::string& name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};