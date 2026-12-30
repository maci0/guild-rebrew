/* Finds the installed games. */
#ifndef LAUNCHER_GAMES_H
#define LAUNCHER_GAMES_H

#include "win.h"

/* Fills `game` if `folder` (for Windows) holds a Gold Edition. */
int game_look(const char* folder, Game* game);
/* Looks in the usual places and in `extra`, a list of folders that each end in 0 and that ends in another 0. */
int game_find(Game* found, int most, const char* extra);

#endif
