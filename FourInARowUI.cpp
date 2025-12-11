#include "FourInARowUI.h"
#include <iostream>
#include <random>
#include <limits>

FourInARowUI::FourInARowUI() {}
int FourInARowUI::choose_ai_column(Board<char>* boardPtr, char sym) {
    auto bmat = boardPtr->get_board_matrix();
    int rows = (int)bmat.size();
    int cols = rows ? (int)bmat[0].size() : 7;
    char opp = (sym == 'X') ? 'O' : 'X';

    auto inside = [&](int r, int c) { return r >= 0 && r < rows && c >= 0 && c < cols; };
    const int dirs[4][2] = { {0,1},{1,0},{1,1},{1,-1} };

    auto drop_and_check_win = [&](std::vector<std::vector<char>> g, int col, char who)->bool {
        if (col < 0 || col >= cols) return false;
        int place = -1;
        for (int r = rows - 1; r >= 0; --r) {
            if (g[r][col] == ' ') { place = r; break; }
        }
        if (place == -1) return false;
        g[place][col] = who;
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (g[r][c] != who) continue;
                for (int d = 0; d < 4; ++d) {
                    int dr = dirs[d][0], dc = dirs[d][1], cnt = 1, nr = r + dr, nc = c + dc;
                    while (inside(nr, nc) && g[nr][nc] == who) { ++cnt; if (cnt >= 4) return true; nr += dr; nc += dc; }
                }
            }
        }
        return false;
        };

    for (int c = 0; c < cols; ++c) if (drop_and_check_win(bmat, c, sym)) return c;
    for (int c = 0; c < cols; ++c) if (drop_and_check_win(bmat, c, opp)) return c;
    std::vector<int> order;
    int mid = cols / 2;
    for (int d = 0; d < cols; ++d) {
        int L = mid - d;
        int R = mid + d;
        if (L >= 0) order.push_back(L);
        if (R != L && R < cols) order.push_back(R);
    }
    for (int c : order) if (bmat[0][c] == ' ') return c;
    std::vector<int> freecols;
    for (int c = 0; c < cols; ++c) if (bmat[0][c] == ' ') freecols.push_back(c);
    if (freecols.empty()) return 0;
    static std::mt19937 rng((unsigned)std::random_device{}());
    std::uniform_int_distribution<int> dist(0, (int)freecols.size() - 1);
    return freecols[dist(rng)];
}

Move<char>* FourInARowUI::get_move(Player<char>* player) {
    if (!player) return nullptr;
    Board<char>* bptr = player->get_board_ptr();
    char sym = player->get_symbol();

    if (player->get_type() == PlayerType::COMPUTER) {
        int col = choose_ai_column(bptr, sym);
        std::cout << player->get_name() << " (Computer) plays column: " << col << "\n";
       
        return new Move<char>(0, col, sym);
    }
    else {
        int r, c;
        while (true) {
            std::cout << player->get_name() << " (" << sym << ") enter row (0-" << (bptr->get_board_matrix().size() - 1)
                << ") and column (0-" << (bptr->get_board_matrix()[0].size() - 1) << "): ";
            if (!(std::cin >> r >> c)) {
          
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid input, try again.\n";
                continue;
            }
            if (c < 0 || c >= (int)bptr->get_board_matrix()[0].size()) {
                std::cout << "Column out of range, try again.\n";
                continue;
            }
            return new Move<char>(r, c, sym);
        }
    }
}

Player<char>* FourInARowUI::create_player(std::string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}
