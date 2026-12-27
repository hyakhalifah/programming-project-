#ifndef BOARD_H
#define BOARD_H

#include "common.h"

void initializeBoard(char board[ROWS][COLS]);
int  isColumnFull(char board[ROWS][COLS], int col);
int  isBoardFull(char board[ROWS][COLS]);
int  countPieces(char board[ROWS][COLS]);

/* Drops piece into col (0-based). Returns the row used, or -1 if the
   column is invalid or full. */
int  dropPiece(char board[ROWS][COLS], int col, char piece);

/* Draws only the colored grid. */
void printBoard(char board[ROWS][COLS]);

/* Draws the whole screen: banner, players, scores, turn, board, controls. */
void printGameScreen(GameState *g);

#endif
