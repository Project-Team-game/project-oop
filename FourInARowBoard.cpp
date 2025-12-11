#include "FourInARowBoard.h"
#include <algorithm> 
#include <cassert>


FourInARowBoard::FourInARowBoard()
    : Board<char>(6, 7)
    , rows_(6)
    , cols_(7)
    , moves_(0)
    , grid_(rows_, std::vector<char>(cols_, ' '))
{
}

bool FourInARowBoard::inside(int r, int c) const {
    return r >= 0 && r < rows_ && c >= 0 && c < cols_;
}

bool FourInARowBoard::update_board(Move<char>* mv) {
    if (!mv) return false;
    int r = mv->get_x();
    int c = mv->get_y();
    char s = mv->get_symbol();

    if (!inside(r, c)) return false;
    if (grid_[r][c] != ' ') return false;

    grid_[r][c] = s;
    ++moves_;
    return true;
}

std::vector<std::vector<char>> FourInARowBoard::get_board_matrix() const {
    return grid_;
}

bool FourInARowBoard::has_four(char s) const {
    if (s == ' ') return false;

    const int dr[4] = { 0, 1, 1, -1 };
    const int dc[4] = { 1, 0, 1, 1 };

    for (int r = 0; r < rows_; ++r) {
        for (int c = 0; c < cols_; ++c) {
            if (grid_[r][c] != s) continue;
            for (int d = 0; d < 4; ++d) {
                int cnt = 1;
                int rr = r, cc = c;
                for (int step = 1; step < 4; ++step) {
                    rr += dr[d];
                    cc += dc[d];
                    if (!inside(rr, cc)) break;
                    if (grid_[rr][cc] == s) ++cnt;
                    else break;
                }
                if (cnt >= 4) return true;
            }
        }
    }
    return false;
}

bool FourInARowBoard::is_win(Player<char>* p) {
    if (!p) return false;
    char me = p->get_symbol();
    return has_four(me);
}

bool FourInARowBoard::is_lose(Player<char>* p) {
    if (!p) return false;
    char me = p->get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';
    return has_four(opp);
}

bool FourInARowBoard::is_draw(Player<char>*  p ) {
    if (has_four('X') || has_four('O')) return false;
  
    for (int r = 0; r < rows_; ++r)
        for (int c = 0; c < cols_; ++c)
            if (grid_[r][c] == ' ') return false;
    return true;
}

bool FourInARowBoard::game_is_over(Player<char>* p) {
    return is_win(p) || is_lose(p) || is_draw(p);
}