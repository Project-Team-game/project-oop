#include "MisereUI.h"
#include "MisereBoard.h"
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using std::vector;

static bool has_three_in_a_row_mat(const vector<vector<char>>& mat, char sym) {
    if (sym == ' ')
        return false;

    for (int i = 0; i < 3; ++i)
        if (mat[i][0] == sym && mat[i][1] == sym && mat[i][2] == sym)
            return true;

    for (int j = 0; j < 3; ++j)
        if (mat[0][j] == sym && mat[1][j] == sym && mat[2][j] == sym)
            return true;

    if (mat[0][0] == sym && mat[1][1] == sym && mat[2][2] == sym)
        return true;
    if (mat[0][2] == sym && mat[1][1] == sym && mat[2][0] == sym)
        return true;

    return false;
}
static int count_two_in_row_threats(const vector<vector<char>>& mat,
    char oppSym) {
    int threats = 0;

    for (int i = 0; i < 3; ++i) {
        int cnt = 0, empty = 0;
        for (int j = 0; j < 3; ++j) {
            if (mat[i][j] == oppSym) cnt++;
            else if (mat[i][j] == ' ') empty++;
        }
        if (cnt == 2 && empty == 1) threats++;
    }

    for (int j = 0; j < 3; ++j) {
        int cnt = 0, empty = 0;
        for (int i = 0; i < 3; ++i) {
            if (mat[i][j] == oppSym) cnt++;
            else if (mat[i][j] == ' ') empty++;
        }
        if (cnt == 2 && empty == 1) threats++;
    }

    {
        int cnt = 0, empty = 0;
        for (int i = 0; i < 3; ++i) {
            char v = mat[i][i];
            if (v == oppSym) cnt++;
            else if (v == ' ') empty++;
        }
        if (cnt == 2 && empty == 1) threats++;
    }

    {
        int cnt = 0, empty = 0;
        for (int i = 0; i < 3; ++i) {
            char v = mat[i][2 - i];
            if (v == oppSym) cnt++;
            else if (v == ' ') empty++;
        }
        if (cnt == 2 && empty == 1) threats++;
    }

    return threats;
}

MisereUI::MisereUI() : UI<char>("Misere Tic Tac Toe Game", 2) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
}

Move<char>* MisereUI::get_move(Player<char>* p) {
    Board<char>* b = p->get_board_ptr();
    vector<vector<char>> mat = b->get_board_matrix();
    int rows = b->get_rows();
    int cols = b->get_columns();

    char mySym = p->get_symbol();
    char oppSym = (mySym == 'X') ? 'O' : 'X';

    int r = 0, c = 0;

    if (p->get_type() == PlayerType::COMPUTER) {
        vector<std::pair<int, int>> empties;
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                if (mat[i][j] == ' ')
                    empties.push_back({ i, j });

        if (empties.empty())
            return new Move<char>(0, 0, mySym);

        int bestScore = 1000000;
        int bestR = empties[0].first;
        int bestC = empties[0].second;

        for (auto cell : empties) {
            vector<vector<char>> test = mat;
            test[cell.first][cell.second] = mySym;

            if (has_three_in_a_row_mat(test, mySym))
                continue;

            int threatCount = count_two_in_row_threats(test, oppSym);

            if (threatCount < bestScore) {
                bestScore = threatCount;
                bestR = cell.first;
                bestC = cell.second;
            }
        }

        if (bestScore == 1000000) {
            bestR = empties[0].first;
            bestC = empties[0].second;
        }

        r = bestR;
        c = bestC;

        std::cout << p->get_name() << " (Computer) plays: "
            << r << " " << c << "\n";

        return new Move<char>(r, c, mySym);
    }
    else {
        std::cout << p->get_name() << " enter row and column: ";
        std::cin >> r >> c;
        return new Move<char>(r, c, mySym);
    }
}

Player<char>* MisereUI::create_player(std::string& name,
    char symbol,
    PlayerType type) {
    return new Player<char>(name, symbol, type);
}
