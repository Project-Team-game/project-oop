#include "MemoryBoard.h"

MemoryBoard::MemoryBoard() : Board<char>(3, 3) {
    
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            board[i][j] = ' ';
    n_moves = 0;
}

bool MemoryBoard::update_board(Move<char>* mv) {
    int r = mv->get_x();
    int c = mv->get_y();
    char sym = mv->get_symbol();

    if (r < 0 || r >= rows || c < 0 || c >= columns)
        return false;

    if (board[r][c] != ' ')
        return false;

    board[r][c] = sym;
    n_moves++;
    return true;
}

bool MemoryBoard::has_three(char sym) const {
    for (int i = 0; i < 3; ++i)
        if (board[i][0] == sym && board[i][1] == sym && board[i][2] == sym)
            return true;

    for (int j = 0; j < 3; ++j)
        if (board[0][j] == sym && board[1][j] == sym && board[2][j] == sym)
            return true;

    if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym)
        return true;
    if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym)
        return true;

    return false;
}

bool MemoryBoard::is_win(Player<char>* p) {
    char sym = p->get_symbol();
    return has_three(sym);
}

bool MemoryBoard::is_lose(Player<char>* p) 
{

    return false;
}

bool MemoryBoard::is_draw(Player<char>* p) {
   
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[i][j] == ' ')
                return false;

    if (has_three('X') || has_three('O'))
        return false;

    return true;
}

bool MemoryBoard::game_is_over(Player<char>* p) {
    return is_win(p) || is_draw(p);
}
