/**
 * @file ObstaclesBoard.h
 * @brief Declares the board class for the Obstacles Tic Tac Toe game.
 *
 * The board contains fixed blocked cells ('X') that players cannot play in.
 * Normal tic-tac-toe rules apply on a 6x6 board, except some cells are unusable.
 */

#pragma once
#include "framework/BoardGame_Classes.h"
#include <vector>

 /**
  * @class ObstaclesBoard
  * @brief Implements the logic for a 6x6 tic-tac-toe board with blocked cells.
  *
  * Some cells on the board are assigned as obstacles and cannot be played.
  * Players alternate placing symbols, and the win/draw/game-over conditions
  * follow the normal board interface.
  */
class ObstaclesBoard : public Board<char> {
public:

    /**
     * @brief Constructs the 6x6 board and initializes obstacles.
     *
     * The constructor sets certain cells to 'X' to represent blocked locations.
     * The remaining cells are initialized as empty.
     */
    ObstaclesBoard();

    /**
     * @brief Applies a move if the target cell is empty and not blocked.
     *
     * A move is invalid if:
     * - The target cell contains an obstacle ('X')
     * - The cell already contains a player's symbol
     *
     * @param mv Pointer to the move object.
     * @return true if the move was applied.
     */
    bool update_board(Move<char>* mv) override;

    /**
     * @brief Checks if the player has won.
     *
     * Winning logic depends on how many aligned symbols are required
     * (implemented in the .cpp file).
     *
     * @param p Pointer to the player.
     * @return true if the player has a winning pattern.
     */
    bool is_win(Player<char>* p) override;

    /**
     * @brief Checks if the player has lost.
     *
     * Usually the opposite of winning for the other player.
     *
     * @param p Pointer to the player.
     * @return true if the player has lost.
     */
    bool is_lose(Player<char>* p) override;

    /**
     * @brief Determines whether the game ended with no winner.
     *
     * A draw occurs when all valid cells are used and no win condition is met.
     *
     * @param p Pointer to any player.
     * @return true if the game is a draw.
     */
    bool is_draw(Player<char>* p) override;

    /**
     * @brief Returns true if the game has finished (win or draw).
     *
     * @param p Pointer to any player.
     * @return true if the game is over.
     */
    bool game_is_over(Player<char>* p) override;
};
