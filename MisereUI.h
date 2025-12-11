/**
 * @file MisereUI.h
 * @brief UI and computer player logic for Misere Tic-Tac-Toe.
 */

#pragma once
#include "framework/BoardGame_Classes.h"

 /**
  * @class MisereUI
  * @brief UI class for Misere Tic-Tac-Toe game.
  *
  * It handles human input and provides a simple AI computer player
  * that tries to avoid losing by not creating three-in-a-row.
  */
class MisereUI : public UI<char> {
public:
    /**
     * @brief Construct Misere UI with a title and cell width.
     */
    MisereUI();

    /**
     * @brief Get a move for the given player.
     *
     * For HUMAN players, it reads row and column from input.
     * For COMPUTER players, it selects a move that tries to
     * avoid creating a losing line.
     */
    Move<char>* get_move(Player<char>* p) override;

    /**
     * @brief Create a new player instance.
     */
    Player<char>* create_player(std::string& name, char symbol, PlayerType type) override;
};
