#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "player.h"
#include "input.h"

static void seedOnce(void) {
    static int seeded = 0;
    if (!seeded) {
        srand((unsigned)time(NULL));
        seeded = 1;
    }
}

void registerPlayer(Player *p, int number) {
    char prompt[64];

    printf("\n%s--- Player %d Registration ---%s\n", COLOR_BLUE, number, COLOR_RESET);
    readName("First name : ",  p->first,  MAX_NAME);
    readName("Middle name: ",  p->middle, MAX_NAME);
    readName("Last name  : ",  p->last,   MAX_NAME);
    snprintf(prompt, sizeof prompt, "Age (5-120): ");
    p->age = readInt(prompt, 5, 120);

    snprintf(p->fullName, MAX_FULL_NAME, "%s %c. %s", p->first, p->middle[0], p->last);
}

void setupComputerPlayer(Player *p) {
    memset(p, 0, sizeof *p);
    strcpy(p->first, "Computer");
    strcpy(p->fullName, "Computer");
    p->age = 0;
}

int isComputerPlayer(const Player *p) {
    return strcmp(p->fullName, "Computer") == 0;
}

/* 1 if the Game ID is already used by a save file or the match history */
static int gameIDExists(int id) {
    char name[40];
    snprintf(name, sizeof name, "game_%d.txt", id);

    FILE *f = fopen(name, "r");
    if (f != NULL) {
        fclose(f);
        return 1;
    }

    /* ASSUMPTION: each line of match_history.txt starts with the Game ID
       (agree this format with Person 5). A false match only makes us pick
       another ID, so it is harmless. */
    f = fopen("match_history.txt", "r");
    if (f == NULL) return 0;

    char line[256];
    int used = 0;
    while (fgets(line, sizeof line, f) != NULL) {
        char *p = line;
        while (*p == ' ' || *p == '\t' || *p == '#') p++;
        if (isdigit((unsigned char)*p) && strtol(p, NULL, 10) == id) {
            used = 1;
            break;
        }
    }
    fclose(f);
    return used;
}

int generateGameID(void) {
    seedOnce();
    for (int tries = 0; tries < 1000; tries++) {
        int id = 1001 + rand() % 9000;           /* 1001..10000 */
        if (!gameIDExists(id)) return id;
    }
    for (int id = 1001; id <= 99999; id++)       /* fallback: first free ID */
        if (!gameIDExists(id)) return id;
    return -1;
}

/* lowest empty row in a column, or -1 if the column is full */
static int lowestEmptyRow(char board[ROWS][COLS], int col) {
    for (int r = ROWS - 1; r >= 0; r--)
        if (board[r][col] == ' ') return r;
    return -1;
}

int chooseComputerMove(char board[ROWS][COLS], int *row) {
    seedOnce();
    for (int tries = 0; tries < 100; tries++) {
        int col = rand() % COLS;
        int r = lowestEmptyRow(board, col);
        if (col >= 0 && col < COLS && r != -1) {
            *row = r;
            return col;
        }
    }
    /* unlucky random picks: take the first column that still has space */
    for (int col = 0; col < COLS; col++) {
        int r = lowestEmptyRow(board, col);
        if (r != -1) {
            *row = r;
            return col;
        }
    }
    return -1;   /* board is full */
}
