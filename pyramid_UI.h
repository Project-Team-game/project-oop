/**
 * @file Pyramid_UI.h
 * @brief UI class for the Pyramid game.
 *
 * Handles user input and basic computer moves.
 */

#pragma once
#include "framework/BoardGame_Classes.h"
#include "Pyramid_Board.h"

 /**
  * @class Pyramid_UI
  * @brief UI and simple AI for the Pyramid game.
  */
class Pyramid_UI : public UI<char> {
public:
    /**
     * @brief Construct UI with default settings.
     */
    Pyramid_UI();

    /**
     * @brief Get next move from human or computer.
     * @param player Pointer to current player.
     * @return New Move object.
     */
    Move<char>* get_move(Player<char>* player) override;

    /**
     * @brief Create a player with given name, symbol and type.
     */
    Player<char>* create_player(string& name,
        char symbol,
        PlayerType type) override;

private:
    /**
     * @brief Choose AI move (win, block, otherwise first valid cell).
     * @param boardPtr Pointer to current board.
     * @param sym Computer symbol.
     * @param r Output row index.
     * @param c Output column index.
     */
    void choose_ai_move(Board<char>* boardPtr,
        char sym,
        int& r,
        int& c);
};
