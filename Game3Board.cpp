
#include "Game3Board.h"

Game3Board::Game3Board() : Board<char>(5, 5) {
    board = std::vector<std::vector<char>>(5, std::vector<char>(5, ' '));
    n_moves = 0;
}

bool Game3Board::update_board(Move<char>* mv) {
    int r = mv->get_x();
    int c = mv->get_y();
    char s = mv->get_symbol();

    if (r < 0 || r >= rows || c < 0 || c >= columns)
        return false;

    if (board[r][c] != ' ')
        return false;

    board[r][c] = s;
    n_moves++;
    return true;
}

int Game3Board::count_sequences(char sym) const {
    if (sym == ' ')
        return 0;

    int cnt = 0;

    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j <= 5 - 3; ++j) {
            if (board[i][j] == sym &&
                board[i][j + 1] == sym &&
                board[i][j + 2] == sym)
                cnt++;
        }
    }

    for (int j = 0; j < 5; ++j) {
        for (int i = 0; i <= 5 - 3; ++i) {
            if (board[i][j] == sym &&
                board[i + 1][j] == sym &&
                board[i + 2][j] == sym)
                cnt++;
        }
    }

    for (int i = 0; i <= 5 - 3; ++i) {
        for (int j = 0; j <= 5 - 3; ++j) {
            if (board[i][j] == sym &&
                board[i + 1][j + 1] == sym &&
                board[i + 2][j + 2] == sym)
                cnt++;
        }
    }

    for (int i = 2; i < 5; ++i) {
        for (int j = 0; j <= 5 - 3; ++j) {
            if (board[i][j] == sym &&
                board[i - 1][j + 1] == sym &&
                board[i - 2][j + 2] == sym)
                cnt++;
        }
    }

    return cnt;
}

bool Game3Board::is_win(Player<char>* p) {
    if (n_moves < 24)
        return false;

    char me = p->get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';

    int mySeq = count_sequences(me);
    int oppSeq = count_sequences(opp);

    return mySeq > oppSeq;
}

bool Game3Board::is_lose(Player<char>* p) {
    if (n_moves < 24)
        return false;

    char me = p->get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';

    int mySeq = count_sequences(me);
    int oppSeq = count_sequences(opp);

    return mySeq < oppSeq;
}

bool Game3Board::is_draw(Player<char>* p) {
    if (n_moves < 24)
        return false;

    int xSeq = count_sequences('X');
    int oSeq = count_sequences('O');

    return xSeq == oSeq;
}

bool Game3Board::game_is_over(Player<char>* p) {
    return n_moves >= 24;
}
