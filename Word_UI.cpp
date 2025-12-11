#include "WordUI.h"
#include "WordBoard.h"
#include <iostream>
#include <vector>
#include <cctype>
#include <cstdlib>
#include <ctime>

using std::vector;

WordUI::WordUI() : UI<char>("Word Tic-Tac-Toe", 2) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
}

Move<char>* WordUI::get_move(Player<char>* p) {
    Board<char>* baseBoard = p->get_board_ptr();
    vector<vector<char>> mat = baseBoard->get_board_matrix();
    int rows = baseBoard->get_rows();
    int cols = baseBoard->get_columns();

    char mySym = p->get_symbol();

    int r = 0;
    int c = 0;
    char letter = 'A';

    if (p->get_type() == PlayerType::COMPUTER) {
        WordBoard* wBoard = dynamic_cast<WordBoard*>(baseBoard);

        vector<std::pair<int, int>> empties;
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                if (mat[i][j] == ' ')
                    empties.push_back({ i, j });
            }
        }

        if (wBoard && !empties.empty()) {
           
            for (auto cell : empties) {
                int rr = cell.first;
                int cc = cell.second;

                for (char ch = 'A'; ch <= 'Z'; ++ch) {
                    if (wBoard->would_form_word_if(rr, cc, ch)) {
                        r = rr;
                        c = cc;
                        letter = ch;
                        std::cout << p->get_name() << " (Computer) plays winning move: "
                            << r << " " << c << " " << letter << "\n";
                        return new Move<char>(r, c, letter);
                    }
                }
            }

            r = empties[0].first;
            c = empties[0].second;

            const char candidates[] = { 'A', 'E', 'S', 'T', 'O', 'R', 'N', 'I', 'L' };
            int idx = std::rand() % 9;
            letter = candidates[idx];

            std::cout << p->get_name() << " (Computer) plays: "
                << r << " " << c << " " << letter << "\n";
            return new Move<char>(r, c, letter);
        }
        else {
            
            return new Move<char>(0, 0, 'A');
        }
    }
    else {
        std::cout << p->get_name() << " enter row, column and letter: ";
        std::cin >> r >> c >> letter;
        letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
        return new Move<char>(r, c, letter);
    }
}

Player<char>* WordUI::create_player(std::string& name,
    char symbol,
    PlayerType type) {
    return new Player<char>(name, symbol, type);
}
