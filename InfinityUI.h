#pragma once
#include "framework/BoardGame_Classes.h"

class InfinityUI : public UI<char> {
public:
    InfinityUI();
    Move<char>* get_move(Player<char>* p) override;

    Player<char>* create_player(string& name, char symbol, PlayerType type) override;
};