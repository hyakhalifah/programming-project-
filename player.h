#ifndef PLAYER_H
#define PLAYER_H

#include "common.h"


void registerPlayer(Player *p, int number);

void setupComputerPlayer(Player *p);

int  isComputerPlayer(const Player *p);

int  generateGameID(void);

int  chooseComputerMove(char board[ROWS][COLS], int *row);

#endif
