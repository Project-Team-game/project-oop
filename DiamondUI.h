/**
 * @file DiamondUI.h
 * @brief UI class and simple AI for Diamond Tic-Tac-Toe.
 */

#pragma once

#include "framework/BoardGame_Classes.h"

 /**
  * @class DiamondUI
  * @brief Handles input/output for the Diamond game.
  *
  * Human players enter row and column.
  * Computer player uses a simple heuristic (center and cross cells).
  */
class DiamondUI : public UI<char> {
public:
    /**
     * @brief Construct Diamond UI with a small title.
     */
    DiamondUI();

    /**
     * @brief Get move from human or computer player.
     *
     * - HUMAN: asks user to enter row and column.
     * - COMPUTER: chooses a “good” cell inside the diamond.
     */
    Move<char>* get_move(Player<char>* p) override;

    /**
     * @brief Create a new player (human or computer).
     *
     * @param name player name (input/output string).
     * @param symbol player's symbol ('X' or 'O').
     * @param type player type (HUMAN or COMPUTER).
     * @return allocated player pointer.
     */
    Player<char>* create_player(std::string& name,char symbol,PlayerType type) override;
};
