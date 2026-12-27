#!/usr/bin/env bash
set -euo pipefail

mkdir -p public

em++ TicTacToeGame.cpp \
  -std=c++17 \
  -O2 \
  -sASYNCIFY \
  -sASYNCIFY_STACK_SIZE=65536 \
  -sALLOW_MEMORY_GROWTH=1 \
  -sMODULARIZE=1 \
  -sEXPORT_NAME=createTicTacToeModule \
  -sEXPORTED_FUNCTIONS='["_main","_malloc","_free"]' \
  -sEXPORTED_RUNTIME_METHODS='["UTF8ToString","stringToUTF8","lengthBytesUTF8","FS"]' \
  -sENVIRONMENT=web \
  -o public/tictactoe.js

ls -lh public/tictactoe.js public/tictactoe.wasm
