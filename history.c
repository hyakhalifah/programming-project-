#include <stdio.h>
#include "history.h"
#include "board.h"

void clearHistory(History *h) {
    h->undoCount = 0;
    h->redoCount = 0;
}

void pushMove(History *h, int row, int col, char piece, int gain) {
    if (h->undoCount < ROWS * COLS) {
        Move m = {row, col, piece, gain};
        h->undoStack[h->undoCount++] = m;
    }
    h->redoCount = 0;
}

static void addScore(GameState *g, char piece, int points) {
    if (piece == 'X') g->score1 += points;
    else              g->score2 += points;
}

static void undoOne(GameState *g, History *h) {
    Move m = h->undoStack[--h->undoCount];
    g->board[m.row][m.col] = ' ';
    addScore(g, m.piece, -m.gain);
    g->turn = (m.piece == 'X') ? 1 : 2;      /* that player moves again */
    h->redoStack[h->redoCount++] = m;
}

static void redoOne(GameState *g, History *h) {
    Move m = h->redoStack[--h->redoCount];
    g->board[m.row][m.col] = m.piece;
    addScore(g, m.piece, m.gain);
    g->turn = (m.piece == 'X') ? 2 : 1;
    h->undoStack[h->undoCount++] = m;
}

int undoMove(GameState *g, History *h) {
    int need = (g->mode == MODE_PVC) ? 2 : 1;
    if (h->undoCount < need) {
        printf("Error: there is no move to undo.\n");
        return 0;
    }
    for (int i = 0; i < need; i++) undoOne(g, h);
    return 1;
}

int redoMove(GameState *g, History *h) {
    int need = (g->mode == MODE_PVC) ? 2 : 1;
    if (h->redoCount < need) {
        printf("Error: there is no move to redo.\n");
        return 0;
    }
    for (int i = 0; i < need; i++) redoOne(g, h);
    return 1;
}

void restartGame(GameState *g, History *h) {
    initializeBoard(g->board);
    clearHistory(h);
    g->score1 = 0;
    g->score2 = 0;
    g->turn = 1;
}
