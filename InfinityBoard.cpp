#include "InfinityBoard.h"
#include <iostream>

InfinityBoard::InfinityBoard() : Board<char>(3, 3) {
    n_moves = 0;
}

bool InfinityBoard::update_board(Move<char>* move) {
    int r = move->get_x();
    int c = move->get_y();
    char symbol = move->get_symbol();

    if (r < 0 || r >= rows || c < 0 || c >= columns) {
        return false;
    }

    if (board[r][c] != 0 && board[r][c] != ' ') {
        return false;
    }

    if (moves_history[symbol].size() >= 3) 
    {
        pair<int, int> old_pos = moves_history[symbol][0];
        board[old_pos.first][old_pos.second] = ' '; 

        moves_history[symbol].erase(moves_history[symbol].begin());
    }
    board[r][c] = symbol;
    moves_history[symbol].push_back({ r, c });
    n_moves++;

    return true;
}

bool InfinityBoard::is_win(Player<char>* p) {
    char sym = p->get_symbol();

    for (int i = 0; i < 3; i++) {
        if (board[i][0] == sym && board[i][1] == sym && board[i][2] == sym)
            return true;
    }

    for (int i = 0; i < 3; i++) {
        if (board[0][i] == sym && board[1][i] == sym && board[2][i] == sym)
            return true;
    }

    if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym)
        return true;

    if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym)
        return true;

    return false;
}

bool InfinityBoard::is_lose(Player<char>* p) {
    return false;
}

bool InfinityBoard::is_draw(Player<char>* p)
{
    return false;
}

bool InfinityBoard::game_is_over(Player<char>* p) {
    return is_win(p);
}