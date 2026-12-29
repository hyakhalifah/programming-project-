#ifndef SAVELOAD_H
#define SAVELOAD_H

#include "common.h"

#define SAVE_INDEX_FILE "saved_games.txt"  

int  saveGame(GameState *g);

int  loadGameFromMenu(GameState *g);

void invalidateSave(int id);

#endif
