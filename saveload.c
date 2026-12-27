#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "saveload.h"
#include "board.h"
#include "input.h"
#include "records.h"

#define TEMP_INDEX_FILE "saved_games.tmp"

static void saveFileName(int id, char *buf, int size) {
    snprintf(buf, (size_t)size, "game_%d.txt", id);
}

/* ---------- index of saved games ---------- */

static int indexContains(int id) {
    FILE *f = fopen(SAVE_INDEX_FILE, "r");
    if (f == NULL) return 0;
    char line[64];
    int found = 0;
    while (fgets(line, sizeof line, f) != NULL) {
        if (atoi(line) == id) { found = 1; break; }
    }
    fclose(f);
    return found;
}

static int indexCount(void) {
    FILE *f = fopen(SAVE_INDEX_FILE, "r");
    if (f == NULL) return 0;
    char line[64];
    int n = 0;
    while (fgets(line, sizeof line, f) != NULL)
        if (atoi(line) > 0) n++;
    fclose(f);
    return n;
}

static void printIndex(void) {
    FILE *f = fopen(SAVE_INDEX_FILE, "r");
    if (f == NULL) return;
    char line[64];
    printf("Saved games (Game IDs):");
    while (fgets(line, sizeof line, f) != NULL) {
        int id = atoi(line);
        if (id > 0) printf(" %d", id);
    }
    printf("\n");
    fclose(f);
}

static void addToIndex(int id) {
    if (indexContains(id)) return;
    FILE *f = fopen(SAVE_INDEX_FILE, "a");
    if (f == NULL) return;
    fprintf(f, "%d\n", id);
    fclose(f);
}

static void removeFromIndex(int id) {
    FILE *in = fopen(SAVE_INDEX_FILE, "r");
    if (in == NULL) return;
    FILE *out = fopen(TEMP_INDEX_FILE, "w");
    if (out == NULL) { fclose(in); return; }
    char line[64];
    while (fgets(line, sizeof line, in) != NULL) {
        int v = atoi(line);
        if (v > 0 && v != id) fprintf(out, "%d\n", v);
    }
    fclose(in);
    fclose(out);
    remove(SAVE_INDEX_FILE);
    rename(TEMP_INDEX_FILE, SAVE_INDEX_FILE);
}

/* ---------- saving ---------- */

int saveGame(GameState *g) {
    if (countPieces(g->board) == 0) {
        printf("Cannot save an empty game. Make at least one move first.\n");
        return 0;
    }

    char name[40], ts[24];
    saveFileName(g->gameID, name, sizeof name);
    FILE *f = fopen(name, "w");
    if (f == NULL) {
        printf("Error: could not create %s.\n", name);
        return 0;
    }
    getCurrentTimestamp(ts, sizeof ts);

    fprintf(f, "GAME_ID: %d\n", g->gameID);
    fprintf(f, "TIMESTAMP: %s\n", ts);
    fprintf(f, "MODE: %s\n", g->mode == MODE_PVP ? "PvP" : "PvC");
    fprintf(f, "TURN: %d\n", g->turn);
    fprintf(f, "PLAYER1_NAME: %s\n", g->players[0].fullName);
    fprintf(f, "PLAYER1_SCORE: %d\n", g->score1);
    fprintf(f, "PLAYER2_NAME: %s\n", g->players[1].fullName);
    fprintf(f, "PLAYER2_SCORE: %d\n", g->score2);
    fprintf(f, "BOARD:\n");
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            char ch = g->board[r][c] == ' ' ? '.' : g->board[r][c];
            fprintf(f, c < COLS - 1 ? "%c " : "%c\n", ch);
        }
    }
    /* ages are stored after the board so the top of the file matches the spec */
    fprintf(f, "PLAYER1_AGE: %d\n", g->players[0].age);
    fprintf(f, "PLAYER2_AGE: %d\n", g->players[1].age);

    if (fclose(f) != 0) {
        printf("Error: could not write %s.\n", name);
        return 0;
    }
    addToIndex(g->gameID);
    printf("Game saved to %s.\n", name);
    return 1;
}

/* ---------- loading ---------- */

static void stripEnd(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r' || s[n - 1] == ' ')) s[--n] = '\0';
}

/* Reads one "KEY: value" line. Returns 1 if the key matches. */
static int readField(FILE *f, const char *key, char *value, int size) {
    char line[256];
    if (fgets(line, sizeof line, f) == NULL) return 0;
    stripEnd(line);
    size_t kl = strlen(key);
    if (strncmp(line, key, kl) != 0 || line[kl] != ':') return 0;
    const char *v = line + kl + 1;
    while (*v == ' ') v++;
    if (strlen(v) >= (size_t)size) return 0;
    strcpy(value, v);
    return 1;
}

