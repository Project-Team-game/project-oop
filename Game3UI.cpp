
#include "Game3UI.h"
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using std::vector;
static int count_sequences_mat(const vector<vector<char>>& mat, char sym) {
    if (sym == ' ')
        return 0;

    int cnt = 0;

    for (int i = 0; i < 5; ++i)
        for (int j = 0; j <= 5 - 3; ++j)
            if (mat[i][j] == sym && mat[i][j + 1] == sym && mat[i][j + 2] == sym)
                cnt++;

    for (int j = 0; j < 5; ++j)
        for (int i = 0; i <= 5 - 3; ++i)
            if (mat[i][j] == sym && mat[i + 1][j] == sym && mat[i + 2][j] == sym)
                cnt++;

    for (int i = 0; i <= 5 - 3; ++i)
        for (int j = 0; j <= 5 - 3; ++j)
            if (mat[i][j] == sym && mat[i + 1][j + 1] == sym && mat[i + 2][j + 2] == sym)
                cnt++;

    for (int i = 2; i < 5; ++i)
        for (int j = 0; j <= 5 - 3; ++j)
            if (mat[i][j] == sym && mat[i - 1][j + 1] == sym && mat[i - 2][j + 2] == sym)
                cnt++;

    return cnt;
}

Game3UI::Game3UI() : UI<char>("5x5 Tic Tac Toe", 2) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
}

Move<char>* Game3UI::get_move(Player<char>* p) {
    Board<char>* b = p->get_board_ptr();
    vector<vector<char>> mat = b->get_board_matrix();
    int rows = b->get_rows();
    int cols = b->get_columns();

    char mySym = p->get_symbol();
    char oppSym = (mySym == 'X') ? 'O' : 'X';

    int r = 0, c = 0;

    if (p->get_type() == PlayerType::COMPUTER) {
    
        vector<std::pair<int, int>> empties;
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                if (mat[i][j] == ' ')
                    empties.push_back({ i, j });
            }
        }

        if (empties.empty()) {
            return new Move<char>(0, 0, mySym);
        }

        int bestScore = -1000000;
        int bestR = empties[0].first;
        int bestC = empties[0].second;

        for (auto cell : empties) {
            vector<vector<char>> test = mat;
            test[cell.first][cell.second] = mySym;

            int mySeq = count_sequences_mat(test, mySym);
            int oppSeq = count_sequences_mat(test, oppSym);

            int score = mySeq - oppSeq;

            if (score > bestScore) {
                bestScore = score;
                bestR = cell.first;
                bestC = cell.second;
            }
        }

        r = bestR;
        c = bestC;

        std::cout << p->get_name() << " (Computer) plays: "
            << r << " " << c << "\n";
    }
    else {
        std::cout << p->get_name() << " enter row and column: ";
        std::cin >> r >> c;
    }

    return new Move<char>(r, c, mySym);
}

Player<char>* Game3UI::create_player(std::string& name,
    char symbol,
    PlayerType type) {
    return new Player<char>(name, symbol, type);
}
