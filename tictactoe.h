#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "supportlib.h"

#ifndef __EMSCRIPTEN__
#ifdef _WIN32
#include <conio.h>
#endif
#endif

using namespace std;

inline void waitForKey(const string &prompt)
{
#ifdef __EMSCRIPTEN__
    web_wait_key(prompt.c_str());
#elif defined(_WIN32)
    (void)prompt;
    getch();
#else
    (void)prompt;
    cin.get();
#endif
}

inline void tictactoe()
{
    vector<vector<char>> board(3, vector<char>(3, ' '));
    char currentPlayer = 'O';
    string charmove;
    int move;

#ifdef __EMSCRIPTEN__
    web_set_phase("pvp");
#endif

    while (true)
    {
        printBoard(board, "User");
#ifdef __EMSCRIPTEN__
        web_sync_board(
            boardToString(board).c_str(),
            "User",
            currentPlayer,
            0,
            (string("Player ") + currentPlayer + " — choose a cell (1-9)").c_str()
        );
#endif

        cout << "Player " << currentPlayer << ",\nEnter your move (1-9): " << flush;
#ifdef __EMSCRIPTEN__
        charmove = web_read_line(string("Player ") + currentPlayer + ", enter your move (1-9): ");
        if (charmove == "0" || charmove == "menu" || charmove == "q")
        {
            clearScreen();
            break;
        }
        cout << charmove << endl;
#else
        getline(cin, charmove);
#endif

        move = ValidateMove(board, charmove);

        if (move == -1)
        {
            cout << "Invalid Move. Please Enter Valid Move" << endl;
#ifdef __EMSCRIPTEN__
            web_sync_board(
                boardToString(board).c_str(),
                "User",
                currentPlayer,
                3,
                "Invalid move. Pick an empty cell (1-9)."
            );
            waitForKey("Press any key or click Continue...");
#else
            waitForKey("");
#endif
            continue;
        }
        else
        {
            int row, col;
            convertMove(move, row, col);
            board[row][col] = currentPlayer;
        }

        if (checkWin(board, currentPlayer))
        {
            printBoard(board, "User");
            cout << "Player " << currentPlayer << " wins!" << endl;
            cout << "Press any Key to Continue..." << flush;
#ifdef __EMSCRIPTEN__
            web_sync_board(
                boardToString(board).c_str(),
                "User",
                currentPlayer,
                1,
                (string("Player ") + currentPlayer + " wins!").c_str()
            );
            waitForKey("Press any key or click Continue...");
#else
            waitForKey("");
#endif
            clearScreen();
            break;
        }

        if (isBoardFull(board))
        {
            printBoard(board, "User");
            cout << "It's a tie!" << endl;
            cout << "Press any Key to Continue..." << flush;
#ifdef __EMSCRIPTEN__
            web_sync_board(
                boardToString(board).c_str(),
                "User",
                currentPlayer,
                2,
                "It's a tie!"
            );
            waitForKey("Press any key or click Continue...");
#else
            waitForKey("");
#endif
            clearScreen();
            break;
        }

        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }
}