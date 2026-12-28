#ifndef MENU_H
#define MENU_H

#include "common.h"

void clearScreen(void);
void printWelcomeBanner(void);
void printMainMenu(void);

int  getMainMenuChoice(void);

void showHowToPlay(void);

int  setupNewGame(GameState *g, GameMode mode);

#endif
