#include "Pyramid_Board.h"

Pyramid_Board::Pyramid_Board() : Board<char>(3, 3) {
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            board[i][j] = ' ';
    n_moves = 0;
}

bool Pyramid_Board::update_board(Move<char>* move) {
    if (!move) return false;

    int r = move->get_x();
    int c = move->get_y();
    char sym = move->get_symbol();

    if (!is_valid_pyramid_cell(r, c))
        return false;

    if (board[r][c] != ' ')
        return false;

    board[r][c] = sym;
    ++n_moves;
    return true;
}

bool Pyramid_Board::is_win(Player<char>* player) {
    if (!player) return false;
    return has_win_for_symbol(player->get_symbol());
}

bool Pyramid_Board::is_lose(Player<char>* player) {
    if (!player) return false;
    char sym = player->get_symbol();
    char opp = (sym == 'X' ? 'O' : 'X');
    return has_win_for_symbol(opp);
}

bool Pyramid_Board::is_draw(Player<char>* player) {
    if (!board_full())
        return false;

    if (has_win_for_symbol('X') || has_win_for_symbol('O'))
        return false;

    return true;
}


bool Pyramid_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_lose(player) || is_draw(player);
}


 
bool Pyramid_Board::is_valid_pyramid_cell(int r, int c) const {
    if (r < 0 || r >= rows || c < 0 || c >= columns)
        return false;

    if (r == 0)
        return (c == 1);

    if (r == 1)
        return (c >= 0 && c <= 2);

    if (r == 2)
        return (c >= 0 && c <= 2);

    return false;
}


bool Pyramid_Board::has_win_for_symbol(char sym) const {
    
    if (board[1][0] == sym && board[1][1] == sym && board[1][2] == sym)
        return true;

    if (board[2][0] == sym && board[2][1] == sym && board[2][2] == sym)
        return true;

    if (board[0][1] == sym && board[1][1] == sym && board[2][1] == sym)
        return true;

    return false;
}

bool Pyramid_Board::board_full() const {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (is_valid_pyramid_cell(r, c) && board[r][c] == ' ')
                return false;
        }
    }
    return true;
}
