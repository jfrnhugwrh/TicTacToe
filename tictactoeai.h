#pragma once

#include <chrono>
#include <iostream>
#include <random>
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

enum class AIDifficulty
{
    Easy = 1,
    Medium = 2,
    Hard = 3
};

inline string difficultyName(AIDifficulty diff)
{
    switch (diff)
    {
    case AIDifficulty::Easy:
        return "Easy";
    case AIDifficulty::Medium:
        return "Medium";
    case AIDifficulty::Hard:
    default:
        return "Hard";
    }
}

inline mt19937 &getAIRng()
{
    static mt19937 rng([]() {
        random_device rd;
        auto now = static_cast<unsigned int>(
            chrono::steady_clock::now().time_since_epoch().count()
        );
        return rd() ^ now;
    }());
    return rng;
}

inline void pauseHalfSecond()
{
#ifdef __EMSCRIPTEN__
    web_sleep_ms(300);
#else
    usleep(500000);
#endif
}

inline int findImmediateWinningMove(vector<vector<char>> &board, char player)
{
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            if (board[i][j] == ' ')
            {
                board[i][j] = player;
                bool wins = checkWin(board, player);
                board[i][j] = ' ';
                if (wins)
                {
                    return i * 3 + j + 1;
                }
            }
        }
    }
    return -1;
}

inline int pickRandomMove(const vector<vector<char>> &board)
{
    vector<int> available;
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            if (board[i][j] == ' ')
            {
                available.push_back(i * 3 + j + 1);
            }
        }
    }
    if (available.empty())
    {
        return -1;
    }
    uniform_int_distribution<size_t> dist(0, available.size() - 1);
    return available[dist(getAIRng())];
}

inline int pickMinimaxMove(vector<vector<char>> &board)
{
    int bestMove = -1;
    int bestScore = -1000;
    vector<int> tiedBest;

    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            if (board[i][j] == ' ')
            {
                board[i][j] = 'O';
                int moveScore = minimax(board, 0, false);
                board[i][j] = ' ';

                int moveNum = i * 3 + j + 1;
                if (moveScore > bestScore)
                {
                    bestScore = moveScore;
                    bestMove = moveNum;
                    tiedBest.clear();
                    tiedBest.push_back(moveNum);
                }
                else if (moveScore == bestScore)
                {
                    tiedBest.push_back(moveNum);
                }
            }
        }
    }

    if (tiedBest.size() > 1)
    {
        uniform_int_distribution<size_t> dist(0, tiedBest.size() - 1);
        return tiedBest[dist(getAIRng())];
    }
    return bestMove;
}

inline int makeAIMove(vector<vector<char>> &board, AIDifficulty difficulty = AIDifficulty::Hard)
{
    int chosenMove = -1;

    if (difficulty == AIDifficulty::Easy)
    {
        chosenMove = pickRandomMove(board);
    }
    else if (difficulty == AIDifficulty::Medium)
    {
        // Always take an immediate win; otherwise mix smart Minimax and occasional mistakes
        chosenMove = findImmediateWinningMove(board, 'O');
        if (chosenMove == -1)
        {
            uniform_int_distribution<int> pct(1, 100);
            if (pct(getAIRng()) <= 65)
            {
                chosenMove = pickMinimaxMove(board);
            }
            else
            {
                chosenMove = pickRandomMove(board);
            }
        }
    }
    else
    {
        chosenMove = pickMinimaxMove(board);
    }

    if (chosenMove != -1)
    {
        int row, col;
        convertMove(chosenMove, row, col);
        board[row][col] = 'O';
    }
    return chosenMove;
}

inline bool selectAIDifficulty(AIDifficulty &difficulty)
{
    while (true)
    {
        clearScreen();
#ifdef __EMSCRIPTEN__
        web_set_phase("difficulty");
#endif
        cout << "TIC TAC TOE - Choose AI Difficulty" << endl;
        cout << "\t[1] Easy   (Random moves)" << endl;
        cout << "\t[2] Medium (Mix of strategy & mistakes)" << endl;
        cout << "\t[3] Hard   (Unbeatable Minimax AI)" << endl;
        cout << "\t[0] Back to Main Menu" << endl;
        cout << "Enter difficulty: " << flush;

        string choice;
#ifdef __EMSCRIPTEN__
        choice = web_read_line("Choose difficulty (1=Easy, 2=Medium, 3=Hard, 0=Back): ");
        cout << choice << endl;
#else
        getline(cin, choice);
#endif
        string cmd = toLowerTrim(choice);

        if (cmd == "1" || cmd == "easy")
        {
            difficulty = AIDifficulty::Easy;
            return true;
        }
        if (cmd == "2" || cmd == "medium")
        {
            difficulty = AIDifficulty::Medium;
            return true;
        }
        if (cmd == "3" || cmd == "hard")
        {
            difficulty = AIDifficulty::Hard;
            return true;
        }
        if (cmd == "0" || cmd == "back" || cmd == "menu" || cmd == "q")
        {
            clearScreen();
            return false;
        }

        cout << "Invalid choice. Please enter 1, 2, 3, or 0." << endl;
#ifdef __EMSCRIPTEN__
        web_sleep_ms(500);
#endif
    }
}

