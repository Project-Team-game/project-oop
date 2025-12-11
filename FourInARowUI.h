#ifndef FOURINAROWUI_H
#define FOURINAROWUI_H

#include "framework/BoardGame_Classes.h"
#include "FourInARowBoard.h"
#include <string>

/**
 * @file FourInARowUI.h
 * @brief UI class for Four-in-a-Row. Handles user input & simple AI.
 */

class FourInARowUI : public UI<char> {
public:
    FourInARowUI();

    /** Get next move from human or computer */
    Move<char>* get_move(Player<char>* player) override;

    /** Create a player object (helper used from main) */
    Player<char>* create_player(std::string& name, char symbol, PlayerType type) override;

private:
    /** AI: choose column for given board and symbol */
    int choose_ai_column(Board<char>* boardPtr, char sym);
};

#endif // FOURINAROWUI_H
