#include "MemoryUI.h"
#include <cstdlib>
#include <vector>
#include <iostream>

MemoryUI::MemoryUI() : UI<char>("Memory Tic Tac Toe", 2) {}

Move<char>* MemoryUI::get_move(Player<char>* p) {
    Board<char>* b = p->get_board_ptr();
    auto mat = b->get_board_matrix();
    int rows = b->get_rows();
    int cols = b->get_columns();

    int r, c;

    if (p->get_type() == PlayerType::COMPUTER) {
        std::vector<std::pair<int, int>> empty;

        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                if (mat[i][j] == ' ')
                    empty.push_back({ i, j });

        if (empty.empty()) 
        {

            return new Move<char>(0, 0, p->get_symbol());
        }

        int idx = std::rand() % empty.size();
        r = empty[idx].first;
        c = empty[idx].second;

        std::cout << p->get_name()
            << " (Computer) plays: "
            << r << " " << c << "\n";
    }
    else {
        std::cout << p->get_name()
            << " enter row and column: ";
        std::cin >> r >> c;
    }

    return new Move<char>(r, c, p->get_symbol());
}

Player<char>* MemoryUI::create_player(std::string& name,
    char symbol,
    PlayerType type) {
    return new Player<char>(name, symbol, type);
}

void MemoryUI::display_board_matrix(
    const std::vector<std::vector<char>>& mat) const {

    if (mat.empty() || mat[0].empty()) return;

    int rows = (int)mat.size();
    int cols = (int)mat[0].size();

    std::cout << "\n    ";
    for (int j = 0; j < cols; ++j)
        std::cout << std::setw(cell_width + 1) << j;
    std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";

    for (int i = 0; i < rows; ++i) {
        std::cout << std::setw(2) << i << " |";
        for (int j = 0; j < cols; ++j) {
            char shown = (mat[i][j] == ' ') ? ' ' : '*';
            std::cout << std::setw(cell_width) << shown << " |";
        }
        std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";
    }
    std::cout << std::endl;
}
