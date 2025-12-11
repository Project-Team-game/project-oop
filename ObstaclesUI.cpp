#include "ObstaclesUI.h"
#include <iostream>
#include <cstdlib>
ObstaclesUI::ObstaclesUI() : UI<char>("Obstacles Game", 2) {}

Move<char>* ObstaclesUI::get_move(Player<char>* p) {
    Board<char>* b = p->get_board_ptr();
    int rows = b->get_rows();
    int cols = b->get_columns();
    auto mat = b->get_board_matrix();
    if (p->get_type() == PlayerType::COMPUTER) {
        int r, c;
        do {
            r = std::rand() % rows;
            c = std::rand() % cols;
        } while (mat[r][c] == 'X' || (mat[r][c] != 0 && mat[r][c] != ' '));

        std::cout << p->get_name() << " (Computer) plays: "
            << r << " " << c << "\n";

        return new Move<char>(r, c, p->get_symbol());
    }
    int r, c;
    std::cout << p->get_name() << " enter row col: ";
    std::cin >> r >> c;
    return new Move<char>(r, c, p->get_symbol());
}


Player<char>* ObstaclesUI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}
