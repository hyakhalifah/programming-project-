#ifndef MENU_H
#define MENU_H

#include "common.h"

void clearScreen(void);
void printWelcomeBanner(void);
void printMainMenu(void);

/* Shows the menu and returns a valid choice 1..6. */
int  getMainMenuChoice(void);

void showHowToPlay(void);

/* Registers the player(s), assigns a Game ID, empties the board, sets
   turn = 1 and scores = 0. Returns 1 on success, 0 on failure. */
int  setupNewGame(GameState *g, GameMode mode);

#endif
