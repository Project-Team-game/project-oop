#ifndef FOURINAROWBOARD_H
#define FOURINAROWBOARD_H

#include "framework/BoardGame_Classes.h"
#include <vector>

/**
 * @file FourInARowBoard.h
 * @brief Board class for Four-in-a-Row (6 rows x 7 columns).
 *
 * Simple implementation storing board as 2D vector<char>.
 */
class FourInARowBoard : public Board<char> {
public:
    /** Construct a 6x7 four-in-a-row board. */
    FourInARowBoard();

    /** Apply move if inside and empty. */
    bool update_board(Move<char>* mv) override;

    /** Check if player p has 4 in a row. */
    bool is_win(Player<char>* p) override;

    /** Check if player p loses (opponent has 4 in a row). */
    bool is_lose(Player<char>* p) override;

    /** Check draw (full board, no winner). */
    bool is_draw(Player<char>* p) override;

    /** Check if game is over (win/lose/draw). */
    bool game_is_over(Player<char>* p) override;

    /**
     * @brief Return board matrix for UI/AI inspection.
     * @return copy of the grid as vector<vector<char>>
     *
     * NOTE: not marked 'override' to avoid signature mismatch in some setups.
     */
    std::vector<std::vector<char>> get_board_matrix() const;

private:
    int rows_;
    int cols_;
    int moves_;
    std::vector<std::vector<char>> grid_;
    bool inside(int r, int c) const;
    bool has_four(char s) const;
};

#endif // FOURINAROWBOARD_H