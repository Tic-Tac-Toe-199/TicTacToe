#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "MemoryBoard.h"
#include "InfinityXO.h"
#include "4.4XO.h"
#include "5.5XO.h"
#include "SUS.h"
#include "Four_in_a_row.h"
#include <iostream>
#include <limits>
#include "DiamondXO.h"
#include "MisereXO.h"
#include "Numerical.h"
#include "Pyramid.h"
#include "WordTicTacToe.h"

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_MemoryXO() {
    auto ui = std::make_shared<MemoryBoardConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_InfinityXO() {
    auto ui = std::make_shared<InfinityXOUI>();
    auto board = std::make_shared<InfinityXOBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_55XO() {
    auto ui = std::make_shared<XOConsoleUI55>();
    auto board = std::make_shared<XOBoard55>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_4BY4XO() {
    auto ui = std::make_shared<FourByFourConsoleUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_PyramidTicTacToe() {
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_SUS() {
    auto ui = std::make_shared<SUSUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_FourInRow() {
    auto ui = std::make_shared<FourInRowUI>();
    auto board = std::make_shared<FourInRowBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_MisereXO() {
    auto ui = std::make_shared<misereConsoleUI>();
    auto board = std::make_shared<misereboard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_DiamondXO() {
    auto ui = std::make_shared<DiamondXOConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_Word() {
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_Numerical() {
    auto ui = std::make_shared<NumericalTicTacToeUI>();
    auto board = std::make_shared<NumericalTicTacToeBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "12. Numerical Tic-Tac-Toe\n"
            << "11. Word Tic-Tac-Toe\n"
            << "10. Misere Tic-Tac-Toe\n"
            << "9. Diamond Tic-Tac-Toe\n"
            << "8. Four-in-a-row\n"
            << "7. SUS\n"
            << "6. Pyramid Tic-Tac-Toe\n"
            << "5. 4*4 Tic-Tac-Toe\n"
            << "4. 5*5 Tic-Tac-Toe\n"
            << "3. Infinity Tic-Tac-Toe\n"
            << "2. Memory Tic-Tac-Toe\n"
            << "1. Classic X-O (3x3)\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
            case 1:
                play_xo();
                break;
            case 2:
                play_MemoryXO();
                break;
            case 3:
                play_InfinityXO();
                break;
            case 4:
                play_55XO();
                break;
            case 5:
                play_4BY4XO();
                break;
            case 6:
                play_PyramidTicTacToe();
                break;
            case 7:
                play_SUS();
                break;
            case 8:
                play_FourInRow();
                break;
            case 9:
                play_DiamondXO();
                break;
            case 10:
                play_MisereXO();
                break;
            case 11:
                play_Word();
                break;
            case 12:
                play_Numerical();
                break;
            default:
                std::cout << "Invalid choice. Try again.\n";
                break;
        }
    }
    return 0;
}
