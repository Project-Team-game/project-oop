/**
 * @file Four4Board.h
 * @brief Board and move classes for 4x4 moving Tic-Tac-Toe game.
 */

#pragma once
#include "framework/BoardGame_Classes.h"

 /**
  * @class Four4Move
  * @brief Special move that stores FROM and TO positions.
  *
  * Used in the 4x4 game where a player moves one of his tokens
  * from a cell to an adjacent empty cell.
  */
class Four4Move : public Move<char> {
    int from_x;   ///< source row
    int from_y;   ///< source column
public:
    /**
     * @brief Construct a move from (fx, fy) to (tx, ty).
     *
     * @param fx from row.
     * @param fy from column.
     * @param tx to row.
     * @param ty to column.
     * @param sym player symbol.
     */
    Four4Move(int fx, int fy, int tx, int ty, char sym);

    /**
     * @brief Get source row.
     */
    int get_from_x() const;

    /**
     * @brief Get source column.
     */
    int get_from_y() const;
};

/**
 * @class Four4Board
 * @brief 4x4 board where players move tokens to create 3-in-a-row.
 *
 * Each player starts with four tokens on the board. On each turn,
 * the player must move one token to an adjacent (up/down/left/right)
 * empty cell. The first player to make 3 in a row wins.
 */
class Four4Board : public Board<char> {
public:
    /**
     * @brief Construct the 4x4 board and place initial tokens.
     */
    Four4Board();

    /**
     * @brief Apply a move if it is valid.
     *
     * Valid if:
     *  - move is a Four4Move,
     *  - from-cell has the player's symbol,
     *  - to-cell is inside board and empty,
     *  - from and to are adjacent (no diagonal, no jump).
     */
    bool update_board(Move<char>* mv) override;

    /**
     * @brief Check if player p has three tokens in a row.
     */
    bool is_win(Player<char>* p) override;

    /**
     * @brief There is no "lose" condition in this game.
     */
    bool is_lose(Player<char>* p) override;

    /**
     * @brief Check if game is a draw.
     *
     * Draw happens if the current player cannot move any token
     * and nobody has won.
     */
    bool is_draw(Player<char>* p) override;

    /**
     * @brief Game is over when someone wins or the game is a draw.
     */
    bool game_is_over(Player<char>* p) override;

private:
    /**
     * @brief Check if a symbol still has at least one legal move.
     *
     * @param sym player symbol ('X' or 'O').
     * @return true if there is any token with an empty neighbour.
     */
    bool has_any_move(char sym) const;

    /**
     * @brief Helper: check 3-in-a-row for a given symbol.
     */
    bool has_three_in_row(char sym) const;
};
