/* The picture of the window and its way to the screen. */
#ifndef LAUNCHER_DISPLAY_H
#define LAUNCHER_DISPLAY_H

#include "win.h"

/* Makes a picture of this size for the window. Returns 0 without memory. */
int display_new(HWND window, int w, int h);
/* Draws the next frame of the interface. Show it at once, or later while the workers draw the one after it. */
void display_draw(void);
void display_show(void);
void display_later(void);
/* Shows a picture that waits for it. */
void display_present(void);
/* Answers WM_PAINT. */
void display_repaint(void);

/* For the benchmark. */
typedef struct {
	int shown;
	double ticks; /* of the performance counter */
} Blits;

void display_measure(void);
/* What has been shown since the last call. */
Blits display_measured(void);
const Image* display_frame(void);

#endif
