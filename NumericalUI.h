/**
 * @file NumericalUI.h
 * @brief Declares the UI class for the Numerical Tic Tac Toe game.
 *
 * The UI handles reading integer moves from players, as well
 * as creating players for this special numeric version of tic tac toe.
 */

#pragma once
#include "framework/BoardGame_Classes.h"
#include <iostream>

 /**
  * @class NumericalUI
  * @brief Text-based user interface for the Numerical Tic Tac Toe game.
  *
  * Supports both human and computer players. Human players type coordinates,
  * while computer players choose random empty locations.
  */
class NumericalUI : public UI<int> {
public:

    /**
     * @brief UI constructor that prints a short welcome message.
     */
    NumericalUI();

    /**
     * @brief Obtains a move from a human or computer player.
     *
     * Human players manually enter row and column.
     * Computer players choose a random empty cell.
     *
     * @param p Pointer to the player making the move.
     * @return Pointer to a newly allocated Move object.
     */
    Move<int>* get_move(Player<int>* p) override;

    /**
     * @brief Creates a player object for this numerical game.
     *
     * @param name Player's name.
     * @param symbol Player's numeric symbol.
     * @param type Player type (HUMAN or COMPUTER).
     * @return Pointer to the created player.
     */
    Player<int>* create_player(string& name,
        int symbol,
        PlayerType type) override;
};
