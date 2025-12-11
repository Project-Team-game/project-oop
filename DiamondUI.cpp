#include "DiamondUI.h"
#include <iostream>
#include <vector>
#include <cstdlib>
#include <cmath>

using std::vector;
using std::pair;
using std::make_pair;

static bool inside_diamond_ui(int r, int c) {
    int center = 2;
    if (r < 0 || r >= 5 || c < 0 || c >= 5)
        return false;
    return std::abs(r - center) + std::abs(c - center) <= 2;
}

DiamondUI::DiamondUI() : UI<char>("Diamond Game", 2) {}

Move<char>* DiamondUI::get_move(Player<char>* p) {
    Board<char>* b = p->get_board_ptr();
    vector<vector<char>> mat = b->get_board_matrix();
    int rows = b->get_rows();
    int cols = b->get_columns();

    int r = 0, c = 0;

    if (p->get_type() == PlayerType::COMPUTER) {
        vector<pair<int, int>> good;
        vector<pair<int, int>> empty;

        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                if (!inside_diamond_ui(i, j))
                    continue;
                if (mat[i][j] != ' ')
                    continue;

                empty.push_back(make_pair(i, j));

                if ((i == 2 && j == 2) || i == 2 || j == 2) {
                    good.push_back(make_pair(i, j));
                }
            }
        }

        if (!good.empty()) {
            r = good[0].first;
            c = good[0].second;
        }
        else if (!empty.empty()) {

            r = empty[0].first;
            c = empty[0].second;
        }
        else {
            r = c = 0; 
        }

        std::cout << p->get_name() << " (Computer) plays: "
            << r << " " << c << "\n";

        return new Move<char>(r, c, p->get_symbol());
    }
    else {
        std::cout << p->get_name() << " enter row and column: ";
        std::cin >> r >> c;
        return new Move<char>(r, c, p->get_symbol());
    }
}

Player<char>* DiamondUI::create_player(std::string& name,
    char symbol,
    PlayerType type) {
    return new Player<char>(name, symbol, type);
}
