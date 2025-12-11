#include "UltimateUI.h"
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using std::cin;
using std::cout;
using std::vector;

UltimateUI::UltimateUI() : UI<char>("Ultimate Tic Tac Toe (3x3 of 3x3)", 2) {
    std::srand((unsigned)std::time(nullptr));
}

Move<char>* UltimateUI::get_move(Player<char>* p) {
    Board<char>* b = p->get_board_ptr();
    vector<vector<char>> mat = b->get_board_matrix();
    int R = (int)mat.size();
    int C = (R > 0) ? (int)mat[0].size() : 0;
    char sym = p->get_symbol();

    if (p->get_type() == PlayerType::COMPUTER) {
        vector<std::pair<int, int>> empties;
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c)
                if (mat[r][c] == ' ')
                    empties.push_back({ r, c });

        if (empties.empty())
        {
            return new Move<char>(0, 0, sym);
        }

        int idx = std::rand() % (int)empties.size();
        int r = empties[idx].first;
        int c = empties[idx].second;

        cout << p->get_name() << " (Computer) plays at big("
            << r / 3 << "," << c / 3 << "), cell("
            << r % 3 << "," << c % 3 << ")\n";

        return new Move<char>(r, c, sym);
    }

    int bigR, bigC, smallR, smallC;
    cout << p->get_name() << " (" << sym << ") choose big row (0-2): ";
    cin >> bigR;
    cout << "Choose big column (0-2): ";
    cin >> bigC;
    cout << "Choose small row inside board (0-2): ";
    cin >> smallR;
    cout << "Choose small column inside board (0-2): ";
    cin >> smallC;

    int r = bigR * 3 + smallR;
    int c = bigC * 3 + smallC;

    return new Move<char>(r, c, sym);
}

Player<char>* UltimateUI::create_player(std::string& name,
    char symbol,
    PlayerType type) {
    return new Player<char>(name, symbol, type);
}
