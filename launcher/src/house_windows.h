/* Candles in the windows of the town. */
#ifndef LAUNCHER_HOUSE_WINDOWS_H
#define LAUNCHER_HOUSE_WINDOWS_H

#include "town.h"

/* The windows of one layer. */
void windows_draw(Gfx* g, int layer);
int window_at(float x, float y);
/* A wave of candles runs down the street from this point. */
void windows_knock(float x, float y);
void windows_step(float step);

#endif
