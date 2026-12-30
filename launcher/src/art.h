/* The rendered pictures: surface colors and one picture for each light, put together for any hour and season. */
#ifndef LAUNCHER_ART_H
#define LAUNCHER_ART_H

#include "gfx.h"

enum {
	ART_SKY,
	ART_DAWN,
	ART_MORNING,
	ART_AFTERNOON,
	ART_DUSK,
	ART_BEHIND,
	ART_LIGHTS
};
/* The order of PICTURES in tools/make_town.py. */
enum {
	ART_HILLS,
	ART_BACK,
	ART_FRONT,
	ART_SHIP,
	ART_BANK,
	ART_SAILS,
	ART_PIER,
	ART_CLOUD,
	ART_STORM = ART_CLOUD + 5,
	ART_LOAD = ART_STORM + 2,
	ART_SUN,
	ART_MOON,
	ART_PICTURES
};

#define ART_SETS 6
#define ART_CELL 16.0f /* units between two values of the shade */
#define ART_CELLS_X 80
#define ART_CELLS_Y 48

/* Linear colors, 1 is white paper in full light. */
typedef struct {
	float light[ART_LIGHTS][3];
	float lamps;
	float haze[3];
	float grey; /* how much of the colors is lost, except by lamps: the eye sees none in the dark */
	int flat;   /* without lamps and air */
	float mist; /* how thick the air is, 1 on a clear day */
} ArtLight;

/* Left and top in units, from the place where the picture stands. Width and height in pixels. */
typedef struct {
	float x;
	float y;
	int w;
	int h;
} ArtFrame;

/* `data` must stay valid. Returns 0 if it is not a set of pictures. */
int art_open(const u8* data, u32 size);
/* Unpacks one picture for this size and season. Returns 0 if it is damaged or missing. */
int art_fit(int picture, float zoom, int season);
const ArtFrame* art_frame(int picture);
/* Prepares a set of lights and returns whether it changed. Call it between draws. */
int art_light(int set, const ArtLight* light);
/* How much of the sun arrives at each cell of the window, ART_CELLS_X in a row. 0 for a clear sky. */
void art_shade(const u8* cells);
/* Lights rows of a frame-sized image. Different rows may be lit concurrently.
 * Set shade_only when the previous pixels are intact and only cloud shadows have changed. */
void art_rows(Image* to, int picture, int set, int y0, int y1, int shade_only);
/* True when one lit layer hides everything behind this clip. */
int art_covers(const Image* from, int picture, int x, const Box* clip);
/* Draws the lit image of a town layer with its horizontal parallax shift. */
void art_blend_layer(Image* to, const Image* from, int picture, int x, const Box* clip);
/* Lights the part of a picture whose corner is at `left`, `top` in pixels, without the shade. */
void art_part(Image* to, int picture, int set, int left, int top);
void art_free(void);

#endif
