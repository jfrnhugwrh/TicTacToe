#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "supportlib.h"

#ifdef __EMSCRIPTEN__
#include "tictactoe.h"
#else
#include <unistd.h>
#ifdef _WIN32
#include <conio.h>
#endif
#include "tictactoe.h"
#endif

using namespace std;

inline void pauseHalfSecond()
{
#ifdef __EMSCRIPTEN__
    web_sleep_ms(350);
#else
    usleep(500000);
#endif
}

inline void makeAIMove(vector<vector<char>> &board)
{
    int bestMove = -1;
    int bestScore = -1000;

    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            if (board[i][j] == ' ')
            {
                board[i][j] = 'O';
                int moveScore = minimax(board, 0, false);
                board[i][j] = ' ';

                if (moveScore > bestScore)
                {
                    bestScore = moveScore;
                    bestMove = i * 3 + j + 1;
                }
            }
        }
    }

    if (bestMove != -1)
    {
        int row, col;
        convertMove(bestMove, row, col);
        board[row][col] = 'O';
    }
}

inline void tictactoeai()
{
    vector<vector<char>> board(3, vector<char>(3, ' '));
    char currentPlayer = 'X';
    string charmove;
    int move;

#ifdef __EMSCRIPTEN__
    web_set_phase("ai");
#endif

    while (true)
    {
        printBoard(board, "AI");

        if (currentPlayer == 'X')
        {
#ifdef __EMSCRIPTEN__
            web_sync_board(
                boardToString(board).c_str(),
                "AI",
                currentPlayer,
                0,
                "Player X (You) — choose a cell (1-9)"
            );
#endif
            cout << "Player " << currentPlayer << ",\nEnter your move (1-9): " << flush;
#ifdef __EMSCRIPTEN__
            charmove = web_read_line("Player X, enter your move (1-9): ");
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
                    "AI",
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
        }
        else
        {
#ifdef __EMSCRIPTEN__
            web_sync_board(
                boardToString(board).c_str(),
                "AI",
                currentPlayer,
                4,
                "AI is thinking..."
            );
#endif
            cout << "Thinking" << flush;
            for (int j = 0; j < 3; ++j)
            {
                cout << "." << flush;
                pauseHalfSecond();
            }
            cout << endl;
            makeAIMove(board);
        }

        if (checkWin(board, currentPlayer))
        {
            printBoard(board, "AI");
            if (currentPlayer == 'O')
            {
                cout << "AI Wins!" << endl;
                cout << "Press any Key to Continue..." << flush;
#ifdef __EMSCRIPTEN__
                web_sync_board(
                    boardToString(board).c_str(),
                    "AI",
                    currentPlayer,
                    1,
                    "AI Wins!"
                );
                waitForKey("Press any key or click Continue...");
#else
                waitForKey("");
#endif
                clearScreen();
            }
            else
            {
                cout << "Player " << currentPlayer << " Wins!" << endl;
                cout << "Press any Key to Continue..." << flush;
#ifdef __EMSCRIPTEN__
                web_sync_board(
                    boardToString(board).c_str(),
                    "AI",
                    currentPlayer,
                    1,
                    (string("Player ") + currentPlayer + " Wins!").c_str()
                );
                waitForKey("Press any key or click Continue...");
#else
                waitForKey("");
#endif
                clearScreen();
            }
            break;
        }

        if (isBoardFull(board))
        {
            printBoard(board, "AI");
            cout << "It's a tie!" << endl;
            cout << "Press any Key to Continue..." << flush;
#ifdef __EMSCRIPTEN__
            web_sync_board(
                boardToString(board).c_str(),
                "AI",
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
