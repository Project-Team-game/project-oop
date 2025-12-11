#include "MisereBoard.h"

MisereBoard::MisereBoard() : Board<char>(3, 3) {
    board = std::vector<std::vector<char>>(3, std::vector<char>(3, ' '));
    n_moves = 0;
}

bool MisereBoard::update_board(Move<char>* mv) {
    int r = mv->get_x();
    int c = mv->get_y();
    char s = mv->get_symbol();

    if (r < 0 || r >= rows || c < 0 || c >= columns)
        return false;

    if (board[r][c] != ' ')
        return false;

    board[r][c] = s;
    ++n_moves;
    return true;
}

bool MisereBoard::has_three_in_a_row(char sym) const {
    if (sym == ' ')
        return false;

    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == sym && board[i][1] == sym && board[i][2] == sym)
            return true;
    }

    for (int j = 0; j < 3; ++j) {
        if (board[0][j] == sym && board[1][j] == sym && board[2][j] == sym)
            return true;
    }

    
    if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym)
        return true;
    if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym)
        return true;

    return false;
}

bool MisereBoard::is_win(Player<char>* p) {
   
    return false;
}

bool MisereBoard::is_lose(Player<char>* p) {
    char me = p->get_symbol();
    return has_three_in_a_row(me);
}

bool MisereBoard::is_draw(Player<char>* p) {
   
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[i][j] == ' ')
                return false;

    if (has_three_in_a_row('X') || has_three_in_a_row('O'))
        return false;

    return true;
}

bool MisereBoard::game_is_over(Player<char>* p) {
    return is_lose(p) || is_draw(p);
}
