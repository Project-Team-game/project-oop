/**
 * @file SUSBoard.h
 * @brief Board class for the S-U-S game (3x3).
 */

#pragma once
#include "framework/BoardGame_Classes.h"

 /**
  * @class SUSBoard
  * @brief Implements the rules of the S-U-S 3x3 game.
  *
  * Player wins when he makes at least ONE "S-U-S" pattern.
  */
class SUSBoard : public Board<char> {
public:

    /**
     * @brief Construct empty 3x3 board.
     */
    SUSBoard();

    /**
     * @brief Apply move on board.
     * @param mv Move pointer.
     * @return true if move is valid.
     */
    bool update_board(Move<char>* mv) override;

    /**
     * @brief Check if player wins by forming S-U-S.
     */
    bool is_win(Player<char>* p) override;

    /**
     * @brief SUS game has no "lose" condition.
     */
    bool is_lose(Player<char>* p) override { return false; }

    /**
     * @brief Check if all cells are full with no winner.
     */
    bool is_draw(Player<char>* p) override;

    /**
     * @brief Game ends when win OR draw.
     */
    bool game_is_over(Player<char>* p) override;

private:
    /**
     * @brief Count S-U-S patterns on board.
     */
    int count_SUS();
};
