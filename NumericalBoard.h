/**
 * @file NumericalBoard.h
 * @brief Declares the board class for the Numerical Tic Tac Toe game (sum = 15).
 *
 * Players place numbers on a 3x3 grid. Each number can only be used once.
 * A player wins when three selected numbers in a row, column or diagonal
 * add up to 15.
 */

#pragma once
#include "framework/BoardGame_Classes.h"
#include <vector>
#include <set>

 /**
  * @class NumericalBoard
  * @brief Implements the logic for a 3x3 Numerical Tic Tac Toe board.
  *
  * The board stores integers instead of characters. Each player places numbers
  * in empty cells, and numbers cannot repeat. A winning line is any three
  * numbers summing to 15.
  */
class NumericalBoard : public Board<int> {
public:

    /**
     * @brief Creates a 3x3 board initialized with zeros.
     */
    NumericalBoard();

    /**
     * @brief Attempts to apply a move to the board.
     *
     * A move is valid if:
     * - The target cell is inside bounds.
     * - The cell is empty (value = 0).
     * - The number has not been used before by any player.
     *
     * @param move Pointer to the player's move.
     * @return true if the move is valid and applied.
     */
    bool update_board(Move<int>* move) override;

    /**
     * @brief Checks if the player has a winning 15-sum line.
     *
     * @param p Pointer to the player.
     * @return true if the board has any 15-sum row/column/diagonal.
     */
    bool is_win(Player<int>* p) override;

    /**
     * @brief Numerical Tic Tac Toe does not use a special lose condition.
     *
     * @param p Pointer to the player.
     * @return false always (lose is not defined separately).
     */
    bool is_lose(Player<int>* p) override;

    /**
     * @brief Checks if the game is a draw.
     *
     * A draw occurs when all cells are full, and no 15-sum line exists.
     *
     * @param p Pointer to any player.
     * @return true if the game ended with a draw.
     */
    bool is_draw(Player<int>* p) override;

    /**
     * @brief Determines if the game is over.
     *
     * The game ends when a 15-sum line appears or all cells are filled.
     *
     * @param p Pointer to any player.
     * @return true if the game has finished.
     */
    bool game_is_over(Player<int>* p) override;

private:
    /**
     * @brief Tracks all numbers that have already been used.
     */
    std::set<int> usedNumbers;
};
