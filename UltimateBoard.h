#pragma once

#include "framework/BoardGame_Classes.h"
class UltimateBoard : public Board<char> {
    char mainGrid[3][3];

public:
    UltimateBoard();
    bool update_board(Move<char>* mv) override;

    bool is_win(Player<char>* p) override;
    bool is_lose(Player<char>* p) override;

    bool is_draw(Player<char>* p) override;

    bool game_is_over(Player<char>* p) override;

private:
    char check_small_winner(int bigR, int bigC) const;
    bool small_board_full(int bigR, int bigC) const;
    bool all_small_finished() const;
    bool check_main_win(char sym) const;
};
