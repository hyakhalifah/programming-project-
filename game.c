#include <stdio.h>
#include "game.h"
#include "board.h"
#include "scoring.h"
#include "history.h"
#include "menu.h"
#include "input.h"
#include "player.h"
#include "saveload.h"
#include "records.h"

/* Places a piece for the player whose turn it is, updates score, history
   and turn. Returns the points earned, or -1 if the column is full. */
static int applyMove(GameState *g, History *h, int col) {
    char piece = (g->turn == 1) ? 'X' : 'O';
    int row = dropPiece(g->board, col, piece);
    if (row == -1) return -1;

    int gain = scoreMove(g->board, row, col);
    if (piece == 'X') g->score1 += gain;
    else              g->score2 += gain;
    pushMove(h, row, col, piece, gain);
    g->turn = (g->turn == 1) ? 2 : 1;
    return gain;
}

static void finishGame(GameState *g) {
    clearScreen();
    printGameScreen(g);

    printf("%s==============================================%s\n", COLOR_YELLOW, COLOR_RESET);
    if (g->score1 > g->score2)
        printf("%sGAME OVER! Player 1 (%s) Wins!%s\n", COLOR_YELLOW, g->players[0].fullName, COLOR_RESET);
    else if (g->score2 > g->score1)
        printf("%sGAME OVER! Player 2 (%s) Wins!%s\n", COLOR_YELLOW, g->players[1].fullName, COLOR_RESET);
    else
        printf("%sGAME OVER! It's a Draw!%s\n", COLOR_YELLOW, COLOR_RESET);
    printf("%sFinal scores: %s = %d  |  %s = %d%s\n", COLOR_YELLOW,
           g->players[0].fullName, g->score1, g->players[1].fullName, g->score2, COLOR_RESET);
    printf("%s==============================================%s\n", COLOR_YELLOW, COLOR_RESET);

    if (recordFinishedMatch(g)) printf("\nMatch recorded in the leaderboard.\n");
    invalidateSave(g->gameID);      /* finished games can never be loaded */
    pressEnterToContinue();
}

void playGame(GameState *g) {
    History h;
    char notice[120] = "";
    int needRedraw = 1;

    clearHistory(&h);

    while (1) {
        if (isBoardFull(g->board)) {
            finishGame(g);
            return;
        }

        if (needRedraw) {
            clearScreen();
            printGameScreen(g);
            if (notice[0] != '\0') {
                printf("%s\n\n", notice);
                notice[0] = '\0';
            }
            needRedraw = 0;
        }

        /* computer's turn: pick a random valid column */
        if (g->mode == MODE_PVC && g->turn == 2) {
            int row;
            int col = chooseComputerMove(g->board, &row);
            if (col == -1) continue;            /* board full, handled at the top */
            int gain = applyMove(g, &h, col);
            if (gain > 0)
                snprintf(notice, sizeof notice, "Computer played column %d and scored +%d!", col + 1, gain);
            else
                snprintf(notice, sizeof notice, "Computer played column %d.", col + 1);
            needRedraw = 1;
            continue;
        }

        int col = 0;
        char cmd = readGameCommand(&col);

        if (cmd == 'D') {
            char who[MAX_FULL_NAME];
            snprintf(who, sizeof who, "%s", g->players[g->turn - 1].fullName);
            int gain = applyMove(g, &h, col);
            if (gain == -1) {
                printf("Error: column %d is full. Choose another column.\n", col + 1);
                continue;
            }
            if (gain > 0) snprintf(notice, sizeof notice, "%s scored +%d!", who, gain);
            needRedraw = 1;
        } else if (cmd == 'U') {
            if (undoMove(g, &h)) {
                snprintf(notice, sizeof notice, "Move undone.");
                needRedraw = 1;
            }
        } else if (cmd == 'R') {
            if (redoMove(g, &h)) {
                snprintf(notice, sizeof notice, "Move redone.");
                needRedraw = 1;
            }
        } else if (cmd == 'N') {
            if (askYesNo("Restart the game from scratch? Scores and history will be cleared (y/n): ")) {
                restartGame(g, &h);
                snprintf(notice, sizeof notice, "Game restarted.");
                needRedraw = 1;
            }
        } else if (cmd == 'S') {
            saveGame(g);
        } else if (cmd == 'Q') {
            if (askYesNo("Quit to the main menu? Unsaved progress will be lost (y/n): ")) return;
        }
        /* cmd == 0: readGameCommand already printed the error */
    }
}
