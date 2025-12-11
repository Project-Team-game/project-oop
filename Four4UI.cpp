#include "Four4UI.h"
#include "Four4Board.h"
#include <iostream>
#include <vector>
#include <cstdlib>

using namespace std;

Four4UI::Four4UI()
    : UI<char>("4x4 Tic-Tac-Toe (Moving Tokens)", 2) {}

Move<char>* Four4UI::get_move(Player<char>* p) {
    Board<char>* b = p->get_board_ptr();
    auto mat = b->get_board_matrix();
    int rows = b->get_rows();
    int cols = b->get_columns();

    int fr, fc, tr, tc;

    if (p->get_type() == PlayerType::COMPUTER) {
        struct Option { int fr, fc, tr, tc; };
        vector<Option> moves;

        char sym = p->get_symbol();
        static const int dr[4] = { -1, 1, 0, 0 };
        static const int dc[4] = { 0, 0,-1, 1 };

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (mat[r][c] != sym) continue;

                for (int k = 0; k < 4; ++k) {
                    int nr = r + dr[k];
                    int nc = c + dc[k];
                    if (nr >= 0 && nr < rows &&
                        nc >= 0 && nc < cols &&
                        mat[nr][nc] == '.') {
                        moves.push_back({ r, c, nr, nc });
                    }
                }
            }
        }

        if (moves.empty()) 
        {
    
            return new Four4Move(0, 0, 0, 0, p->get_symbol());
        }

        int idx = rand() % moves.size();
        fr = moves[idx].fr;
        fc = moves[idx].fc;
        tr = moves[idx].tr;
        tc = moves[idx].tc;

        cout << p->get_name() << " (Computer) moves from ("
            << fr << "," << fc << ") to ("
            << tr << "," << tc << ")\n";
    }
    else {
        cout << p->get_name() << " (" << p->get_symbol() << ")\n";
        cout << "Enter FROM row and column (0-3 0-3): ";
        cin >> fr >> fc;
        cout << "Enter TO row and column (0-3 0-3): ";
        cin >> tr >> tc;
    }

    return new Four4Move(fr, fc, tr, tc, p->get_symbol());
}

Player<char>* Four4UI::create_player(std::string& name,
    char symbol,
    PlayerType type) {
    return new Player<char>(name, symbol, type);
}
