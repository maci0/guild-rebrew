/* Where the window goes on the desktop, and how large it is. */
#ifndef LAUNCHER_DESKTOP_H
#define LAUNCHER_DESKTOP_H

#include "win.h"

/* As large as the letters of the desktop ask for, larger on a wide screen, and never larger than the screen. */
float desktop_zoom(HWND window);
/* Moves the window to the middle of its screen. */
void desktop_center(HWND window, int w, int h);

#endif
