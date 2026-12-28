#ifndef BOARD_H
#define BOARD_H
#include "common.h"

void initializeBoard(char board[ROWS][COLS]);
int isColumnFull(const char board[ROWS][COLS], int col);
int isBoardFull(const char board[ROWS][COLS]);
int countPieces(const char board[ROWS][COLS]);
int dropPiece(char board[ROWS][COLS], int col, char piece);
void printBoard(const char board[ROWS][COLS]);
void printGameScreen(const GameState *g);

#endif
