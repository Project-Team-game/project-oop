#include "Four4Board.h"
#include <cstdlib>
#include <cmath>

Four4Move::Four4Move(int fx, int fy, int tx, int ty, char sym)
    : Move<char>(tx, ty, sym), from_x(fx), from_y(fy) {}

int Four4Move::get_from_x() const { return from_x; }
int Four4Move::get_from_y() const { return from_y; }

Four4Board::Four4Board() : Board<char>(4, 4) {

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            board[i][j] = '.';

    board[0][0] = 'X';
    board[0][2] = 'X';
    board[1][1] = 'X';
    board[1][3] = 'X';

    board[2][0] = 'O';
    board[2][2] = 'O';
    board[3][1] = 'O';
    board[3][3] = 'O';

    n_moves = 0;
}

bool Four4Board::update_board(Move<char>* mv) 
{
    Four4Move* m = static_cast<Four4Move*>(mv);
    if (!m) return false;

    int fx = m->get_from_x();
    int fy = m->get_from_y();
    int tx = m->get_x();
    int ty = m->get_y();
    char sym = m->get_symbol();

    if (fx < 0 || fx >= rows || fy < 0 || fy >= columns)
        return false;
    if (tx < 0 || tx >= rows || ty < 0 || ty >= columns)
        return false;

    if (board[fx][fy] != sym)
        return false;

    if (board[tx][ty] != '.')
        return false;

    int dx = std::abs(tx - fx);
    int dy = std::abs(ty - fy);
    if (!((dx == 1 && dy == 0) || (dx == 0 && dy == 1)))
        return false;

    board[fx][fy] = '.';
    board[tx][ty] = sym;
    ++n_moves;
    return true;
}

bool Four4Board::has_three_in_row(char sym) const {
    if (sym != 'X' && sym != 'O') return false;

    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c <= 1; ++c) {
            if (board[r][c] == sym &&
                board[r][c + 1] == sym &&
                board[r][c + 2] == sym)
                return true;
        }
    }

    for (int c = 0; c < 4; ++c) {
        for (int r = 0; r <= 1; ++r) {
            if (board[r][c] == sym &&
                board[r + 1][c] == sym &&
                board[r + 2][c] == sym)
                return true;
        }
    }

    for (int r = 0; r <= 1; ++r) {
        for (int c = 0; c <= 1; ++c) {
            if (board[r][c] == sym &&
                board[r + 1][c + 1] == sym &&
                board[r + 2][c + 2] == sym)
                return true;
        }
    }

    for (int r = 0; r <= 1; ++r) {
        for (int c = 2; c < 4; ++c) {
            if (board[r][c] == sym &&
                board[r + 1][c - 1] == sym &&
                board[r + 2][c - 2] == sym)
                return true;
        }
    }

    return false;
}

bool Four4Board::is_win(Player<char>* p) {
    char sym = p->get_symbol();
    return has_three_in_row(sym);
}

bool Four4Board::is_lose(Player<char>* p) {
 
    return false;
}

bool Four4Board::has_any_move(char sym) const {
    static const int dr[4] = { -1, 1, 0, 0 };
    static const int dc[4] = { 0, 0,-1, 1 };

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] != sym) continue;

            for (int k = 0; k < 4; ++k) {
                int nr = r + dr[k];
                int nc = c + dc[k];
                if (nr >= 0 && nr < rows &&
                    nc >= 0 && nc < columns &&
                    board[nr][nc] == '.') {
                    return true;
                }
            }
        }
    }
    return false;
}

bool Four4Board::is_draw(Player<char>* p) {
    char me = p->get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';

    if (has_any_move(me) || has_any_move(opp))
        return false;

    if (!has_three_in_row('X') && !has_three_in_row('O'))
        return true;

    return false;
}

bool Four4Board::game_is_over(Player<char>* p) {
    return is_win(p) || is_draw(p);
}
