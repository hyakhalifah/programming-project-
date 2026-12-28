#include <stdio.h>
#include "board.h"

void initializeBoard(char board[ROWS][COLS]) {
    int i;
    int j;

    for (i = 0; i < ROWS; i = i + 1) {
        for (j = 0; j < COLS; j = j + 1) {
            board[i][j] = ' ';
        }
    }
}

int isColumnFull(const char board[ROWS][COLS], int col) {
    if (col < 0 || col >= COLS) {
        return 1;
    }

    if (board[0][col] != ' ') {
        return 1;
    }

    return 0;
}

int isBoardFull(const char board[ROWS][COLS]) {
    int j;

    for (j = 0; j < COLS; j = j + 1) {
        if (board[0][j] == ' ') {
            return 0;
        }
    }

    return 1;
}

int countPieces(const char board[ROWS][COLS]) {
    int i;
    int j;
    int total = 0;

    for (i = 0; i < ROWS; i = i + 1) {
        for (j = 0; j < COLS; j = j + 1) {
            if (board[i][j] != ' ') {
                total = total + 1;
            }
        }
    }

    return total;
}

int dropPiece(char board[ROWS][COLS], int col, char piece) {
    int i;

    if (col < 0 || col >= COLS) {
        return -1;
    }

    for (i = ROWS - 1; i >= 0; i = i - 1) {
        if (board[i][col] == ' ') {
            board[i][col] = piece;
            return i;
        }
    }

    return -1;
}

static void printHorizontalLine(void) {
    int j;

    printf("      %s+", COLOR_RED);
    for (j = 0; j < COLS; j = j + 1) {
        printf("---+");
    }
    printf("%s\n", COLOR_RESET);
}

void printBoard(const char board[ROWS][COLS]) {
    int i;
    int j;

    printf("\n      ");
    for (j = 0; j < COLS; j = j + 1) {
        printf("  %d ", j + 1);
    }
    printf("\n");

    for (i = 0; i < ROWS; i = i + 1) {
        printHorizontalLine();
        printf("      ");
        for (j = 0; j < COLS; j = j + 1) {
            printf("%s|%s", COLOR_RED, COLOR_RESET);
            printf("%s %c %s", COLOR_WHITE, board[i][j], COLOR_RESET);
        }
        printf("%s|%s\n", COLOR_RED, COLOR_RESET);
    }

    printHorizontalLine();
}

void printGameScreen(const GameState *g) {
    if (g->mode == MODE_PVP) {
        printf("%sCONNECT 4  |  Game ID: #%d  |  Mode: PvP%s\n\n", COLOR_CYAN, g->gameID, COLOR_RESET);
    } else {
        printf("%sCONNECT 4  |  Game ID: #%d  |  Mode: PvC%s\n\n", COLOR_CYAN, g->gameID, COLOR_RESET);
    }

    printf("%sPlayer 1 (X): %s", COLOR_BLUE, g->players[0].fullName);
    printf(" (Age: %d)     Score: %d%s\n", g->players[0].age, g->score1, COLOR_RESET);

    printf("%sPlayer 2 (O): %s", COLOR_BLUE, g->players[1].fullName);
    if (g->mode == MODE_PVP) {
        printf(" (Age: %d)", g->players[1].age);
    }
    printf("     Score: %d%s\n", g->score2, COLOR_RESET);

    if (!isBoardFull(g->board)) {
        if (g->turn == 1) {
            printf("\n%sCurrent Turn: %s [X]%s\n", COLOR_YELLOW, g->players[0].fullName, COLOR_RESET);
        } else {
            printf("\n%sCurrent Turn: %s [O]%s\n", COLOR_YELLOW, g->players[1].fullName, COLOR_RESET);
        }
    }

    printBoard(g->board);

    if (!isBoardFull(g->board)) {
        printf("\n%s[1-7] Drop | [U] Undo | [R] Redo | [N] Restart | [S] Save | [Q] Quit%s\n\n",
               COLOR_CYAN, COLOR_RESET);
    }
}
