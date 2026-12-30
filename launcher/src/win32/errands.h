/* What the launcher does for the player: finds and starts games, saves and copies. */
#ifndef LAUNCHER_ERRANDS_H
#define LAUNCHER_ERRANDS_H

#include "win.h"

/* Sent to the window when the search has ended. */
#define WM_FOUND (WM_APP + 1)

/* The window that owns the dialogs and gets WM_FOUND. */
void errands_open(HWND window);

/* Looks for games in another thread. */
void games_search(void);
void games_found(LPARAM found);
/* Asks for a folder and adds the game in it. */
void game_add(void);
void game_forget(int i);
void game_open_folder(int i);
void game_play(void);
/* Steps aside once the game has a window, and comes back when it ends. */
void game_watch(void);

/* Changes reach the disk a moment after the last one. */
void settings_changed(void);
void settings_save_due(void);
/* Saves everything before the launcher ends. */
void settings_close(void);

/* The five letters and digits of the seal fit the system code page. */
int code_copy(void);

#endif
