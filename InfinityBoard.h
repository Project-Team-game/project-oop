#pragma once
#include "framework/BoardGame_Classes.h"
#include <vector>
#include <map>

using namespace std;

class InfinityBoard : public Board<char> {
private:
    map<char, vector<pair<int, int>>> moves_history;

public:
    InfinityBoard();
    bool update_board(Move<char>* move) override;

    bool is_win(Player<char>* p) override;
    bool is_lose(Player<char>* p) override;

    bool is_draw(Player<char>* p) override;

    bool game_is_over(Player<char>* p) override;
};