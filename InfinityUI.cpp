#include "InfinityUI.h"
#include <iostream>
#include <cstdlib> 

InfinityUI::InfinityUI() : UI<char>("Infinity Tic-Tac-Toe", 2) {
}

Move<char>* InfinityUI::get_move(Player<char>* p) {
    int r, c;
    Board<char>* b = p->get_board_ptr();

    if (p->get_type() == PlayerType::COMPUTER) {
        int rows = b->get_rows();
        int cols = b->get_columns();

        do {
            r = rand() % rows;
            c = rand() % cols;
        } while (b->get_board_matrix()[r][c] != 0 && b->get_board_matrix()[r][c] != ' ');

        cout << p->get_name() << " (Computer) chooses: " << r << " " << c << endl;
    }
    else {
        cout << p->get_name() << " (" << p->get_symbol() << ") enter row and col: ";
        cin >> r >> c;
    }

    return new Move<char>(r, c, p->get_symbol());
}

Player<char>* InfinityUI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}