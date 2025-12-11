/**
 * @file Pyramid_Board.h
 * @brief Board class for the Pyramid Tic-Tac-Toe game.
 *
 * The board allows placing symbols only in pyramid-shaped valid positions:
 * (0,1)
 * (1,0), (1,1), (1,2)
 * (2,0), (2,1), (2,2)
 */
#pragma once
#include "framework/BoardGame_Classes.h"

 /**
  * @class Pyramid_Board
  * @brief 3x3 board with a pyramid-shaped valid area.
  *
  * Valid cells:
  *  (0,1)
  *  (1,0) (1,1) (1,2)
  *  (2,0) (2,1) (2,2)
  */
class Pyramid_Board : public Board<char> {
public:
    /**
     * @brief Construct an empty pyramid board.
     */
    Pyramid_Board();

    /**
     * @brief Apply a move if it is inside the pyramid and empty.
     * @param move Pointer to move object.
     * @return true if the move is accepted.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Check if the given player has a winning line.
     * @param player Pointer to player.
     * @return true if player wins.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Check if the player loses (opponent has a winning line).
     * @param player Pointer to player.
     * @return true if player loses.
     */
    bool is_lose(Player<char>* player) override;

    /**
     * @brief Check if the game is a draw (board full with no winner).
     * @param player Pointer to player (unused).
     * @return true if draw.
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Game is over when win, lose or draw.
     * @param player Pointer to player.
     * @return true if game should stop.
     */
    bool game_is_over(Player<char>* player) override;

    /**
     * @brief Check if a cell belongs to the pyramid shape.
     * @param r Row index.
     * @param c Column index.
     * @return true if (r,c) is a valid pyramid cell.
     */
    bool is_valid_pyramid_cell(int r, int c) const;

private:
    /**
     * @brief Helper: check win for a particular symbol.
     * @param sym Symbol to check (e.g. 'X' or 'O').
     * @return true if this symbol has a winning line.
     */
    bool has_win_for_symbol(char sym) const;

    /**
     * @brief Helper: check if all valid cells are filled.
     * @return true if board is full.
     */
    bool board_full() const;
};