inline void tictactoeai()
{
    AIDifficulty difficulty = AIDifficulty::Hard;
    if (!selectAIDifficulty(difficulty))
    {
        return;
    }

    string modeLabel = string("AI (") + difficultyName(difficulty) + ")";
    vector<vector<char>> board(3, vector<char>(3, ' '));
    vector<MoveRecord> history;
    char currentPlayer = 'X';
    string charmove;
    string notice;
    int move;

#ifdef __EMSCRIPTEN__
    web_set_phase("ai");
#endif

    while (true)
    {
        printBoard(board, modeLabel);
        if (!notice.empty())
        {
            cout << notice << endl;
        }

        if (currentPlayer == 'X')
        {
            string statusMsg = notice.empty()
                ? string("Player X (You) — choose a cell (1-9)")
                : notice + " | Player X's turn";
            notice.clear();

#ifdef __EMSCRIPTEN__
            web_sync_board(
                boardToString(board).c_str(),
                modeLabel.c_str(),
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
                history.empty()
                    ? "Player X, enter move (1-9): "
                    : "Player X, enter move (1-9) or U to rewind: "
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
                int target = history.size() >= 2 ? 2 : 1;
                int undone = rewindMoves(board, history, currentPlayer, target);
                if (undone > 0)
                {
                    currentPlayer = 'X';
                    notice = (undone == 2) ? "Rewound last round (2 moves)." : "Rewound 1 move.";
                }
                else
                {
                    notice = "Nothing to rewind yet.";
                    cout << notice << endl;
#ifdef __EMSCRIPTEN__
                    web_sync_board(
                        boardToString(board).c_str(),
                        modeLabel.c_str(),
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
                    modeLabel.c_str(),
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
        }
        else
        {
#ifdef __EMSCRIPTEN__
            web_sync_board(
                boardToString(board).c_str(),
                modeLabel.c_str(),
                currentPlayer,
                4,
                (difficultyName(difficulty) + " AI is thinking...").c_str(),
                static_cast<int>(history.size())
            );
#endif
            cout << "Thinking" << flush;
            for (int j = 0; j < 3; ++j)
            {
                cout << "." << flush;
                pauseHalfSecond();
            }
            cout << endl;
            int aiMove = makeAIMove(board, difficulty);
            if (aiMove != -1)
            {
                int row, col;
                convertMove(aiMove, row, col);
                history.push_back({row, col, 'O'});
            }
        }

        if (checkWin(board, currentPlayer))
        {
            printBoard(board, modeLabel);
            string winMsg = (currentPlayer == 'O')
                ? (string("AI (") + difficultyName(difficulty) + ") Wins!")
                : (string("Player ") + currentPlayer + " Wins!");
            cout << winMsg << endl;
            cout << "Press Enter for menu, or [U] to rewind..." << flush;
            int rewindCount = (currentPlayer == 'O') ? 2 : 1;
#ifdef __EMSCRIPTEN__
            web_sync_board(
                boardToString(board).c_str(),
                modeLabel.c_str(),
                currentPlayer,
                1,
                winMsg.c_str(),
                static_cast<int>(history.size())
            );
            string after = web_read_line("Press Enter for menu, or click Rewind...");
            if (isRewindCommand(after))
            {
                int undone = rewindMoves(board, history, currentPlayer, rewindCount);
                currentPlayer = 'X';
                notice = (undone == 2) ? "Rewound last round (2 moves)." : "Rewound winning move.";
                continue;
            }
#else
            string after;
            getline(cin, after);
            if (isRewindCommand(after))
            {
                int undone = rewindMoves(board, history, currentPlayer, rewindCount);
                currentPlayer = 'X';
                notice = (undone == 2) ? "Rewound last round (2 moves)." : "Rewound winning move.";
                continue;
            }
#endif
            clearScreen();
            break;
        }

        if (isBoardFull(board))
        {
            printBoard(board, modeLabel);
            cout << "It's a tie!" << endl;
            cout << "Press Enter for menu, or [U] to rewind..." << flush;
            int rewindCount = (currentPlayer == 'O') ? 2 : 1;
#ifdef __EMSCRIPTEN__
            web_sync_board(
                boardToString(board).c_str(),
                modeLabel.c_str(),
                currentPlayer,
                2,
                "It's a tie!",
                static_cast<int>(history.size())
            );
            string after = web_read_line("Press Enter for menu, or click Rewind...");
            if (isRewindCommand(after))
            {
                int undone = rewindMoves(board, history, currentPlayer, rewindCount);
                currentPlayer = 'X';
                notice = (undone == 2) ? "Rewound last round (2 moves)." : "Rewound final move.";
                continue;
            }
#else
            string after;
            getline(cin, after);
            if (isRewindCommand(after))
            {
                int undone = rewindMoves(board, history, currentPlayer, rewindCount);
                currentPlayer = 'X';
                notice = (undone == 2) ? "Rewound last round (2 moves)." : "Rewound final move.";
                continue;
            }
#endif
            clearScreen();
            break;
        }

        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }
}
