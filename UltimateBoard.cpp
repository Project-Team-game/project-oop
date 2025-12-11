#include "UltimateBoard.h"

UltimateBoard::UltimateBoard() : Board<char>(9, 9) {

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            board[i][j] = ' ';

    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            mainGrid[r][c] = ' ';

    n_moves = 0;
}

bool UltimateBoard::update_board(Move<char>* mv) {
    int r = mv->get_x();
    int c = mv->get_y();
    char sym = mv->get_symbol();

    if (r < 0 || r >= 9 || c < 0 || c >= 9)
        return false;

    int bigR = r / 3;
    int bigC = c / 3;

    if (mainGrid[bigR][bigC] == 'X' || mainGrid[bigR][bigC] == 'O' || mainGrid[bigR][bigC] == 'D')
        return false;

    if (board[r][c] != ' ')
        return false;

    board[r][c] = sym;
    ++n_moves;

    char w = check_small_winner(bigR, bigC);
    if (w == 'X' || w == 'O' || w == 'D') {
        mainGrid[bigR][bigC] = w;
    }

    return true;
}

char UltimateBoard::check_small_winner(int bigR, int bigC) const {
    int sr = bigR * 3;
    int sc = bigC * 3;

    for (int i = 0; i < 3; ++i) {
        char a = board[sr + i][sc + 0];
        char b = board[sr + i][sc + 1];
        char c = board[sr + i][sc + 2];
        if (a != ' ' && a == b && b == c)
            return a;
    }
    for (int j = 0; j < 3; ++j) {
        char a = board[sr + 0][sc + j];
        char b = board[sr + 1][sc + j];
        char c = board[sr + 2][sc + j];
        if (a != ' ' && a == b && b == c)
            return a;
    }

    char a = board[sr + 0][sc + 0];
    char b = board[sr + 1][sc + 1];
    char c = board[sr + 2][sc + 2];
    if (a != ' ' && a == b && b == c)
        return a;

    a = board[sr + 0][sc + 2];
    b = board[sr + 1][sc + 1];
    c = board[sr + 2][sc + 0];
    if (a != ' ' && a == b && b == c)
        return a;

    if (small_board_full(bigR, bigC))
        return 'D';  
    return ' ';
}

bool UltimateBoard::small_board_full(int bigR, int bigC) const {
    int sr = bigR * 3;
    int sc = bigC * 3;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[sr + i][sc + j] == ' ')
                return false;
    return true;
}

bool UltimateBoard::check_main_win(char sym) const {
    for (int r = 0; r < 3; ++r) {
        if (mainGrid[r][0] == sym && mainGrid[r][1] == sym && mainGrid[r][2] == sym)
            return true;
    }
    for (int c = 0; c < 3; ++c) {
        if (mainGrid[0][c] == sym && mainGrid[1][c] == sym && mainGrid[2][c] == sym)
            return true;
    }
    
    if (mainGrid[0][0] == sym && mainGrid[1][1] == sym && mainGrid[2][2] == sym)
        return true;
    if (mainGrid[0][2] == sym && mainGrid[1][1] == sym && mainGrid[2][0] == sym)
        return true;

    return false;
}

bool UltimateBoard::all_small_finished() const {
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (mainGrid[r][c] == ' ')
                return false;
    return true;
}

bool UltimateBoard::is_win(Player<char>* p) {
    char sym = p->get_symbol();
    return check_main_win(sym);
}

bool UltimateBoard::is_lose(Player<char>* p) {
    char sym = p->get_symbol();
    char opp = (sym == 'X') ? 'O' : 'X';
    return check_main_win(opp);
}

bool UltimateBoard::is_draw(Player<char>* p) {
    (void)p; 
    if (check_main_win('X') || check_main_win('O'))
        return false;
    return all_small_finished();
}

bool UltimateBoard::game_is_over(Player<char>* p) {
    return is_win(p) || is_lose(p) || is_draw(p);
}
