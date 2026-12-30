/* The town on the river behind the charter. It keeps the real time of day and season. */
#ifndef LAUNCHER_SCENE_H
#define LAUNCHER_SCENE_H

#include "arms.h"

#define SCENE_W 1200
#define SCENE_H 720
#define WATER_Y 566
/* Even the deepest ripple samples less than 206 units above the quay. */
#define REFLECTION_TOP 360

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
	ON_WATER,
	ON_SWAN,
	ON_DUCK,
	ON_HERON,
	ON_BOAT,
	ON_MILL,
	ON_CRANE,
	ON_BANNER,
	ON_SHIP,
	ON_CASTLE,
	ON_CLOCK,
	ON_CAT,
	ON_CHIMNEY,
	ON_GATE,
	ON_REEDS,
	ON_COMET,
	ON_DRAGON,
	ON_WINDOW,
	ON_FISH
};

/* Paints everything that stands still. `hour` runs from 0 to 24. */
void scene_paint(float zoom, float hour, int season);
/* A picture that hangs in the sky, before the light of the sun and behind the clouds: `title[0]` in dark ink for a
 * bright sky and `title[1]` in light ink. Both must stay valid. */
void scene_title(const Image* title, float x, float y);
/* How light the ink on the sky must be, 0 to 1. */
float scene_ink(void);
#define SCENE_CARD_W 216
#define SCENE_CARD_H 84
/* A corner of the town for a card: lit as at this solar hour, or `flat` in the bare colors of 2002. */
const Image* scene_card(int flat, float hour);
#define SCENE_MARGIN 14
/* Moves the town on. The layers shift against each other as `mouse` moves. */
void scene_step(float step, const Point* mouse);
/* The first land jobs draw into the stage while the previous window image is still intact. */
extern void (*scene_first_pass)(Job job, void* data, int count);
/* Draw the clip and an optional disjoint side clip. Set first for the first call each frame.
 * Keep the image between frames. Both clips must fit the image.
 * On later calls, prior can finish the previous clip on a separate image
 * while drawing starts here. It completes before the first finish callback.
 * An optional finish callback consumes disjoint finished rectangles in parallel before scene_live returns. */
typedef void (*SceneFinish)(void* data, Box rows);
void scene_live(
	Gfx* g,
	const Box* side,
	const Arms* arms,
	int first,
	void (*prior)(void*),
	SceneFinish finish,
	void* data
);
/* What lies under a point of the window. */
int scene_at(float x, float y);
/* Lets the town answer to a click. */
void scene_click(int what, float x, float y, const Arms* arms);
/* Fireworks in the colors of the arms, for some seconds. */
void scene_celebrate(const Arms* arms, float seconds);
/* Hands of the tower clock follow this time, which may differ from the hour of the light. */
void scene_clock(int hour, int minute);
/* Doves leave the church and its bells ring. */
void scene_bells(void);
/* How little daylight falls on the charter, and how much light the sky throws on it, 0 to 1. */
float scene_gloom(void);
float scene_flash(void);
/* Draw the visible town into `stage` and the descent from `down` units above it into `frame`. */
int scene_fall_open(void);
void scene_fall(Image* frame, Image* stage, const Arms* arms, float down);
void scene_fall_close(void);
#define FALL_H 520.0f
/* Opens the black hole in place of the moon. */
void scene_hole(void);
/* Whether fireworks, lightning or the hole are at work. */
int scene_lively(void);
/* Whether the last step closed it. */
int scene_hole_closed(void);
/* Sets the volume of all that goes on by itself. */
void scene_sound(float volume);
void scene_free(void);

#endif
