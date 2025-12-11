/**
 * @file DiamondBoard.h
 * @brief Board class for the Diamond Tic-Tac-Toe game (5x5 diamond).
 */

#pragma once

#include "framework/BoardGame_Classes.h"
#include <vector>
#include <cmath>

 /**
  * @class DiamondBoard
  * @brief 5x5 board where only the diamond cells are used.
  *
  * The valid cells form a diamond shape inside the 5x5 matrix.
  * A player wins if he has a line of length 3 and another line
  * of length 4 in different directions inside the diamond.
  */
class DiamondBoard : public Board<char> {
public:
    /**
     * @brief Construct an empty 5x5 diamond board.
     *
     * All cells are initialised to space ' '.
     */
    DiamondBoard();

    /**
     * @brief Try to apply a move to the board.
     *
     * The move is valid only if:
     *   - The position is inside the diamond.
     *   - The cell is empty.
     *
     * @param mv pointer to move (row, col, symbol).
     * @return true if the move was accepted, false otherwise.
     */
    bool update_board(Move<char>* mv) override;

    /**
     * @brief Check if the given player has won.
     *
     * A win means the player has:
     *   - one line of length 3, and
     *   - one line of length 4,
     * in different directions.
     *
     * @param p pointer to player.
     * @return true if this player satisfies the winning condition.
     */
    bool is_win(Player<char>* p) override;

    /**
     * @brief There is no lose condition in this game.
     *
     * @param p pointer to player (unused).
     * @return always false.
     */
    bool is_lose(Player<char>* p) override;

    /**
     * @brief Check if the game is a draw.
     *
     * The game is a draw if all diamond cells are used and
     * the player does not satisfy the winning condition.
     *
     * @param p pointer to player.
     * @return true if draw, false otherwise.
     */
    bool is_draw(Player<char>* p) override;

    /**
     * @brief Check if the game is over (win or draw).
     *
     * @param p pointer to current player.
     * @return true if game finished.
     */
    bool game_is_over(Player<char>* p) override;

private:
    /**
     * @brief Check if (r,c) is inside the diamond area.
     *
     * Diamond is defined by |r-2| + |c-2| <= 2.
     *
     * @param r row index.
     * @param c column index.
     * @return true if inside the diamond.
     */
    bool inside_diamond(int r, int c) const;

    /**
     * @brief Check if there is a line of given length and direction.
     *
     * Directions:
     *   0 = horizontal, 1 = vertical,
     *   2 = main diagonal, 3 = anti diagonal.
     *
     * @param sym symbol to search for.
     * @param len length of the line (3 or 4).
     * @param dir line direction (0..3).
     * @return true if such line exists.
     */
    bool has_line(char sym, int len, int dir) const;
};
