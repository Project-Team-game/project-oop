/**
 * @file Four4UI.h
 * @brief UI for the 4x4 moving Tic-Tac-Toe game.
 */

#pragma once
#include "framework/BoardGame_Classes.h"

 /**
  * @class Four4UI
  * @brief Handles input/output and random computer moves.
  *
  * Human player chooses FROM and TO positions.
  * Computer chooses a random valid move from all possible moves.
  */
class Four4UI : public UI<char> {
public:
    /**
     * @brief Construct UI with a small title and cell width.
     */
    Four4UI();

    /**
     * @brief Get a move for given player.
     *
     * For HUMAN:
     *   - Ask user for from-row, from-col, to-row, to-col.
     * For COMPUTER:
     *   - Build list of all valid adjacent moves.
     *   - Choose one randomly.
     */
    Move<char>* get_move(Player<char>* p) override;

    /**
     * @brief Create a basic player object.
     */
    Player<char>* create_player(std::string& name, char symbol,PlayerType type) override;
};
