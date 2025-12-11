#include "DiamondBoard.h"

DiamondBoard::DiamondBoard() : Board<char>(5, 5) {

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            board[i][j] = ' ';
        }
    }
    n_moves = 0;
}

bool DiamondBoard::inside_diamond(int r, int c) const {
    int center = 2; 
    if (r < 0 || r >= 5 || c < 0 || c >= 5)
        return false;
    return std::abs(r - center) + std::abs(c - center) <= 2;
}

bool DiamondBoard::update_board(Move<char>* mv) {
    int r = mv->get_x();
    int c = mv->get_y();
    char s = mv->get_symbol();

    if (!inside_diamond(r, c))
        return false;

    if (board[r][c] != ' ')
        return false;

    board[r][c] = s;
    ++n_moves;
    return true;
}

bool DiamondBoard::has_line(char sym, int len, int dir) const {
    static const int dr[4] = { 0, 1, 1, 1 };
    static const int dc[4] = { 1, 0, 1, -1 };

    int drow = dr[dir];
    int dcol = dc[dir];

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (!inside_diamond(r, c))
                continue;

            bool ok = true;
            for (int k = 0; k < len; ++k) {
                int nr = r + k * drow;
                int nc = c + k * dcol;

                if (!inside_diamond(nr, nc) || board[nr][nc] != sym) {
                    ok = false;
                    break;
                }
            }
            if (ok)
                return true;
        }
    }
    return false;
}

bool DiamondBoard::is_win(Player<char>* p) {
    char sym = p->get_symbol();

    bool has3[4] = { false, false, false, false };
    bool has4[4] = { false, false, false, false };

    for (int d = 0; d < 4; ++d) {
        has3[d] = has_line(sym, 3, d);
        has4[d] = has_line(sym, 4, d);
    }

    for (int d1 = 0; d1 < 4; ++d1) {
        for (int d2 = 0; d2 < 4; ++d2) {
            if (d1 != d2 && has3[d1] && has4[d2])
                return true;
        }
    }
    return false;
}

bool DiamondBoard::is_lose(Player<char>* p)
{
    return false;
}

bool DiamondBoard::is_draw(Player<char>* p) {
    const int diamond_cells = 13;

    if (n_moves < diamond_cells)
        return false;
    return !is_win(p);
}

bool DiamondBoard::game_is_over(Player<char>* p) {
    return is_win(p) || is_draw(p);
}
