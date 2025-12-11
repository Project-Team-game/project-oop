#include "SUSBoard.h"
#include <vector>

SUSBoard::SUSBoard() : Board<char>(3, 3) {
    board = std::vector<std::vector<char>>(3, std::vector<char>(3, ' '));
    n_moves = 0;
}

bool SUSBoard::update_board(Move<char>* mv) {
    int r = mv->get_x();
    int c = mv->get_y();
    char ch = mv->get_symbol();

    if (r < 0 || r >= 3 || c < 0 || c >= 3) return false;
    if (board[r][c] != ' ') return false;

    board[r][c] = ch;
    n_moves++;
    return true;
}

int SUSBoard::count_SUS() {
    int cnt = 0;

    for (int i = 0; i < 3; i++)
        if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S')
            cnt++;

    for (int j = 0; j < 3; j++)
        if (board[0][j] == 'S' && board[1][j] == 'U' && board[2][j] == 'S')
            cnt++;

    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') cnt++;
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') cnt++;

    return cnt;
}

bool SUSBoard::is_win(Player<char>* p) {
    return count_SUS() > 0;
}

bool SUSBoard::is_draw(Player<char>* p) {
    if (count_SUS() > 0) return false;
    return n_moves == 9;
}

bool SUSBoard::game_is_over(Player<char>* p)
{
    return is_win(p) || is_draw(p);
}
