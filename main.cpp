#include <iostream>
#include <cstdlib>
#include <ctime>

#include "framework/BoardGame_Classes.h"

#include "SUSBoard.h"
#include "SUSUI.h"

#include "FourInARowBoard.h"
#include "FourInARowUI.h"

#include "Game3Board.h"
#include "Game3UI.h"

#include "WordBoard.h"
#include "WordUI.h"

#include "MisereBoard.h"
#include "MisereUI.h"

#include "DiamondBoard.h"
#include "DiamondUI.h"

#include "Four4Board.h"
#include "Four4UI.h"

#include "Pyramid_Board.h"
#include "Pyramid_UI.h"

#include "NumericalBoard.h"
#include "NumericalUI.h"

#include "ObstaclesBoard.h"
#include "ObstaclesUI.h"

#include "InfinityBoard.h"
#include "InfinityUI.h"

#include "UltimateBoard.h"
#include "UltimateUI.h"

#include "MemoryBoard.h"
#include "MemoryUI.h"

using namespace std;

int ask_mode() {
    cout << "1) Human vs Human\n";
    cout << "2) Human vs Computer\n";
    cout << "Enter mode: ";
    int mode;
    cin >> mode;
    if (mode != 2) mode = 1;   
    return mode;
}

int main() {
    srand((unsigned)time(nullptr));

    while (true) {
        cout << "==============================\n";
        cout << "  Board Game Framework Menu\n";
        cout << "==============================\n";
        cout << " 1) SUS Game                (Game 1)\n";
        cout << " 2) Four-in-a-row           (Game 2)\n";
        cout << " 3) Game3                   (Game 3)\n";
        cout << " 4) Word Tic-Tac-Toe        (Game 4)\n";
        cout << " 5) Misere Tic-Tac-Toe      (Game 5)\n";
        cout << " 6) Diamond Game            (Game 6)\n";
        cout << " 7) 4x4 Moving Tic-Tac-Toe  (Game 7)\n";
        cout << " 8) Pyramid Tic-Tac-Toe     (Game 8)\n";
        cout << " 9) Numerical Game          (Game 9)\n";
        cout << "10) Obstacles Game          (Game 10)\n";
        cout << "11) Infinity Game           (Game 11)\n";
		cout << "12) Ultimate Tic-Tac-Toe    (Game 12)\n";
		cout << "13) Memory Game             (Game 13)\n";
        cout << " 0) Exit\n";
        cout << "Choose game: ";

        int g;
        cin >> g;

        if (g == 0) {
            cout << "Goodbye!\n";
            break;
        }

        // =======================
        // Game 1 : SUS Game
        // =======================
        if (g == 1) {
            SUSBoard board;
            SUSUI ui;

            int mode = ask_mode();

            Player<char>* p1 = new Player<char>("P1", 'S', PlayerType::HUMAN);
            Player<char>* p2;

            if (mode == 2)
                p2 = new Player<char>("P2", 'U', PlayerType::COMPUTER);
            else
                p2 = new Player<char>("P2", 'U', PlayerType::HUMAN);

            p1->set_board_ptr(&board);
            p2->set_board_ptr(&board);

            Player<char>* players[2] = { p1, p2 };
            GameManager<char> gm(&board, players, &ui);
            gm.run();

            delete p1;
            delete p2;
        }

        // =======================
        // Game 2 : Four-in-a-row (6x7)
        // =======================
        else if (g == 2) {
            FourInARowBoard board;
            FourInARowUI ui;

            int mode = ask_mode();

            Player<char>* p1 = new Player<char>("P1", 'X', PlayerType::HUMAN);
            Player<char>* p2 = (mode == 2)
                ? new Player<char>("AI", 'O', PlayerType::COMPUTER)
                : new Player<char>("P2", 'O', PlayerType::HUMAN);

            p1->set_board_ptr(&board);
            p2->set_board_ptr(&board);

            Player<char>* players[2] = { p1, p2 };
            GameManager<char> gm(&board, players, &ui);
            gm.run();

            delete p1;
            delete p2;
        }


        // =======================
        // Game 3 : Game3
        // =======================
        else if (g == 3) {
            Game3Board board;
            Game3UI ui;

            int mode = ask_mode();

            Player<char>* p1 = new Player<char>("P1", 'X', PlayerType::HUMAN);
            Player<char>* p2;

            if (mode == 2)
                p2 = new Player<char>("P2", 'O', PlayerType::COMPUTER);
            else
                p2 = new Player<char>("P2", 'O', PlayerType::HUMAN);

            p1->set_board_ptr(&board);
            p2->set_board_ptr(&board);

            Player<char>* players[2] = { p1, p2 };
            GameManager<char> gm(&board, players, &ui);
            gm.run();

            delete p1;
            delete p2;
        }

        // =======================
        // Game 4 : Word Tic-Tac-Toe
        // =======================
        else if (g == 4) {
            WordBoard board;
            WordUI ui;

            int mode = ask_mode();

            Player<char>* p1 = new Player<char>("P1", 'X', PlayerType::HUMAN);
            Player<char>* p2;

            if (mode == 2)
                p2 = new Player<char>("P2", 'O', PlayerType::COMPUTER);
            else
                p2 = new Player<char>("P2", 'O', PlayerType::HUMAN);

            p1->set_board_ptr(&board);
            p2->set_board_ptr(&board);

            Player<char>* players[2] = { p1, p2 };
            GameManager<char> gm(&board, players, &ui);
            gm.run();

            delete p1;
            delete p2;
        }

        // =======================
        // Game 5 : Misere Tic-Tac-Toe
        // =======================
        else if (g == 5) {
            MisereBoard board;
            MisereUI ui;

            int mode = ask_mode();

            Player<char>* p1 = new Player<char>("P1", 'X', PlayerType::HUMAN);
            Player<char>* p2;

            if (mode == 2)
                p2 = new Player<char>("P2", 'O', PlayerType::COMPUTER);
            else
                p2 = new Player<char>("P2", 'O', PlayerType::HUMAN);

            p1->set_board_ptr(&board);
            p2->set_board_ptr(&board);

            Player<char>* players[2] = { p1, p2 };
            GameManager<char> gm(&board, players, &ui);
            gm.run();

            delete p1;
            delete p2;
        }

        // =======================
        // Game 6 : Diamond
        // =======================
        else if (g == 6) {
            DiamondBoard board;
            DiamondUI ui;

            int mode = ask_mode();

            Player<char>* p1 = new Player<char>("P1", 'X', PlayerType::HUMAN);
            Player<char>* p2;

            if (mode == 2)
                p2 = new Player<char>("P2", 'O', PlayerType::COMPUTER);
            else
                p2 = new Player<char>("P2", 'O', PlayerType::HUMAN);

            p1->set_board_ptr(&board);
            p2->set_board_ptr(&board);

            Player<char>* players[2] = { p1, p2 };
            GameManager<char> gm(&board, players, &ui);
            gm.run();

            delete p1;
            delete p2;
        }

        // =======================
        // Game 7 : 4x4 Moving Tic-Tac-Toe
        // =======================
        else if (g == 7) {
            Four4Board board;
            Four4UI ui;

            int mode = ask_mode();

            Player<char>* p1 = new Player<char>("P1", 'X', PlayerType::HUMAN);
            Player<char>* p2;

            if (mode == 2)
                p2 = new Player<char>("P2", 'O', PlayerType::COMPUTER);
            else
                p2 = new Player<char>("P2", 'O', PlayerType::HUMAN);

            p1->set_board_ptr(&board);
            p2->set_board_ptr(&board);

            Player<char>* players[2] = { p1, p2 };
            GameManager<char> gm(&board, players, &ui);
            gm.run();

            delete p1;
            delete p2;
        }

        // =======================
        // Game 8 : Pyramid Tic-Tac-Toe
        // =======================
        else if (g == 8) {
            Pyramid_Board board;
            Pyramid_UI ui;

            int mode = ask_mode();

            Player<char>* p1 = new Player<char>("P1", 'X', PlayerType::HUMAN);
            Player<char>* p2;

            if (mode == 2)
                p2 = new Player<char>("P2", 'O', PlayerType::COMPUTER);
            else
                p2 = new Player<char>("P2", 'O', PlayerType::HUMAN);

            p1->set_board_ptr(&board);
            p2->set_board_ptr(&board);

            Player<char>* players[2] = { p1, p2 };
            GameManager<char> gm(&board, players, &ui);
            gm.run();

            delete p1;
            delete p2;
        }

        // =======================
        // Game 9 : Numerical (15 game)
        // =======================
        else if (g == 9) {
            NumericalBoard board;
            NumericalUI ui;

            int mode = ask_mode();

            Player<int>* p1 = new Player<int>("P1", 0, PlayerType::HUMAN);
            Player<int>* p2;

            if (mode == 2)
                p2 = new Player<int>("P2", 0, PlayerType::COMPUTER);
            else
                p2 = new Player<int>("P2", 0, PlayerType::HUMAN);

            p1->set_board_ptr(&board);
            p2->set_board_ptr(&board);

            Player<int>* players[2] = { p1, p2 };
            GameManager<int> gm(&board, players, &ui);
            gm.run();

            delete p1;
            delete p2;
        }

        // =======================
        // Game 10 : Obstacles
        // =======================
        else if (g == 10) {
            ObstaclesBoard board;
            ObstaclesUI ui;

            int mode = ask_mode();

            Player<char>* p1 = new Player<char>("P1", 'X', PlayerType::HUMAN);
            Player<char>* p2;

            if (mode == 2)
                p2 = new Player<char>("P2", 'O', PlayerType::COMPUTER);
            else
                p2 = new Player<char>("P2", 'O', PlayerType::HUMAN);

            p1->set_board_ptr(&board);
            p2->set_board_ptr(&board);

            Player<char>* players[2] = { p1, p2 };
            GameManager<char> gm(&board, players, &ui);
            gm.run();

            delete p1;
            delete p2;
        }

        // =======================
        // Game 11 : Infinity
        // =======================
        else if (g == 11) {
            InfinityBoard board;
            InfinityUI ui;

            int mode = ask_mode();

            Player<char>* p1 = new Player<char>("P1", 'X', PlayerType::HUMAN);
            Player<char>* p2;

            if (mode == 2)
                p2 = new Player<char>("P2", 'O', PlayerType::COMPUTER);
            else
                p2 = new Player<char>("P2", 'O', PlayerType::HUMAN);

            p1->set_board_ptr(&board);
            p2->set_board_ptr(&board);

            Player<char>* players[2] = { p1, p2 };
            GameManager<char> gm(&board, players, &ui);
            gm.run();

            delete p1;
            delete p2;
        }
        else if (g == 12) {
            UltimateBoard board;
            UltimateUI ui;

            int mode = ask_mode();

            Player<char>* p1 = new Player<char>("P1", 'X', PlayerType::HUMAN);
            Player<char>* p2 = nullptr;

            if (mode == 2)
                p2 = new Player<char>("Computer", 'O', PlayerType::COMPUTER);
            else
                p2 = new Player<char>("P2", 'O', PlayerType::HUMAN);

            p1->set_board_ptr(&board);
            p2->set_board_ptr(&board);

            Player<char>* players[2] = { p1, p2 };
            GameManager<char> gm(&board, players, &ui);
            gm.run();

            delete p1;
            delete p2;
            }

        else if (g == 13 ) {   
            MemoryBoard board;
            MemoryUI ui;

            int mode = ask_mode();  

            Player<char>* p1 = new Player<char>("P1", 'X', PlayerType::HUMAN);
            Player<char>* p2 = nullptr;

            if (mode == 2)
                p2 = new Player<char>("P2", 'O', PlayerType::COMPUTER);
            else
                p2 = new Player<char>("P2", 'O', PlayerType::HUMAN);

            p1->set_board_ptr(&board);
            p2->set_board_ptr(&board);

            Player<char>* players[2] = { p1, p2 };

            GameManager<char> gm(&board, players, &ui);
            gm.run();

            delete p1;
            delete p2;
            }

        else {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}
