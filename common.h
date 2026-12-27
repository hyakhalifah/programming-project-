#ifndef COMMON_H
#define COMMON_H

/* ---- DRAFT shared header: the whole team must agree on this on Day 1 ---- */

#define ROWS 6
#define COLS 7
#define MAX_NAME 30
#define MAX_FULL_NAME 100

/* Console colors (ANSI) */
#define COLOR_RED    "\033[31m"
#define COLOR_BLUE   "\033[34m"
#define COLOR_WHITE  "\033[37m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_CYAN   "\033[36m"
#define COLOR_RESET  "\033[0m"

typedef enum { MODE_PVP = 1, MODE_PVC = 2 } GameMode;

typedef struct {
    char first[MAX_NAME];
    char middle[MAX_NAME];
    char last[MAX_NAME];
    char fullName[MAX_FULL_NAME];   /* e.g. "Ahmed M. Hassan" */
    int  age;
} Player;

typedef struct {
    int      gameID;
    GameMode mode;
    char     board[ROWS][COLS];     /* ' ' = empty, 'X' = P1, 'O' = P2 */
    int      turn;                  /* 1 or 2 */
    int      score1;
    int      score2;
    Player   players[2];            /* players[0] = P1, players[1] = P2 */
    char     startTime[32];         /* "YYYY-MM-DD HH:MM:SS" */
} GameState;

#endif
