/**
 * @file WordUI.h
 * @brief UI and computer player logic for Word Tic-Tac-Toe game.
 */

#pragma once

#include "framework/BoardGame_Classes.h"

 /**
  * @class WordUI
  * @brief UI class for Word Tic-Tac-Toe.
  *
  * It handles human input and provides a simple intelligent
  * computer player that tries to form a valid word using the
  * board state and dictionary.
  */
class WordUI : public UI<char> {
public:
    /**
     * @brief Construct the UI with a title and cell width.
     */
    WordUI();

    /**
     * @brief Get a move for the given player.
     *
     * If the player is HUMAN, the function reads row, column
     * and letter from standard input. If the player is COMPUTER,
     * it searches for a move that forms a valid word if possible.
     *
     * @param p pointer to the current player.
     * @return dynamically allocated Move<char> object.
     */
    Move<char>* get_move(Player<char>* p) override;

    /**
     * @brief Create a new player with the given name, symbol and type.
     *
     * @param name player name.
     * @param symbol player symbol (not heavily used here).
     * @param type HUMAN or COMPUTER.
     * @return pointer to the created player.
     */
    Player<char>* create_player(std::string& name, char symbol,PlayerType type) override;
};
