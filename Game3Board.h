/**
 * @file Game3Board.h
 * @brief Board class for 5x5 Tic Tac Toe (Game 3).
 */

#pragma once
#include "framework/BoardGame_Classes.h"
#include <vector>

 /**
  * @class Game3Board
  * @brief 5x5 board where players try to get the most 3-in-a-row sequences.
  *
  * The game ends after 24 moves (12 for each player). The player
  * with more three-in-a-row sequences wins.
  */
class Game3Board : public Board<char> {
public:
    /**
     * @brief Construct a 5x5 board and fill it with spaces.
     */
    Game3Board();

    /**
     * @brief Apply a move if it is inside bounds and on an empty cell.
     * @param mv pointer to the move object (row, col, symbol)
     * @return true if the move was applied, false otherwise
     */
    bool update_board(Move<char>* mv) override;

    /**
     * @brief Check if the player is the winner.
     *
     * This is only checked after 24 moves. The player wins
     * if they have more 3-in-a-row sequences than the opponent.
     */
    bool is_win(Player<char>* p) override;

    /**
     * @brief Check if the player lost the game.
     *
     * This is only checked after 24 moves. The player loses
     * if they have fewer 3-in-a-row sequences than the opponent.
     */
    bool is_lose(Player<char>* p) override;

    /**
     * @brief Check if the game is a draw.
     *
     * This is only checked after 24 moves. It is a draw
     * if both players have the same number of 3-in-a-row sequences.
     */
    bool is_draw(Player<char>* p) override;

    /**
     * @brief Check if the game is over.
     *
     * The game is over when 24 moves are played.
     */
    bool game_is_over(Player<char>* p) override;

private:
    /**
     * @brief Count how many 3-in-a-row sequences exist for a given symbol.
     * @param symbol the player symbol ('X' or 'O')
     * @return number of three-in-a-row sequences
     */
    int count_sequences(char symbol) const;
};
