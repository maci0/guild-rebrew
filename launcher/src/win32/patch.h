/* Starts a game with the fixes in its memory. */
#ifndef LAUNCHER_PATCH_H
#define LAUNCHER_PATCH_H

#include "win.h"

/* Starts the active game with the active fixes in its memory. Returns -1, or the StringId of what went wrong. */
int game_start(HANDLE* process, DWORD* id);

#endif
