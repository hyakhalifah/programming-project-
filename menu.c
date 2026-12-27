#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "menu.h"
#include "player.h"
#include "input.h"

void clearScreen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void printWelcomeBanner(void) {
    printf("%s", COLOR_YELLOW);
    printf("==============================================\n");
    printf("        CONNECT 4 - TOURNAMENT EDITION\n");
    printf("==============================================\n");
    printf("%s", COLOR_RESET);
}

void printMainMenu(void) {
    printf("\n%s            --- MAIN MENU ---%s\n\n", COLOR_CYAN, COLOR_RESET);
    printf("  [1] New Game: Player 1 vs. Player 2 (PvP)\n");
    printf("  [2] New Game: Player 1 vs. Computer (PvC)\n");
    printf("  [3] Load Saved Game (Enter Game ID)\n");
    printf("  [4] Leaderboard & Match History Queries\n");
    printf("  [5] How to Play & Scoring Rules\n");
    printf("  [6] Exit Game\n\n");
}

int getMainMenuChoice(void) {
    printWelcomeBanner();
    printMainMenu();
    return readInt("Please select an option [1-6]: ", 1, 6);
}

void showHowToPlay(void) {
    printf("\n%s=========== HOW TO PLAY ===========%s\n\n", COLOR_YELLOW, COLOR_RESET);
    printf("* Two players take turns dropping a piece into one of 7 columns.\n");
    printf("  Player 1 uses 'X'. Player 2 (or the Computer) uses 'O'.\n");
    printf("* A piece falls to the lowest empty cell of the chosen column.\n");
    printf("* The game does NOT stop at the first 4-in-a-row. It continues\n");
    printf("  until all 42 cells are filled. The highest score wins.\n\n");
    printf("%s=========== SCORING RULES ===========%s\n\n", COLOR_YELLOW, COLOR_RESET);
    printf("  4 identical pieces in a row ... +100 points\n");
    printf("  5 identical pieces in a row ... +150 points\n");
    printf("  6 identical pieces in a row ... +200 points\n");
    printf("  (horizontal, vertical or diagonal; the full value is added)\n\n");
    printf("%s=========== CONTROLS ===========%s\n\n", COLOR_YELLOW, COLOR_RESET);
    printf("  [1-7] Drop a piece in that column\n");
    printf("  [U] Undo   [R] Redo   [N] Restart   [S] Save   [Q] Quit\n");
    pressEnterToContinue();
}

int setupNewGame(GameState *g, GameMode mode) {
    memset(g, 0, sizeof *g);

    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            g->board[r][c] = ' ';

    g->mode = mode;
    g->turn = 1;
    g->score1 = 0;
    g->score2 = 0;

    registerPlayer(&g->players[0], 1);

    if (mode == MODE_PVP) {
        /* profiles are identified by full name, so the two must differ */
        while (1) {
            registerPlayer(&g->players[1], 2);
            if (strcmp(g->players[0].fullName, g->players[1].fullName) != 0) break;
            printf("Error: Player 2 has the same name as Player 1. Enter different details.\n");
        }
    } else {
        setupComputerPlayer(&g->players[1]);
    }

    g->gameID = generateGameID();
    if (g->gameID == -1) {
        printf("Error: could not generate a Game ID.\n");
        return 0;
    }

    getCurrentTimestamp(g->startTime, sizeof g->startTime);
    return 1;
}