static int toIntRange(const char *s, int min, int max, int *out) {
    char *end;
    long v = strtol(s, &end, 10);
    if (*s == '\0' || *end != '\0' || v < min || v > max) return 0;
    *out = (int)v;
    return 1;
}

static int validName(const char *s) {
    if (s[0] == '\0') return 0;
    for (; *s; s++)
        if (*s == '|' || (unsigned char)*s < 32) return 0;
    return 1;
}

/* Returns 1 if the file was read and the data is valid. */
static int readSaveFile(int id, GameState *g) {
    char name[40], v[256];
    int val;
    saveFileName(id, name, sizeof name);
    FILE *f = fopen(name, "r");
    if (f == NULL) return 0;

    memset(g, 0, sizeof *g);
    int ok = 1;

    ok = ok && readField(f, "GAME_ID", v, sizeof v) && toIntRange(v, 1, 999999, &val) && val == id;
    g->gameID = id;
    ok = ok && readField(f, "TIMESTAMP", g->startTime, sizeof g->startTime);
    ok = ok && readField(f, "MODE", v, sizeof v);
    if (ok) {
        if (strcmp(v, "PvP") == 0) g->mode = MODE_PVP;
        else if (strcmp(v, "PvC") == 0) g->mode = MODE_PVC;
        else ok = 0;
    }
    ok = ok && readField(f, "TURN", v, sizeof v) && toIntRange(v, 1, 2, &g->turn);
    ok = ok && readField(f, "PLAYER1_NAME", g->players[0].fullName, MAX_FULL_NAME);
    ok = ok && readField(f, "PLAYER1_SCORE", v, sizeof v) && toIntRange(v, 0, 99999, &g->score1);
    ok = ok && readField(f, "PLAYER2_NAME", g->players[1].fullName, MAX_FULL_NAME);
    ok = ok && readField(f, "PLAYER2_SCORE", v, sizeof v) && toIntRange(v, 0, 99999, &g->score2);
    ok = ok && readField(f, "BOARD", v, sizeof v) && v[0] == '\0';
    ok = ok && validName(g->players[0].fullName) && validName(g->players[1].fullName);

    /* board: 6 lines like ". . X O . . ." */
    for (int r = 0; ok && r < ROWS; r++) {
        char line[64];
        if (fgets(line, sizeof line, f) == NULL) { ok = 0; break; }
        stripEnd(line);
        if (strlen(line) != 2 * COLS - 1) { ok = 0; break; }
        for (int c = 0; c < COLS; c++) {
            char ch = line[2 * c];
            if (c < COLS - 1 && line[2 * c + 1] != ' ') ok = 0;
            if (ch == '.') g->board[r][c] = ' ';
            else if (ch == 'X' || ch == 'O') g->board[r][c] = ch;
            else ok = 0;
        }
    }

    ok = ok && readField(f, "PLAYER1_AGE", v, sizeof v) && toIntRange(v, 0, 120, &g->players[0].age);
    ok = ok && readField(f, "PLAYER2_AGE", v, sizeof v) && toIntRange(v, 0, 120, &g->players[1].age);
    fclose(f);
    if (!ok) return 0;

    /* consistency checks: pieces must obey gravity, X moves first, turn must fit */
    int xs = 0, os = 0;
    for (int c = 0; c < COLS; c++) {
        int seenPiece = 0;
        for (int r = 0; r < ROWS; r++) {
            char ch = g->board[r][c];
            if (ch != ' ') seenPiece = 1;
            else if (seenPiece) return 0;           /* floating piece */
            if (ch == 'X') xs++;
            if (ch == 'O') os++;
        }
    }
    if (xs == os) { if (g->turn != 1) return 0; }
    else if (xs == os + 1) { if (g->turn != 2) return 0; }
    else return 0;
    if (isBoardFull(g->board)) return 0;
    if (g->mode == MODE_PVC && strcmp(g->players[1].fullName, "Computer") != 0) return 0;
    return 1;
}

int loadGameFromMenu(GameState *g) {
    if (indexCount() == 0) {
        printf("\nNo saved games found!\n");
        return 0;
    }

    printf("\n");
    printIndex();
    int id = readInt("Enter Game ID to load (0 to go back): ", 0, 999999);
    if (id == 0) return 0;

    if (isGameFinished(id)) {
        printf("Error: Game ID #%d has already finished and cannot be loaded.\n", id);
        return 0;
    }
    if (!indexContains(id)) {
        printf("Error: no saved game found with Game ID #%d.\n", id);
        return 0;
    }
    if (!readSaveFile(id, g)) {
        printf("Error: the save file of Game ID #%d is missing or corrupted.\n", id);
        return 0;
    }
    printf("Game #%d loaded successfully.\n", id);
    return 1;
}

void invalidateSave(int id) {
    char name[40];
    saveFileName(id, name, sizeof name);
    remove(name);
    removeFromIndex(id);
}
