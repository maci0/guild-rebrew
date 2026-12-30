/* Shared by the parts of the scene: the painted town, what lives in it, and effects. */
#ifndef LAUNCHER_TOWN_H
#define LAUNCHER_TOWN_H

#include "art.h"
#include "scene.h"

#define PI 3.14159265f
#define INK HEX(0x24160f)
#define TIMBER HEX(0x553726)
#define STONE HEX(0xbcae93)
#define SLATE HEX(0x5a6374)
#define SNOW HEX(0xf2f5f8)

/* Layers reach this far beyond the window on both sides, so they can shift against each other. */
#define MARGIN SCENE_MARGIN
#define LANTERNS 8
#define SMOKES 14
#define PIER_X 1124.0f
#define SHIP_X 812.0f

enum {
	LAYER_SKY,
	LAYER_HILLS,
	LAYER_BACK,
	LAYER_FRONT,
	LAYERS
};

typedef struct {
	float hour;
	u32 sky[4]; /* zenith to horizon */
	u32 haze;   /* what distance fades into */
	u32 light;  /* multiplies every material */
	float night;
} Hour;

typedef struct {
	float x;
	float y;
	float w;
	float h;
	float phase;
	u32 color;
	int layer;
} Lamp;

typedef struct {
	int first, end;
	float top, bottom;
} LampRange;

typedef struct {
	Hour now;
	int season;
	float zoom;
	float lamp_x; /* sun or moon */
	float lamp_y;
	int moon;
	Image sky;
	Image picture[ART_PICTURES]; /* lit for the present hour */
	float hour;
	float flash[3]; /* light of lightning and fireworks */
	int moving;     /* 0 for people who asked for a still picture */
	int painted_minute;
	float off[LAYERS]; /* how far the mouse shifts each layer, in units */
	Lamp lamp[400];
	LampRange windows[LAYERS];
	int lamps;
	Point smoke[SMOKES];
	int smoke_layer[SMOKES];
	int smokes;
	Point lantern[LANTERNS];
	Point flag;
	Point clock;
	Point mill;
	Point bell[4];
	int clock_hour;
	int clock_minute;
	float seconds;
	float rain; /* 0 to 1 */
	float ring; /* seconds that the bells still swing */
	const Image* title;
	Point title_at;
	float ink;     /* how light the letters on the sky are, 0 to 1 */
	float dim;     /* how dark the town is during the fireworks, 0 to 1 */
	float curtain; /* how far the sun and the clouds have made room for them, 0 to 1 */
} Town;

extern Town town;

/* Unpacks what the zoom and the season need. Returns 0 if pictures are missing. */
int town_fit(void);
/* Brings up to `most` slices of the picture into the present light, or all of them after a jump. */
void town_light(int most);
void town_free(void);
int image_fit(Image* im, int w, int h);
/* A material in the present light, seen from a distance of 0 (near) to 1. */
u32 lit(u32 base, float distance, float shade);
u32 ink(float distance);
/* The light on painted cloth. Night leaves it a little more than the walls get. */
u32 cloth_light(void);
void beam(Gfx* g, float x0, float y0, float x1, float y1, float w, u32 color);
void merlons(Gfx* g, float x, float y, float w, float size, float distance, u32 color);
void barrel(Gfx* g, float x, float y, float s);
/* Whether any of this rectangle, in units, can show. */
int seen(const Gfx* g, float x, float y, float w, float h);

#endif
