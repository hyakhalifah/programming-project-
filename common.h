#ifndef COMMON_H
#define COMMON_H


#define ROWS 6
#define COLS 7
#define MAX_NAME 30
#define MAX_FULL_NAME 100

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
    char fullName[MAX_FULL_NAME];   
    int  age;
} Player;

typedef struct {
    int      gameID;
    GameMode mode;
    char     board[ROWS][COLS];    
    int      turn;                 
    int      score1;
    int      score2;
    Player   players[2];            
    char     startTime[32];        
} GameState;

#endif
