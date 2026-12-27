#ifndef PLAYER_H
#define PLAYER_H

#include "common.h"

/* Asks for first, middle, last name and age, validates everything and
   fills p (including fullName like "Ahmed M. Hassan"). */
void registerPlayer(Player *p, int number);

/* Sets p as the computer player (fullName = "Computer"). */
void setupComputerPlayer(Player *p);

/* 1 if p is the computer (Person 5: don't create a profile for it). */
int  isComputerPlayer(const Player *p);

/* Returns a random Game ID (1001..) that is not used by any save file or
   by match_history.txt. Returns -1 if none could be found. */
int  generateGameID(void);

/* Chooses the computer's column (0-based) at random and checks that the
   column is not full. Sets *row to the row where the piece will land.
   Returns -1 if the board is full. Person 1's dropPiece() does the drop. */
int  chooseComputerMove(char board[ROWS][COLS], int *row);

#endif
