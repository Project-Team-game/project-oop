#include "SUSUI.h"
#include "SUSBoard.h"
#include <iostream>

SUSUI::SUSUI() : UI<char>("SUS Game", 3) {}

bool SUSUI::forms_SUS(const std::vector<std::vector<char>>& m,
    int r, int c, char ch) const {
    if (m[r][c] != ' ') return false;

    auto t = m;
    t[r][c] = ch;

    for (int i = 0; i < 3; i++)
        if (t[i][0] == 'S' && t[i][1] == 'U' && t[i][2] == 'S')
            return true;

    for (int j = 0; j < 3; j++)
        if (t[0][j] == 'S' && t[1][j] == 'U' && t[2][j] == 'S')
            return true;

    if (t[0][0] == 'S' && t[1][1] == 'U' && t[2][2] == 'S') return true;
    if (t[0][2] == 'S' && t[1][1] == 'U' && t[2][0] == 'S') return true;

    return false;
}

bool SUSUI::block_SUS_center(const std::vector<std::vector<char>>& m,
    int& br, int& bc) const {
    if (m[1][1] == ' ' &&
        ((m[0][0] == 'S' && m[2][2] == 'S') ||
            (m[0][2] == 'S' && m[2][0] == 'S')))
    {
        br = 1; bc = 1;
        return true;
    }
    return false;
}

Move<char>* SUSUI::get_move(Player<char>* p) {
    auto board = p->get_board_ptr()->get_board_matrix();
    char sym = p->get_symbol();

    if (p->get_type() == PlayerType::HUMAN) {
        int r, c;
        std::cout << p->get_name() << " (" << sym << ") enter row: ";
        std::cin >> r;
        std::cout << "Enter column: ";
        std::cin >> c;
        return new Move<char>(r, c, sym);
    }

    int r = -1, c = -1;

    if (sym == 'S') {
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (forms_SUS(board, i, j, 'S')) {
                    r = i; c = j;
                    goto done;
                }
    }

    if (sym == 'U') {
        if (block_SUS_center(board, r, c))
            goto done;
    }

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == ' ') {
                r = i; c = j;
                goto done;
            }

done:
    return new Move<char>(r, c, sym);
}

Player<char>* SUSUI::create_player(std::string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}
