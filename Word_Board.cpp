#include "WordBoard.h"
#include <fstream>
#include <cctype>

WordBoard::WordBoard() : Board<char>(3, 3) {
    board = std::vector<std::vector<char>>(3, std::vector<char>(3, ' '));
    n_moves = 0;
    load_dictionary("dic.txt");
}

bool WordBoard::load_dictionary(const std::string& filename) {
    std::ifstream in(filename.c_str());
    if (!in)
        return false;

    std::string w;
    while (in >> w) {
        if (w.size() != 3)
            continue;
        for (char& ch : w)
            ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        dictionary.push_back(w);
    }
    return !dictionary.empty();
}

bool WordBoard::is_valid_word(const std::string& w) const {
    for (const std::string& s : dictionary) {
        if (s == w)
            return true;
    }
    return false;
}

bool WordBoard::update_board(Move<char>* mv) {
    int r = mv->get_x();
    int c = mv->get_y();
    char letter = mv->get_symbol();

    if (r < 0 || r >= rows || c < 0 || c >= columns)
        return false;

    if (board[r][c] != ' ')
        return false;

    letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    board[r][c] = letter;
    n_moves++;

    return true;
}

bool WordBoard::has_any_word() const {
    if (dictionary.empty())
        return false;

    for (int i = 0; i < 3; ++i) {
        if (board[i][0] != ' ' && board[i][1] != ' ' && board[i][2] != ' ') {
            std::string w;
            w.push_back(board[i][0]);
            w.push_back(board[i][1]);
            w.push_back(board[i][2]);
            if (is_valid_word(w))
                return true;
        }
    }

    for (int j = 0; j < 3; ++j) {
        if (board[0][j] != ' ' && board[1][j] != ' ' && board[2][j] != ' ') {
            std::string w;
            w.push_back(board[0][j]);
            w.push_back(board[1][j]);
            w.push_back(board[2][j]);
            if (is_valid_word(w))
                return true;
        }
    }

    if (board[0][0] != ' ' && board[1][1] != ' ' && board[2][2] != ' ') {
        std::string w;
        w.push_back(board[0][0]);
        w.push_back(board[1][1]);
        w.push_back(board[2][2]);
        if (is_valid_word(w))
            return true;
    }

    if (board[0][2] != ' ' && board[1][1] != ' ' && board[2][0] != ' ') {
        std::string w;
        w.push_back(board[0][2]);
        w.push_back(board[1][1]);
        w.push_back(board[2][0]);
        if (is_valid_word(w))
            return true;
    }

    return false;
}

bool WordBoard::is_win(Player<char>* p) {
    return has_any_word();
}

bool WordBoard::is_lose(Player<char>* p) {
    return false;
}

bool WordBoard::is_draw(Player<char>* p) {
    if (n_moves < 9)
        return false;
    return !has_any_word();
}

bool WordBoard::game_is_over(Player<char>* p) {
    return is_win(p) || is_draw(p);
}

bool WordBoard::would_form_word_if(int r, int c, char letter) const {
    if (r < 0 || r >= 3 || c < 0 || c >= 3)
        return false;
    if (board[r][c] != ' ')
        return false;

    letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));

   
    {
        bool full = true;
        std::string w;
        for (int j = 0; j < 3; ++j) {
            char ch = (j == c) ? letter : board[r][j];
            if (ch == ' ')
                full = false;
            w.push_back(ch);
        }
        if (full && is_valid_word(w))
            return true;
    }

    {
        bool full = true;
        std::string w;
        for (int i = 0; i < 3; ++i) {
            char ch = (i == r) ? letter : board[i][c];
            if (ch == ' ')
                full = false;
            w.push_back(ch);
        }
        if (full && is_valid_word(w))
            return true;
    }

    if (r == c) {
        bool full = true;
        std::string w;
        for (int i = 0; i < 3; ++i) {
            char ch = (i == r) ? letter : board[i][i];
            if (ch == ' ')
                full = false;
            w.push_back(ch);
        }
        if (full && is_valid_word(w))
            return true;
    }
    if (r + c == 2) {
        bool full = true;
        std::string w;
        for (int i = 0; i < 3; ++i) {
            int cc = 2 - i;
            char ch = (i == r) ? letter : board[i][cc];
            if (ch == ' ')
                full = false;
            w.push_back(ch);
        }
        if (full && is_valid_word(w))
            return true;
    }

    return false;
}
