#include "NumericalBoard.h"
#include <set>

NumericalBoard::NumericalBoard() : Board<int>(3, 3) {}

bool NumericalBoard::update_board(Move<int>* mv) {
    int r = mv->get_x();
    int c = mv->get_y();
    int val = mv->get_symbol();

    if (r < 0 || r >= 3 || c < 0 || c >= 3)
        return false;

    if (board[r][c] != 0)
        return false;

    if (usedNumbers.count(val))
        return false;

    board[r][c] = val;
    usedNumbers.insert(val);

    return true;
}


bool NumericalBoard::is_win(Player<int>* p) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] + board[i][1] + board[i][2] == 15)
            return true;
    }

    
    for (int j = 0; j < 3; j++) {
        if (board[0][j] + board[1][j] + board[2][j] == 15)
            return true;
    }

    if (board[0][0] + board[1][1] + board[2][2] == 15)
        return true;

    
    if (board[0][2] + board[1][1] + board[2][0] == 15)
        return true;

    return false;
}

bool NumericalBoard::is_lose(Player<int>* p) {
    return false; 
}

bool NumericalBoard::is_draw(Player<int>* p) {
    for (auto& row : board)
        for (int cell : row)
            if (cell == 0)
                return false;

    return true;
}

bool NumericalBoard::game_is_over(Player<int>* p) {
    return is_win(p) || is_draw(p);
}
