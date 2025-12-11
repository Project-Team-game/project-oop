/**
 * @file SUSUI.h
 * @brief UI + simple AI for SUS game.
 */

#pragma once
#include "framework/BoardGame_Classes.h"
#include <vector>

 /**
  * @class SUSUI
  * @brief Handles human input and simple AI logic.
  */
class SUSUI : public UI<char> {
public:
    SUSUI();

    /**
     * @brief Get next move (human or computer).
     */
    Move<char>* get_move(Player<char>* p) override;

    /**
     * @brief Create player.
     */
    Player<char>* create_player(std::string& name,
        char symbol,
        PlayerType type) override;

private:
    bool forms_SUS(const std::vector<std::vector<char>>& mat,
        int r, int c, char ch) const;

    bool block_SUS_center(const std::vector<std::vector<char>>& mat,
        int& br, int& bc) const;
};
