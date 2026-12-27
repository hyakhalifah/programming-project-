#ifndef GAME_H
#define GAME_H

#include "common.h"

/* Runs one match until the board is full (or the player quits).
   g must already hold a new or loaded game. */
void playGame(GameState *g);

#endif
