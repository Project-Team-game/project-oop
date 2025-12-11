#include "ObstaclesBoard.h"

ObstaclesBoard::ObstaclesBoard() : Board<char>(6, 6) {

    board[0][1] = 'X';
    board[2][3] = 'X';
    board[4][2] = 'X';
    board[3][4] = 'X';
    board[5][0] = 'X';
}

bool ObstaclesBoard::update_board(Move<char>* mv) {
    int r = mv->get_x();
    int c = mv->get_y();
    char s = mv->get_symbol();

    if (r < 0 || r >= 6 || c < 0 || c >= 6)
        return false;

    if (board[r][c] == 'X') 
        return false;

    if (board[r][c] != 0) 
        return false;

    board[r][c] = s;
    return true;
}
bool ObstaclesBoard::is_win(Player<char>* p) {
    char s = p->get_symbol();

    for (int i = 0; i < 6; i++)
        for (int j = 0; j <= 3; j++)
            if (board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s)
                return true;

    for (int j = 0; j < 6; j++)
        for (int i = 0; i <= 3; i++)
            if (board[i][j] == s && board[i + 1][j] == s && board[i + 2][j] == s)
                return true;

    return false;
}

bool ObstaclesBoard::is_lose(Player<char>* p) {
    return false;
}

bool ObstaclesBoard::is_draw(Player<char>* p) {
    for (auto& row : board)
        for (char c : row)
            if (c == 0)
                return false;
    return true;
}

bool ObstaclesBoard::game_is_over(Player<char>* p) {
    return is_win(p) || is_draw(p);
}
