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
    vector<MoveRecord> history;
    char currentPlayer = 'O';
    string charmove;
    string notice;
    int move;

#ifdef __EMSCRIPTEN__
    web_set_phase("pvp");
#endif

    while (true)
    {
        printBoard(board, "User");
        if (!notice.empty())
        {
            cout << notice << endl;
        }

        string statusMsg = notice.empty()
            ? (string("Player ") + currentPlayer + " — choose a cell (1-9)")
            : notice + " | Player " + currentPlayer + "'s turn";
        notice.clear();

#ifdef __EMSCRIPTEN__
        web_sync_board(
            boardToString(board).c_str(),
            "User",
            currentPlayer,
            0,
            statusMsg.c_str(),
            static_cast<int>(history.size())
        );
#endif

        cout << "Player " << currentPlayer << ",\nEnter your move (1-9)"
             << (history.empty() ? ": " : " or [U] to rewind: ") << flush;
#ifdef __EMSCRIPTEN__
        charmove = web_read_line(
            string("Player ") + currentPlayer +
            (history.empty() ? ", enter move (1-9): " : ", enter move (1-9) or U to rewind: ")
        );
        string cmd = toLowerTrim(charmove);
        if (cmd == "0" || cmd == "menu" || cmd == "q")
        {
            clearScreen();
            break;
        }
        cout << charmove << endl;
#else
        getline(cin, charmove);
        string cmd = toLowerTrim(charmove);
        if (cmd == "0" || cmd == "menu" || cmd == "q")
        {
            clearScreen();
            break;
        }
#endif

        if (isRewindCommand(charmove))
        {
            int undone = rewindMoves(board, history, currentPlayer, 1);
            if (undone > 0)
            {
                notice = "Rewound 1 move.";
            }
            else
            {
                notice = "Nothing to rewind yet.";
                cout << notice << endl;
#ifdef __EMSCRIPTEN__
                web_sync_board(
                    boardToString(board).c_str(),
                    "User",
                    currentPlayer,
                    3,
                    notice.c_str(),
                    static_cast<int>(history.size())
                );
                waitForKey("Press any key or click Continue...");
#else
                waitForKey("");
#endif
                notice.clear();
            }
            continue;
        }

        move = ValidateMove(board, toLowerTrim(charmove));

        if (move == -1)
        {
            cout << "Invalid Move. Please Enter Valid Move" << endl;
#ifdef __EMSCRIPTEN__
            web_sync_board(
                boardToString(board).c_str(),
                "User",
                currentPlayer,
                3,
                "Invalid move. Pick an empty cell (1-9).",
                static_cast<int>(history.size())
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
            history.push_back({row, col, currentPlayer});
        }

        if (checkWin(board, currentPlayer))
        {
            printBoard(board, "User");
            cout << "Player " << currentPlayer << " wins!" << endl;
            cout << "Press Enter for menu, or [U] to rewind..." << flush;
#ifdef __EMSCRIPTEN__
            web_sync_board(
                boardToString(board).c_str(),
                "User",
                currentPlayer,
                1,
                (string("Player ") + currentPlayer + " wins!").c_str(),
                static_cast<int>(history.size())
            );
            string after = web_read_line("Press Enter for menu, or click Rewind...");
            if (isRewindCommand(after))
            {
                rewindMoves(board, history, currentPlayer, 1);
                notice = "Rewound winning move.";
                continue;
            }
#else
            string after;
            getline(cin, after);
            if (isRewindCommand(after))
            {
                rewindMoves(board, history, currentPlayer, 1);
                notice = "Rewound winning move.";
                continue;
            }
#endif
            clearScreen();
            break;
        }

        if (isBoardFull(board))
        {
            printBoard(board, "User");
            cout << "It's a tie!" << endl;
            cout << "Press Enter for menu, or [U] to rewind..." << flush;
#ifdef __EMSCRIPTEN__
            web_sync_board(
                boardToString(board).c_str(),
                "User",
                currentPlayer,
                2,
                "It's a tie!",
                static_cast<int>(history.size())
            );
            string after = web_read_line("Press Enter for menu, or click Rewind...");
            if (isRewindCommand(after))
            {
                rewindMoves(board, history, currentPlayer, 1);
                notice = "Rewound final move.";
                continue;
            }
#else
            string after;
            getline(cin, after);
            if (isRewindCommand(after))
            {
                rewindMoves(board, history, currentPlayer, 1);
                notice = "Rewound final move.";
                continue;
            }
#endif
            clearScreen();
            break;
        }

        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }
}