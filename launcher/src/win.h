/* What the Windows modules share. Text inside the launcher is UTF-8, text for Windows has the system's code page. */
#ifndef LAUNCHER_WIN_H
#define LAUNCHER_WIN_H

#define WIN32_LEAN_AND_MEAN
#include "ui.h"

/* The other headers of Windows need theirs first. */
/* clang-format off */
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
/* clang-format on */

/* Both return `out`, cut to `size` bytes. */
char* to_utf8(char* out, int size, const char* in, unsigned int page);
char* from_utf8(char* out, int size, const char* in, unsigned int page);
/* Writes folder\name for Windows. Returns 0 if it does not fit. */
int path_join(char* out, const char* folder, const char* name);
int is_folder(const char* path);
int is_file(const char* path);

/* games.c */

/* Fills `game` if `folder` (for Windows) holds a Gold Edition. */
int game_look(const char* folder, Game* game);
/* Looks in the usual places and in `extra`, a list of folders that each end in 0 and that ends in another 0. */
int game_find(Game* found, int most, const char* extra);

/* config.c */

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

/* patch.c */

/* Starts the active game with the active fixes in its memory. Returns -1, or the StringId of what went wrong. */
int game_start(HANDLE* process, DWORD* id);
/* Whether a game holds the mutex that keeps it from starting twice. */
int game_running(void);

#endif
