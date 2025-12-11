/**
 * @file ObstaclesUI.h
 * @brief Declares the user interface for the Obstacles Tic Tac Toe game.
 *
 * The UI handles input from human players and random-move generation
 * for computer-controlled players.
 */

#pragma once
#include "framework/BoardGame_Classes.h"
#include <iostream>

 /**
  * @class ObstaclesUI
  * @brief Console UI for the 6x6 tic-tac-toe game containing obstacles.
  *
  * The UI simply collects move coordinates. The board itself decides
  * whether the move is allowed (blocked cell, out of range, etc.).
  */
class ObstaclesUI : public UI<char> {
public:

    /**
     * @brief Constructs the UI and prints a short header message.
     */
    ObstaclesUI();

    /**
     * @brief Gets a move from either a human or computer player.
     *
     * Human player:
     *    - Enters row and column manually.
     *
     * Computer player:
     *    - Randomly picks a valid cell that is not an obstacle.
     *
     * @param p Pointer to the player making the move.
     * @return Pointer to the created Move object.
     */
    Move<char>* get_move(Player<char>* p) override;

    /**
     * @brief Creates a player object for the Obstacles game.
     *
     * @param name Player's name.
     * @param symbol Player's symbol ('X' or 'O').
     * @param type Player type (HUMAN or COMPUTER).
     * @return Pointer to the new player.
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;
};
