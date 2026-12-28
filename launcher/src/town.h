/* Shared by the parts of the scene: the painted town, what lives in it, and effects. */
#ifndef LAUNCHER_TOWN_H
#define LAUNCHER_TOWN_H

#include "scene.h"

#define PI 3.14159265f
#define INK HEX(0x24160f)
#define TIMBER HEX(0x553726)
#define STONE HEX(0xbcae93)
#define SLATE HEX(0x5a6374)
#define SNOW HEX(0xf2f5f8)

/* Layers reach this far beyond the window on both sides, so they can shift against each other. */
#define MARGIN SCENE_MARGIN
#define CLOUDS 7
#define STORMS 4
#define LANTERNS 5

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
	Image im;
	float x;
	float y;
	float w;
	float speed;
} Cloud;

typedef struct {
	Hour now;
	int season;
	float zoom;
	float lamp_x; /* sun or moon */
	float lamp_y;
	int moon;
	Image layer[LAYERS];
	float off[LAYERS]; /* how far the mouse shifts each layer, in units */
	int painting;      /* the layer under the brush */
	Cloud cloud[CLOUDS];
	Cloud storm[STORMS];
	Lamp lamp[340];
	int lamps;
	Point smoke[8];
	int smoke_layer[8];
	int smokes;
	Point lantern[LANTERNS];
	Point flag;
	Point clock;
	Point mill;
	Point bell[2];
	int clock_hour;
	int clock_minute;
	float seconds;
	float rain; /* 0 to 1 */
	float ring; /* seconds that the bells still swing */
	const Image* title;
	Point title_at;
	float dim; /* how dark the town is during the fireworks, 0 to 1 */
} Town;

extern Town sc;

void town_paint(float hour);
int image_fit(Image* im, int w, int h);
/* A material in the present light, seen from a distance of 0 (near) to 1. */
u32 lit(u32 base, float far_, float shade);
u32 ink(float far_);
void beam(Gfx* g, float x0, float y0, float x1, float y1, float w, u32 color);
void merlons(Gfx* g, float x, float y, float w, float size, float far_, u32 color);
void barrel(Gfx* g, float x, float y, float s);
/* Whether any of this rectangle, in units, can show. */
int seen(const Gfx* g, float x, float y, float w, float h);

#endif
