#ifndef SAVELOAD_H
#define SAVELOAD_H

#include "common.h"

#define SAVE_INDEX_FILE "saved_games.txt"   /* list of Game IDs that have a save file */

/* Saves the match to game_<id>.txt (overwrites the old save of the same
   game). Refuses to save an empty board. Returns 1 on success. */
int  saveGame(GameState *g);

/* Main Menu "Load Saved Game": checks that saves exist, asks for the Game
   ID, restores the match into g. Returns 1 if a game was loaded. */
int  loadGameFromMenu(GameState *g);

/* Deletes game_<id>.txt so a finished match can never be loaded again. */
void invalidateSave(int id);

#endif
