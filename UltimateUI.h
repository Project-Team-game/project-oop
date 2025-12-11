
#pragma once
#include "framework/BoardGame_Classes.h"
#include "UltimateBoard.h"
#include <string>
class UltimateUI : public UI<char> {
public:
    UltimateUI();

    Move<char>* get_move(Player<char>* p) override;

    Player<char>* create_player(std::string& name,
        char symbol,
        PlayerType type) override;
};

