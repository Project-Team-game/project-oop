#include "NumericalUI.h"
#include <iostream>
#include <cstdlib>
NumericalUI::NumericalUI()
    : UI<int>("Starting Numerical Game", 3) {}

Move<int>* NumericalUI::get_move(Player<int>* p) {
    Board<int>* b = p->get_board_ptr();
    auto mat = b->get_board_matrix();
    int rows = b->get_rows();
    int cols = b->get_columns();

    if (p->get_type() == PlayerType::COMPUTER) {
        int r, c;
        do {
            r = std::rand() % rows;
            c = std::rand() % cols;
        } while (mat[r][c] != 0); 

        std::cout << p->get_name() << " (Computer) plays: "
            << r << " " << c << "\n";

        return new Move<int>(r, c, p->get_symbol());
    }
    int r, c;
    std::cout << p->get_name() << " enter row col: ";
    std::cin >> r >> c;
    return new Move<int>(r, c, p->get_symbol());
}


Player<int>* NumericalUI::create_player(string& name, int symbol, PlayerType type) {
    return new Player<int>(name, symbol, type);
}
