#ifndef HISTORY_H
#define HISTORY_H

#include "common.h"

typedef struct {
    int  row;
    int  col;
    char piece;     /* 'X' or 'O' */
    int  gain;      /* points this move earned (needed to undo the score) */
} Move;

typedef struct {
    Move undoStack[ROWS * COLS];
    int  undoCount;
    Move redoStack[ROWS * COLS];
    int  redoCount;
} History;

void clearHistory(History *h);

/* Records a played move. A new move clears the redo stack. */
void pushMove(History *h, int row, int col, char piece, int gain);

/* Return 1 on success, 0 if there is nothing to undo/redo (a message is
   printed). In PvC mode they work on two moves (computer + human). */
int  undoMove(GameState *g, History *h);
int  redoMove(GameState *g, History *h);

/* Clears board, history and scores; turn goes back to Player 1. */
void restartGame(GameState *g, History *h);

#endif
