#include "Pyramid_UI.h"
#include <iostream>
using namespace std;

Pyramid_UI::Pyramid_UI() : UI<char>("Pyramid Tic-Tac-Toe Game", 2) {}


static bool check_win_matrix(const vector<vector<char>>& mat, char sym) {
  
    if (mat[1][0] == sym && mat[1][1] == sym && mat[1][2] == sym)
             return true;
   
    if (mat[2][0] == sym && mat[2][1] == sym && mat[2][2] == sym)
        return true;
   
    if (mat[0][1] == sym && mat[1][1] == sym && mat[2][1] == sym)
        return true;

    return false;
}

void Pyramid_UI::choose_ai_move(Board<char>* boardPtr,
    char sym, int& r, int& c) {
    auto* pBoard = dynamic_cast<Pyramid_Board*>(boardPtr);

    auto mat = boardPtr->get_board_matrix();
    char opp = (sym == 'X' ? 'O' : 'X');

    if (pBoard) {
        for (int i = 0; i < (int)mat.size(); ++i) {
            for (int j = 0; j < (int)mat[i].size(); ++j) {
                if (!pBoard->is_valid_pyramid_cell(i, j)) continue;
                if (mat[i][j] != ' ') continue;

                auto test = mat;
                test[i][j] = sym;
                if (check_win_matrix(test, sym)) {
                    r = i; c = j;
                    return;
                }
            }
        }
        for (int i = 0; i < (int)mat.size(); ++i) {
            for (int j = 0; j < (int)mat[i].size(); ++j) {
                if (!pBoard->is_valid_pyramid_cell(i, j)) continue;
                if (mat[i][j] != ' ') continue;

                auto test = mat;
                test[i][j] = opp;
                if (check_win_matrix(test, opp)) {
                    r = i; c = j;
                    return;
                }
            }
        }
        for (int i = 0; i < (int)mat.size(); ++i) {
            for (int j = 0; j < (int)mat[i].size(); ++j) {
                if (!pBoard->is_valid_pyramid_cell(i, j)) continue;
                if (mat[i][j] == ' ') {
                    r = i; c = j;
                    return;
                }
            }
        }
    }
    for (int i = 0; i < (int)mat.size(); ++i) {
        for (int j = 0; j < (int)mat[i].size(); ++j) {
            if (mat[i][j] == ' ') {
                r = i; c = j;
                return;
            }
        }
    }
    r = 0; c = 1;
}
Move<char>* Pyramid_UI::get_move(Player<char>* player) {
    Board<char>* b = player->get_board_ptr();
    char sym = player->get_symbol();

    if (player->get_type() == PlayerType::COMPUTER) {
        int r, c;
        choose_ai_move(b, sym, r, c);
        cout << player->get_name() << " (Computer) plays: "
            << r << " " << c << "\n";
        return new Move<char>(r, c, sym);
    }
    else {
        int r, c;
        cout << player->get_name() << " (" << sym
            << ") enter row and column: ";
        cin >> r >> c;
        return new Move<char>(r, c, sym);
    }
}

Player<char>* Pyramid_UI::create_player(string& name,
    char symbol,
    PlayerType type) {
    return new Player<char>(name, symbol, type);
}
