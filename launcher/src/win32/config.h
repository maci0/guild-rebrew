/* The settings of the launcher, and game.ini of the active game. */
#ifndef LAUNCHER_CONFIG_H
#define LAUNCHER_CONFIG_H

#include "win.h"

void config_load(void);
void config_save(void);
/* The folders the player added, in the form that game_find takes. */
const char* config_folders(void);
void config_add(const char* folder);
void config_forget(const char* folder);
/* Picks the game for each language: the last choice if it is still there, else the best one. */
void config_choose(void);
/* ui.set and ui.field from and to the game.ini of the active game. */
void config_read_game(void);
int config_write_game(void);
/* Replaces folders in game.ini that do not exist. Keeps a copy of the first game.ini. */
int config_repair(const Game* game);
int config_broken(const char* folder);

#endif
