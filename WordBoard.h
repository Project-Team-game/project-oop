/**
 * @file WordBoard.h
 * @brief Board class for Word Tic-Tac-Toe game (3x3 letters).
 */

#pragma once

#include "framework/BoardGame_Classes.h"
#include <vector>
#include <string>

 /**
  * @class WordBoard
  * @brief 3x3 board where players place letters to form valid 3-letter words.
  *
  * The first player who creates a valid word horizontally, vertically
  * or diagonally (using the dictionary in dic.txt) wins the game.
  */
class WordBoard : public Board<char> {
public:
    /**
     * @brief Construct an empty 3x3 board and load the dictionary.
     */
    WordBoard();

    /**
     * @brief Apply a move if it is valid.
     *
     * A move is valid if it is inside the 3x3 grid and the target
     * cell is empty.
     *
     * @param mv pointer to the move (row, col, letter).
     * @return true if the move was applied, false otherwise.
     */
    bool update_board(Move<char>* mv) override;

    /**
     * @brief Check if the current player has won.
     *
     * This game considers a win if there exists any valid 3-letter word
     * on the board in any row, column or diagonal after the move.
     * The player pointer is not used here.
     *
     * @param p pointer to the current player.
     * @return true if there is a valid word on the board.
     */
    bool is_win(Player<char>* p) override;

    /**
     * @brief This game has no explicit lose state, only win or draw.
     *
     * Always returns false because losing is represented by the
     * other player winning.
     *
     * @param p pointer to the player.
     * @return always false.
     */
    bool is_lose(Player<char>* p) override;

    /**
     * @brief Check if the game is a draw.
     *
     * The game is a draw if the board is full and there is no
     * valid word formed.
     *
     * @param p pointer to the player.
     * @return true if draw, false otherwise.
     */
    bool is_draw(Player<char>* p) override;

    /**
     * @brief Check if the game is over.
     *
     * The game ends when either a word is formed (win) or the
     * board is full with no word (draw).
     *
     * @param p pointer to the current player.
     * @return true if the game is over.
     */
    bool game_is_over(Player<char>* p) override;

    /**
     * @brief Check if placing a letter in a cell would form a word.
     *
     * This method is useful for AI: it simulates playing a letter in
     * (r,c) and tests only the lines that pass through that cell.
     *
     * @param r row index (0..2)
     * @param c column index (0..2)
     * @param letter letter to simulate (will be converted to upper-case)
     * @return true if this move would complete any valid word.
     */
    bool would_form_word_if(int r, int c, char letter) const;

private:
    std::vector<std::string> dictionary;

    /**
     * @brief Load 3-letter words from dic.txt into memory.
     *
     * Words are converted to upper-case and only length 3 is stored.
     *
     * @param filename dictionary file name (default "dic.txt").
     * @return true if the file was loaded, false otherwise.
     */
    bool load_dictionary(const std::string& filename = "dic.txt");

    /**
     * @brief Check if a word exists in the dictionary.
     *
     * @param w word to test (must already be upper-case).
     * @return true if word is found in the dictionary.
     */
    bool is_valid_word(const std::string& w) const;

    /**
     * @brief Check if there is any valid word on the current board.
     *
     * @return true if a valid word exists on any row, column or diagonal.
     */
    bool has_any_word() const;
};
