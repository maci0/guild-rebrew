/* The town on the river behind the charter. It keeps the real time of day and season. */
#ifndef LAUNCHER_SCENE_H
#define LAUNCHER_SCENE_H

#include "arms.h"

#define SCENE_W 1200
#define SCENE_H 720
#define WATER_Y 566

enum {
	SPRING,
	SUMMER,
	AUTUMN,
	WINTER
};
enum {
	ON_NOTHING,
	ON_LIGHT,
	ON_CLOUD,
	ON_CHURCH,
	ON_WATER
};

/* Paints everything that stands still. `hour` runs from 0 to 24. */
void scene_paint(float zoom, float hour, int season);
/* A picture that hangs in the sky, before the light of the sun and behind the clouds. It must stay valid. */
void scene_title(const Image* title, float x, float y);
#define SCENE_MARGIN 14
/* Moves the town on. The layers shift against each other as `mouse` moves. */
void scene_step(float step, const Point* mouse);
/* Draws the part of the town inside the clip. The image must keep its content from frame to frame. */
void scene_live(Gfx* g, const Arms* arms);
/* How dark the sky behind the title is, 0 to 1. */
float scene_night(float hour, int season);
/* What lies under a point of the window. */
int scene_at(float x, float y);
/* Lets the town answer to a click. */
void scene_click(float x, float y);
/* Fireworks in the colors of the arms, for some seconds. */
void scene_celebrate(const Arms* arms, float seconds);
/* Hands of the tower clock follow this time, which may differ from the hour of the light. */
void scene_clock(int hour, int minute);
/* Doves leave the church and its bells ring. */
void scene_bells(void);
/* How little daylight falls on the charter, and how much light the sky throws on it, 0 to 1. */
float scene_gloom(void);
float scene_flash(void);
void scene_free(void);

#endif
