#pragma once

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>

EM_JS(void, web_clear_screen, (), {
    if (window.TicTacToeUI && window.TicTacToeUI.clear) {
        window.TicTacToeUI.clear();
    }
});

EM_JS(void, web_sync_board, (const char *cells, const char *mode, char currentPlayer, int stateCode, const char *message, int historyCount), {
    if (window.TicTacToeUI && window.TicTacToeUI.syncBoard) {
        window.TicTacToeUI.syncBoard(
            UTF8ToString(cells),
            UTF8ToString(mode),
            String.fromCharCode(currentPlayer),
            stateCode,
            UTF8ToString(message),
            historyCount
        );
    }
});

EM_JS(void, web_set_phase, (const char *phase), {
    if (window.TicTacToeUI && window.TicTacToeUI.setPhase) {
        window.TicTacToeUI.setPhase(UTF8ToString(phase));
    }
});

EM_ASYNC_JS(char *, web_read_line_alloc, (const char *promptText), {
    var line = "";
    if (window.TicTacToeUI && window.TicTacToeUI.readLine) {
        line = await window.TicTacToeUI.readLine(UTF8ToString(promptText));
    }
    var len = lengthBytesUTF8(line) + 1;
    var ptr = _malloc(len);
    stringToUTF8(line, ptr, len);
    return ptr;
});

EM_ASYNC_JS(void, web_wait_key, (const char *promptText), {
    if (window.TicTacToeUI && window.TicTacToeUI.waitKey) {
        await window.TicTacToeUI.waitKey(UTF8ToString(promptText));
    }
});

EM_ASYNC_JS(void, web_sleep_ms, (int ms), {
    await new Promise(function (resolve) { setTimeout(resolve, ms); });
});

inline std::string web_read_line(const std::string &promptText)
{
    char *raw = web_read_line_alloc(promptText.c_str());
    std::string result(raw ? raw : "");
    std::free(raw);
    return result;
}

inline std::string boardToString(const std::vector<std::vector<char>> &board)
{
    std::string s;
    s.reserve(9);
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            s.push_back(board[i][j]);
        }
    }
    return s;
}
#endif

using namespace std;

inline void clearScreen()
{
#ifdef __EMSCRIPTEN__
    web_clear_screen();
#elif defined(_WIN32)
    system("CLS");
#else
    system("clear");
#endif
}

inline void printBoard(const vector<vector<char>> &board, string GameMode)
{
    int counter = 1;
    clearScreen();
    cout << "TIC TAC TOE - User vs " << GameMode << endl;
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            cout << board[i][j];
            if (j < 2)
            {
                cout << " | ";
            }
        }
        cout << "\t";
        for (int j = 0; j < 3; ++j)
        {
            cout << counter++;
            if (j < 2)
            {
                cout << " | ";
            }
        }
        cout << endl;
        if (i < 2)
        {
            cout << "---------\t---------" << endl;
        }
    }
    cout << flush;
}

inline int ValidateMove(const vector<vector<char>> &board, string charmove)
{
    if (charmove.length() == 1 && charmove[0] >= '1' && charmove[0] <= '9')
    {
        int move = charmove[0] - '0';
        int row = (move - 1) / 3;
        int col = (move - 1) % 3;
        if (board[row][col] != ' ')
        {
            return -1;
        }
        return move;
    }
    else
    {
        return -1;
    }
}

inline char ValidateTurn(string charmove)
{
    if (charmove.length() == 1 && (charmove[0] == 'X' || charmove[0] == 'x'))
    {
        return 'X';
    }
    else if (charmove.length() == 1 && (charmove[0] == 'O' || charmove[0] == 'o'))
    {
        return 'O';
    }
    else
    {
        return ' ';
    }
}

inline int convertChar(char c)
{
    if (c >= '1' && c <= '9')
    {
        return c - '0';
    }
    else if (c == '0')
    {
        return 0;
    }
    else
    {
        return -1;
    }
}

inline bool checkWin(const vector<vector<char>> &board, char player)
{
    for (int i = 0; i < 3; ++i)
    {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player))
        {
            return true;
        }
    }

    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player))
    {
        return true;
    }

    return false;
}

inline bool isBoardFull(const vector<vector<char>> &board)
{
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            if (board[i][j] == ' ')
            {
                return false;
            }
        }
    }
    return true;
}

inline void convertMove(int move, int &row, int &col)
{
    move--;
    row = move / 3;
    col = move % 3;
}

inline int evaluate(const vector<vector<char>> &board)
{
    if (checkWin(board, 'X'))
    {
        return -1;
    }
    else if (checkWin(board, 'O'))
    {
        return 1;
    }

    if (isBoardFull(board))
    {
        return 0;
    }

    return -2;
}

struct MoveRecord
{
    int row;
    int col;
    char player;
};

inline string toLowerTrim(const string &input)
{
    size_t start = 0;
    while (start < input.size() && isspace(static_cast<unsigned char>(input[start])))
    {
        ++start;
    }
    size_t end = input.size();
    while (end > start && isspace(static_cast<unsigned char>(input[end - 1])))
    {
        --end;
    }
    string result;
    result.reserve(end - start);
    for (size_t i = start; i < end; ++i)
    {
        result.push_back(static_cast<char>(tolower(static_cast<unsigned char>(input[i]))));
    }
    return result;
}

inline bool isRewindCommand(const string &input)
{
    string cmd = toLowerTrim(input);
    return cmd == "u" || cmd == "r" || cmd == "z" || cmd == "undo" || cmd == "rewind" || cmd == "back";
}

inline int rewindMoves(vector<vector<char>> &board, vector<MoveRecord> &history, char &currentPlayer, int count)
{
    int undone = 0;
    while (undone < count && !history.empty())
    {
        MoveRecord last = history.back();
        history.pop_back();
        board[last.row][last.col] = ' ';
        currentPlayer = last.player;
        ++undone;
    }
    return undone;
}

inline int minimax(vector<vector<char>> &board, int depth, bool isMaximizing)
{
    int score = evaluate(board);

    if (score == 1)
    {
        return 10 - depth;
    }
    if (score == -1)
    {
        return depth - 10;
    }
    if (score == 0)
    {
        return 0;
    }

    if (isMaximizing)
    {
        int maxEval = -1000;
        for (int i = 0; i < 3; ++i)
        {
            for (int j = 0; j < 3; ++j)
            {
                if (board[i][j] == ' ')
                {
                    board[i][j] = 'O';
                    int eval = minimax(board, depth + 1, false);
                    board[i][j] = ' ';
                    maxEval = max(maxEval, eval);
                }
            }
        }
        return maxEval;
    }
    else
    {
        int minEval = 1000;
        for (int i = 0; i < 3; ++i)
        {
            for (int j = 0; j < 3; ++j)
            {
                if (board[i][j] == ' ')
                {
                    board[i][j] = 'X';
                    int eval = minimax(board, depth + 1, true);
                    board[i][j] = ' ';
                    minEval = min(minEval, eval);
                }
            }
        }
        return minEval;
    }
}