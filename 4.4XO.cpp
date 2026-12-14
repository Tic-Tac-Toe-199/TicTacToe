#include "4.4XO.h"
#include <cstdlib>
#include <algorithm>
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
            case bgf::PlayerType::AI:
                return std::make_shared<FourByFourSmartAI>(name, symbol);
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
FourByFourSmartAI::FourByFourSmartAI(const std::string& name, char symbol, int depth): bgf::Player<char>(name, symbol, bgf::PlayerType::AI),ai_symbol(symbol),human_symbol(opponent_of(symbol)),max_depth(std::max(1, depth)) {}

bool FourByFourSmartAI::check_win_grid(const std::array<std::array<char, 4>, 4>& g, char sym) const {
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j <= 1; ++j) {
            if (g[i][j] == sym && g[i][j + 1] == sym && g[i][j + 2] == sym) return true;
        }
    }
    for (int i = 0; i <= 1; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (g[i][j] == sym && g[i + 1][j] == sym && g[i + 2][j] == sym) return true;
        }
    }
    for (int i = 0; i <= 1; ++i) {
        for (int j = 0; j <= 1; ++j) {
            if (g[i][j] == sym && g[i + 1][j + 1] == sym && g[i + 2][j + 2] == sym) return true;
        }
    }
    for (int i = 0; i <= 1; ++i) {
        for (int j = 2; j < 4; ++j) {
            if (g[i][j] == sym && g[i + 1][j - 1] == sym && g[i + 2][j - 2] == sym) return true;
        }
    }
    return false;
}

int FourByFourSmartAI::evaluate_grid(const std::array<std::array<char, 4>, 4>& g) const {
    auto score_window = [&](char a, char b, char c) -> int {
        int ai_cnt = (a == ai_symbol) + (b == ai_symbol) + (c == ai_symbol);
        int hu_cnt = (a == human_symbol) + (b == human_symbol) + (c == human_symbol);
        if (ai_cnt > 0 && hu_cnt > 0) return 0;
        if (ai_cnt == 3) return 100;
        if (ai_cnt == 2) return 10;
        if (hu_cnt == 3) return -100;
        if (hu_cnt == 2) return -12;
        return 0;
    };

    int total = 0;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j <= 1; ++j) {
            total += score_window(g[i][j], g[i][j + 1], g[i][j + 2]);
        }
    }
    for (int i = 0; i <= 1; ++i) {
        for (int j = 0; j < 4; ++j) {
            total += score_window(g[i][j], g[i + 1][j], g[i + 2][j]);
        }
    }
    for (int i = 0; i <= 1; ++i) {
        for (int j = 0; j <= 1; ++j) {
            total += score_window(g[i][j], g[i + 1][j + 1], g[i + 2][j + 2]);
        }
    }
    for (int i = 0; i <= 1; ++i) {
        for (int j = 2; j < 4; ++j) {
            total += score_window(g[i][j], g[i + 1][j - 1], g[i + 2][j - 2]);
        }
    }
    return total;
}

std::vector<bgf::Move<char>> FourByFourSmartAI::generate_moves_for_grid(
    const std::array<std::array<char, 4>, 4>& g, char sym) const {
    std::vector<bgf::Move<char>> moves;
    static constexpr int dx[4] = {-1, 1, 0, 0};
    static constexpr int dy[4] = {0, 0, -1, 1};

    for (int x = 0; x < 4; ++x) {
        for (int y = 0; y < 4; ++y) {
            if (g[x][y] != sym) continue;
            for (int d = 0; d < 4; ++d) {
                int nx = x + dx[d];
                int ny = y + dy[d];
                if (nx >= 0 && nx < 4 && ny >= 0 && ny < 4 && g[nx][ny] == FourByFourBoard::BLANK) {
                    moves.emplace_back(nx, ny, sym, x, y);
                }
            }
        }
    }
    return moves;
}

int FourByFourSmartAI::minimax(std::array<std::array<char, 4>, 4>& g, int move_count,
                               int depth, bool is_maximizing, int alpha, int beta) const {
    if (check_win_grid(g, ai_symbol)) return 1000 + depth;
    if (check_win_grid(g, human_symbol)) return -1000 - depth;
    if (move_count >= 60) return 0;
    if (depth <= 0) return evaluate_grid(g);

    char turn_sym = is_maximizing ? ai_symbol : human_symbol;
    auto moves = generate_moves_for_grid(g, turn_sym);
    if (moves.empty()) return evaluate_grid(g);

    if (is_maximizing) {
        int best = -100000;
        for (const auto& mv : moves) {
            int fx = *mv.get_from_x(), fy = *mv.get_from_y();
            int tx = mv.get_x(), ty = mv.get_y();
            char prev = g[tx][ty];
            g[fx][fy] = FourByFourBoard::BLANK;
            g[tx][ty] = turn_sym;

            int val = minimax(g, move_count + 1, depth - 1, false, alpha, beta);

            g[fx][fy] = turn_sym;
            g[tx][ty] = prev;

            best = std::max(best, val);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    } else {
        int best = 100000;
        for (const auto& mv : moves) {
            int fx = *mv.get_from_x(), fy = *mv.get_from_y();
            int tx = mv.get_x(), ty = mv.get_y();
            char prev = g[tx][ty];
            g[fx][fy] = FourByFourBoard::BLANK;
            g[tx][ty] = turn_sym;

            int val = minimax(g, move_count + 1, depth - 1, true, alpha, beta);

            g[fx][fy] = turn_sym;
            g[tx][ty] = prev;

            best = std::min(best, val);
            beta = std::min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

std::optional<bgf::Move<char>> FourByFourSmartAI::choose_move() {
    const bgf::Board<char>* b = this->get_board_ptr();
    if (!b) return std::nullopt;

    auto valid_moves = b->get_valid_moves(ai_symbol);
    if (valid_moves.empty()) return std::nullopt;

    const auto& mat = b->get_board_matrix();
    std::array<std::array<char, 4>, 4> g{};
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            g[i][j] = mat[i][j];
        }
    }

    int best_score = -1000000;
    bgf::Move<char> best_move = valid_moves.front();

    for (const auto& mv : valid_moves) {
        int fx = *mv.get_from_x(), fy = *mv.get_from_y();
        int tx = mv.get_x(), ty = mv.get_y();
        char prev = g[tx][ty];
        g[fx][fy] = FourByFourBoard::BLANK;
        g[tx][ty] = ai_symbol;

        int score = minimax(g, b->get_n_moves() + 1, max_depth - 1, false, -1000000, 1000000);

        g[fx][fy] = ai_symbol;
        g[tx][ty] = prev;

        if (score > best_score) {
            best_score = score;
            best_move = mv;
        }
    }
    return best_move;
}
