#include <stdio.h>
#include "board.h"

void initializeBoard(char board[ROWS][COLS]) {
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            board[r][c] = ' ';
}

int isColumnFull(char board[ROWS][COLS], int col) {
    if (col < 0 || col >= COLS) return 1;
    return board[0][col] != ' ';
}

int isBoardFull(char board[ROWS][COLS]) {
    for (int c = 0; c < COLS; c++)
        if (board[0][c] == ' ') return 0;
    return 1;
}

int countPieces(char board[ROWS][COLS]) {
    int n = 0;
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            if (board[r][c] != ' ') n++;
    return n;
}

int dropPiece(char board[ROWS][COLS], int col, char piece) {
    if (col < 0 || col >= COLS) return -1;
    for (int r = ROWS - 1; r >= 0; r--) {
        if (board[r][col] == ' ') {
            board[r][col] = piece;
            return r;
        }
    }
    return -1;
}

static void printHorizontalLine(void) {
    printf("      %s+", COLOR_RED);
    for (int c = 0; c < COLS; c++) printf("---+");
    printf("%s\n", COLOR_RESET);
}

void printBoard(char board[ROWS][COLS]) {
    printf("\n      ");
    for (int c = 0; c < COLS; c++) printf("  %d ", c + 1);
    printf("\n");

    for (int r = 0; r < ROWS; r++) {
        printHorizontalLine();
        printf("      ");
        for (int c = 0; c < COLS; c++) {
            printf("%s|%s", COLOR_RED, COLOR_RESET);
            printf("%s %c %s", COLOR_WHITE, board[r][c], COLOR_RESET);
        }
        printf("%s|%s\n", COLOR_RED, COLOR_RESET);
    }
    printHorizontalLine();
}

void printGameScreen(GameState *g) {
    printf("%sCONNECT 4  |  Game ID: #%d  |  Mode: %s%s\n\n",
           COLOR_CYAN, g->gameID, g->mode == MODE_PVP ? "PvP" : "PvC", COLOR_RESET);

    printf("%sPlayer 1 (X): %s", COLOR_BLUE, g->players[0].fullName);
    printf(" (Age: %d)     Score: %d%s\n", g->players[0].age, g->score1, COLOR_RESET);

    printf("%sPlayer 2 (O): %s", COLOR_BLUE, g->players[1].fullName);
    if (g->mode == MODE_PVP) printf(" (Age: %d)", g->players[1].age);
    printf("     Score: %d%s\n", g->score2, COLOR_RESET);

    if (!isBoardFull(g->board)) {
        int t = (g->turn == 1) ? 0 : 1;
        printf("\n%sCurrent Turn: %s [%c]%s\n", COLOR_YELLOW,
               g->players[t].fullName, t == 0 ? 'X' : 'O', COLOR_RESET);
    }

    printBoard(g->board);

    if (!isBoardFull(g->board)) {
        printf("\n%s[1-7] Drop | [U] Undo | [R] Redo | [N] Restart | [S] Save | [Q] Quit%s\n\n",
               COLOR_CYAN, COLOR_RESET);
    }
}
