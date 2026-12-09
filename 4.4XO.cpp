#include "4.4XO.h"
#include <cstdlib>

FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4,4,BLANK) {
    board[0][0]='O';
    board[0][1]='X';
    board[0][2]='O';
    board[0][3]='X';
    board[3][0]='X';
    board[3][1]='O';
    board[3][2]='X';
    board[3][3]='O';
}

bool FourByFourBoard::is_adjacent_orthogonal(int from_x, int from_y, int to_x, int to_y) const {
    int differenceXs =(std::abs(to_x-from_x));
    int differenceYs =(std::abs(to_y-from_y));
    if ((differenceXs==0 && differenceYs==1)||(differenceXs==1 && differenceYs==0)) {
        return true;
    }
    return false;
}

bool FourByFourBoard::JustWon(char symbol) const {
    for (int i =0 ;i<4;i++) {
        for (int j =0 ;j<=1;j++) {
            if ((board[i][j]==symbol)&&(board[i][j+1]==symbol)&&(board[i][j+2]==symbol)) {
                return true;
            }
        }
    }
    for (int i =0 ;i<=1;i++) {
        for (int j =0 ;j<4;j++) {
            if ((board[i][j]==symbol)&&(board[i+1][j]==symbol)&&(board[i+2][j]==symbol)) {
                return true;
            }
        }
    }
    for (int i =0 ;i<=1;i++) {
        for (int j =0 ;j<=1;j++) {
            if ((board[i][j]==symbol)&&(board[i+1][j+1]==symbol)&&(board[i+2][j+2]==symbol)) {
                return true;
            }
        }
    }
    for (int i =0 ;i<=1;i++) {
        for (int j =2 ;j<4;j++) {
            if ((board[i][j]==symbol)&&(board[i+1][j-1]==symbol)&&(board[i+2][j-2]==symbol)) {
                return true;
            }
        }

    }
    return false;
}

bool FourByFourBoard::is_win(const bgf::Player<char> &player) const {
    return JustWon(player.get_symbol());
}

bool FourByFourBoard::update_board(const bgf::Move<char> &move) {
    if (!move.has_origin()) {
        return false;
    }
    int from_x=*move.get_from_x();
    int from_y=*move.get_from_y();
    int to_x=move.get_x();
    int to_y=move.get_y();
    char symbol=move.get_symbol();
    if (in_bounds(from_x,from_y)&&in_bounds(to_x,to_y)&&board[from_x][from_y]==symbol&&board[to_x][to_y]==BLANK&&is_adjacent_orthogonal(from_x,from_y,to_x,to_y)) {
            board[from_x][from_y]=BLANK;
            board[to_x][to_y]=symbol;
            ++n_moves;
            return true;
        }
    return false;
}
bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    static constexpr int MAX_MOVES = 60;
    return !is_win(player) && n_moves >= MAX_MOVES;
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    static constexpr int directionsofx[4] = {-1,1,0,0};
    static constexpr int directionsofy[4] = {0,0,-1,1};

    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            if (board[x][y] != symbol) {
                continue;
            }
            for (int d = 0; d < 4; ++d) {
                int neighbourofx = x + directionsofx[d];
                int neighbourofy = y + directionsofy[d];
                if (in_bounds(neighbourofx, neighbourofy) && board[neighbourofx][neighbourofy] == BLANK) {
                    moves.emplace_back(neighbourofx, neighbourofy, symbol, x, y);
                }
            }
        }
    }
    return moves;
}

FourByFourConsoleUI::FourByFourConsoleUI():ConsoleUI<char>(4){}
std::optional<bgf::Move<char> > FourByFourConsoleUI::get_human_move(const bgf::Player<char> &player) {
    int from_x, from_y,to_x, to_y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << "), enter from_x from_y to_x to_y (0 to 3): ";
    while (!(std::cin >> from_x >> from_y>>to_x>>to_y) || from_x<0 || from_x>3 || from_y<0 || from_y>3||to_x<0||to_x>3||to_y<0||to_y>3) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Invalid input. Please enter four numbers between 0 and 3: ";
    }
    return bgf::Move<char>(to_x, to_y, player.get_symbol(),from_x,from_y);
}

std::array<std::shared_ptr<bgf::Player<char> >, 2> FourByFourConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType Type = prompt_player_type(label);

        switch (Type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char>>(name, symbol,bgf::PlayerType::HUMAN);
        }
    };
    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}
