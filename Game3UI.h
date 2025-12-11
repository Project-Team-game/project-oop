/**
 * @file Game3UI.h
 * @brief UI and computer move logic for 5x5 Tic Tac Toe (Game 3).
 */

#pragma once
#include "framework/BoardGame_Classes.h"

 /**
  * @class Game3UI
  * @brief UI class for 5x5 Tic Tac Toe game.
  *
  * The computer uses a simple heuristic to choose a move:
  * it simulates each possible move and picks the one with
  * the best score.
  */
class Game3UI : public UI<char> {
public:
    /**
     * @brief Construct UI with a title and cell width.
     */
    Game3UI();

    /**
     * @brief Get move for human or computer player.
     *
     * For HUMAN, it reads row and column from input.
     * For COMPUTER, it selects a move using a simple heuristic.
     */
    Move<char>* get_move(Player<char>* p) override;

    /**
     * @brief Create a new player object.
     */
    Player<char>* create_player(std::string& name, char symbol,PlayerType type) override;
};
