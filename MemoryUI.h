/**
 * @file MemoryUI.h
 * @brief UI class for Memory Tic Tac Toe where board marks are hidden.
 */

#pragma once
#include "framework/BoardGame_Classes.h"
#include <string>
#include <vector>

 /**
  * @class MemoryUI
  * @brief Handles user interaction for Memory Tic Tac Toe.
  *
  * In this game, players place X/O normally,
  * but the UI hides all played cells and shows '*' instead.
  * Computer chooses moves randomly from empty cells.
  */
class MemoryUI : public UI<char> {
public:

    /**
     * @brief Create Memory UI with title and cell width.
     */
    MemoryUI();

    /**
     * @brief Get move from human or computer.
     *
     * - HUMAN: asks for row and column.
     * - COMPUTER: picks random empty cell.
     *
     * @param p pointer to current player.
     * @return Move<char>* allocated move.
     */
    Move<char>* get_move(Player<char>* p) override;

    /**
     * @brief Create human or computer player.
     *
     * @param name player name.
     * @param symbol player's mark.
     * @param type HUMAN or COMPUTER.
     * @return new Player<char>* instance.
     */
    Player<char>* create_player(std::string& name,
        char symbol,
        PlayerType type) override;

    /**
     * @brief Display board but hide marks using '*'.
     *
     * @param mat current board matrix.
     */
    void display_board_matrix(const std::vector<std::vector<char>>& mat) const override;
};
