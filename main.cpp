#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "MemoryBoard.h"
#include "InfinityXO.h"
#include <iostream>
#include <limits>

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
// void play_MemoryXO() {
//     auto ui = std::make_shared<MemoryBoardConsoleUI>();
//     auto board = std::make_shared<MemoryBoard>();
//     auto players = ui->setup_players();
//     bgf::GameEngine<char> game(board, players, ui);
//     game.run();
// }
void play_InfinityXO() {
    auto ui = std::make_shared<InfinityXOUI>();
    auto board = std::make_shared<InfinityXOBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();

}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "3. Infinity Tic-Tac-Toe\n"
            << "2. Memory Tic-Tac-Toe\n"
            << "1. Classic X-O (3x3)\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
            case 1:
                play_xo();
                break;
            // case 2:
            //     play_MemoryXO();
            //     break;
            case 3:
                play_InfinityXO();
                break;
            default:
                std::cout << "Invalid choice. Try again.\n";
                break;
        }
    }
    return 0;
}