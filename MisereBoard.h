/**
 * @file MisereBoard.h
 * @brief Board class for Misere Tic-Tac-Toe (inverse 3x3 game).
 */

#pragma once
#include "framework/BoardGame_Classes.h"
#include <vector>

 /**
  * @class MisereBoard
  * @brief 3x3 board where making three-in-a-row means losing.
  *
  * Players place 'X' or 'O' on the board. A player loses if they
  * complete a line of three of their own marks. If the board is
  * full and no player has three-in-a-row, the game is a draw.
  */
class MisereBoard : public Board<char> {
public:
    /**
     * @brief Construct an empty 3x3 board filled with spaces.
     */
    MisereBoard();

    /**
     * @brief Apply a move if inside bounds and the cell is empty.
     * @param mv pointer to the move (row, col, symbol).
     * @return true if the move was applied, false otherwise.
     */
    bool update_board(Move<char>* mv) override;

    /**
     * @brief Misere game has no direct win for the current player.
     *
     * In misere Tic-Tac-Toe, making three-in-a-row is a losing
     * condition, so this function always returns false.
     */
    bool is_win(Player<char>* p) override;

    /**
     * @brief Check if the player has lost.
     *
     * The player loses if they have any three-in-a-row line of
     * their own symbol on the board.
     */
    bool is_lose(Player<char>* p) override;

    /**
     * @brief Check if the game is a draw.
     *
     * The game is a draw if the board is full and there is no
     * three-in-a-row line for either symbol.
     */
    bool is_draw(Player<char>* p) override;

    /**
     * @brief Check if the game is over.
     *
     * The game ends when the current player loses or the game
     * becomes a draw.
     */
    bool game_is_over(Player<char>* p) override;

private:
    /**
     * @brief Check if a symbol has any three-in-a-row on the board.
     * @param sym symbol to check ('X' or 'O').
     * @return true if there is a 3-in-a-row for this symbol.
     */
    bool has_three_in_a_row(char sym) const;
};
