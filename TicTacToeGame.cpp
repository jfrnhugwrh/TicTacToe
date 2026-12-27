#include <iostream>
#include <string>
#include <typeinfo>

#ifndef __EMSCRIPTEN__
#ifdef _WIN32
#include <conio.h>
#endif
#endif

#include "supportlib.h"
#include "tictactoe.h"
#include "tictactoeai.h"

using namespace std;

void Menu()
{
    cout << "\nWelcome to Tic Tac Toe!" << endl;
    cout << "\t[1] Play against a Friend" << endl;
    cout << "\t[2] Play against the Computer" << endl;
    cout << "\t[0] Quit" << endl;
    cout << "Enter your choice: " << flush;
}

int main()
{
    int flag = 3;
    while (flag != 0)
    {
#ifdef __EMSCRIPTEN__
        web_set_phase("menu");
#endif
        Menu();
#ifdef __EMSCRIPTEN__
        string input = web_read_line("Enter your choice (1, 2, or 0): ");
        cout << input << endl;
        if (input == "1")
        {
            flag = 1;
        }
        else if (input == "2")
        {
            flag = 2;
        }
        else if (input == "0")
        {
            flag = 0;
        }
        else
        {
            flag = -1;
        }
#else
        if (!(cin >> flag))
        {
            cin.clear();
            string discard;
            getline(cin, discard);
            flag = -1;
        }
        else
        {
            string discard;
            getline(cin, discard);
        }
#endif
        switch (flag)
        {
        case 1:
        {
            tictactoe();
            break;
        }
        case 2:
        {
            tictactoeai();
            break;
        }
        case 0:
        {
            cout << "Goodbye!" << endl;
#ifdef __EMSCRIPTEN__
            web_set_phase("exited");
#endif
            break;
        }
        default:
        {
            cout << "Invalid choice. Try again." << endl;
            break;
        }
        }
    }
    return 0;
}