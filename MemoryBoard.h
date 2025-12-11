#pragma once
#include "framework/BoardGame_Classes.h"
#include <vector>

/**
 * @brief Board for Memory Tic-Tac-Toe (3x3 hidden marks).
 */
class MemoryBoard : public Board<char> {
public:
    /**
     * @brief Construct empty 3x3 board.
     */
    MemoryBoard();

    /**
     * @brief Place player's symbol if cell empty.
     */
    bool update_board(Move<char>* mv) override;

    /**
     * @brief Check if player has 3 in a row.
     */
    bool is_win(Player<char>* p) override;

    /**
     * @brief No lose condition in this game.
     */
    bool is_lose(Player<char>* p) override;

    /**
     * @brief Check if board is full and no one won.
     */
    bool is_draw(Player<char>* p) override;

    /**
     * @brief Game ends if someone wins or it is a draw.
     */
    bool game_is_over(Player<char>* p) override;

private:
    /// helper: check win for given symbol
    bool has_three(char sym) const;
};

