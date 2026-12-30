#include "black_hole.h"

#include "light.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define HOLE_REACH 176 /* units from the center that the lens bends */
#define HOLE_R 31.0f
#define TURNS 512
#define RINGS 48

typedef struct {
	short sx; /* where the light of this pixel comes from, relative to it, in 16ths of a pixel */
	short sy;
	u16 turn; /* in 16ths of a step around the disc */
	u16 ring; /* in 256ths of a ring */
	u8 glow;  /* of the disc, before its texture */
	u8 dark;  /* 255 inside the shadow */
	u8 heat;
	u8 deep; /* how far the sky here sinks */
} Bend;

static struct {
	Bend* bend; /* side x side pixels around the center */
	u32* under; /* the picture before it is bent */
	int side;
	u8 disc[RINGS][TURNS];
	float open; /* 0 to 1 */
	float left; /* seconds until it closes */
	float spin; /* seconds since it opened */
} hole;

/* ---- What does not change ---- */

/* Streaks of gas, wound tighter near the hole. The noise closes after one turn. */
static void paint_disc(void)
{
	int x;
	int y;

	for (y = 0; y < RINGS; y++) {
		for (x = 0; x < TURNS; x++) {
			float a = (float) x * 2 * PI / TURNS;
			float r = (float) y;
			float n =
				noise2(9 + 4 * (float) cos(a + r * 0.05f), r * 0.55f + 30 + 4 * (float) sin(a + r * 0.05f), 21) * 0.6f +
				noise2(30 + 9 * (float) cos(a), r * 1.3f + 60 + 9 * (float) sin(a), 22) * 0.4f;

			hole.disc[y][x] = (u8) (int) (255 * clampf(0.3f + (n - 0.3f) * 1.5f, 0.12f, 1));
		}
	}
}

/* Where the light at dx, dy units from the center comes from, and what of the disc lies there. */
static void place(Bend* b, float dx, float dy)
{
	float d = (float) sqrt(dx * dx + dy * dy) + 0.001f;
	float edge = clampf((HOLE_REACH - d) / 60, 0, 1);
	/* A point lens: light at d started at d - E * E / d. */
	float from = d - 62 * 62 / d * smooth(edge);
	float lean = dy + dx * 0.16f; /* the disc is tilted a little */
	float v = lean / 0.13f;
	float flat = (float) sqrt(dx * dx + v * v);
	float glow = 0;
	float turn = 0;
	float ring = 0;
	float heat = 0;
	float dim;

	if (from < -d * 3) {
		from = -d * 3;
	}
	b->sx = (short) (int) (dx * (from / d - 1) * town.zoom * 16);
	b->sy = (short) (int) (dy * (from / d - 1) * town.zoom * 16);
	b->deep = (u8) (int) (255 * smooth(clampf((HOLE_REACH - 8 - d) / 120, 0, 1)));
	dim = clampf((HOLE_R - d) * town.zoom * 0.7f + 0.5f, 0, 1);
	b->dark = (u8) (int) (255 * dim);
	/* The far side of the disc appears as an arc over the shadow and a fainter one below. */
	if (d > HOLE_R * 1.02f && d < HOLE_R * 2.3f) {
		float k = (d / HOLE_R - 1.02f) / 1.28f;

		glow = (float) exp(-k * 3.6f) * (dy < 0 ? 1.0f : 0.6f) * clampf(k * 14, 0, 1);
		turn = (float) atan2(dy, dx);
		ring = k;
		heat = 1 - k;
	}
	/* The near side crosses in front. */
	if (flat > HOLE_R * 1.35f && flat < HOLE_R * 4.9f && (lean > 0 || d > HOLE_R)) {
		float k = (flat / HOLE_R - 1.35f) / 3.55f;
		float strong = (float) exp(-k * 2.3f) * clampf(k * 16, 0, 1) * clampf((1 - k) * 4, 0, 1);

		if (strong > glow * 0.8f) {
			glow = strong;
			turn = (float) atan2(v, dx);
			ring = k;
			heat = 1 - k;
			if (lean > 0) {
				b->dark = (u8) (int) (255 * dim * (1 - strong));
			}
		}
	}
	/* The side that turns toward us is brighter. */
	glow *= 1 - 0.55f * clampf(dx / (HOLE_R * 2.4f), -1, 1);
	b->glow = (u8) (int) (255 * clampf(glow * 1.15f, 0, 1));
	b->turn = (u16) ((int) ((turn + PI) / (2 * PI) * TURNS * 16) & (TURNS * 16 - 1));
	b->ring = (u16) (int) (clampf(ring, 0, 0.999f) * (RINGS - 1) * 256);
	b->heat = (u8) (int) (255 * clampf(heat, 0, 1));
}

/* The path of the light depends only on the place, so it is worked out once for each scale. */
static void bend_light(void)
{
	int side = (int) (2 * HOLE_REACH * town.zoom);
	int x;
	int y;

	if (hole.bend && hole.side == side) {
		return;
	}
	free(hole.bend);
	free(hole.under);
	hole.side = side;
	hole.bend = (Bend*) gfx_alloc((unsigned int) (side * side) * sizeof(Bend));
	hole.under = (u32*) gfx_alloc((unsigned int) (side * side) * sizeof(u32));
	paint_disc();
	for (y = 0; y < side; y++) {
		for (x = 0; x < side; x++) {
			float dx = ((float) x + 0.5f) / town.zoom - HOLE_REACH;
			float dy = ((float) y + 0.5f) / town.zoom - HOLE_REACH;

			place(hole.bend + y * side + x, dx, dy);
		}
	}
}

/* ---- Painting ---- */

/* The gas at a place on the disc, 0 to 255. Inner rings turn faster. */
static u32 disc_at(const Bend* p, int spin)
{
	int ring = p->ring >> 8;
	int part = p->ring & 255;
	int inner = p->turn + spin * (RINGS + 12 - ring) / RINGS;
	int outer = p->turn + spin * (RINGS + 11 - ring) / RINGS;
	const u8* a = hole.disc[ring];
	const u8* b = hole.disc[ring + 1];
	int i = inner >> 4;
	int k = inner & 15;
	int one = a[i & (TURNS - 1)] * (16 - k) + a[(i + 1) & (TURNS - 1)] * k;
	int two;

	i = outer >> 4;
	k = outer & 15;
	two = b[i & (TURNS - 1)] * (16 - k) + b[(i + 1) & (TURNS - 1)] * k;
	return (u32) (one * (256 - part) + two * part) >> 12;
}

/* The color between four pixels. The parts count in 16ths. */
static u32 between_four(const u32* p, int side, int px, int py)
{
	u32 a = (u32) ((16 - px) * (16 - py));
	u32 b = (u32) (px * (16 - py));
	u32 c = (u32) ((16 - px) * py);
	u32 d = (u32) (px * py);
	u32 rb = 0;
	u32 green;
	int shift;

	for (shift = 0; shift <= 16; shift += 16) {
		rb |= (((p[0] >> shift & 255) * a + (p[1] >> shift & 255) * b + (p[side] >> shift & 255) * c +
				(p[side + 1] >> shift & 255) * d) >>
			   8)
			  << shift;
	}
	green = (p[0] >> 8 & 255) * a + (p[1] >> 8 & 255) * b + (p[side] >> 8 & 255) * c + (p[side + 1] >> 8 & 255) * d;
	return 0xff000000u | rb | (green & 0xff00);
}

/* Dark and middle tones sink and highlights stay, so moon and disc shine against the sky. */
static u32 sunk(u32 c, u32 depth)
{
	u32 red = c >> 16 & 255;
	u32 green = c >> 8 & 255;
	u32 blue = c & 255;
	u32 most = red > green ? red : green;
	u32 keep;

	most = most > blue ? most : blue;
	keep = 256 - (depth * (255 - most) >> 8);
	keep = keep * keep >> 8;
	return 0xff000000u | (red * keep >> 8) << 16 | (green * keep >> 8) << 8 | blue * keep >> 8;
}

/* Adds the glow of the gas: red where it is cool, yellow and white where it is hot. */
static u32 heated(u32 c, u32 glow, u32 heat)
{
	u32 red = (c >> 16 & 255) + glow * 400 / 256;
	u32 green = (c >> 8 & 255) + glow * (122 + heat * 210 / 256) / 256;
	u32 blue = (c & 255) + glow * (30 + heat * heat / 270) / 256;

	return PACK_RGB(red > 255 ? 255 : red, green > 255 ? 255 : green, blue > 255 ? 255 : blue);
}

void hole_bend(Gfx* g)
{
	float cx = town.lamp_x;
	float cy = town.lamp_y;
	int left;
	int top;
	int x;
	int y;
	int w = g->im->w;
	int h = (int) (WATER_Y * town.zoom);
	int pull;
	int spin;
	float power = smooth(clampf(hole.open, 0, 1));
	Box b;

	if (hole.open <= 0.001f) {
		return;
	}
	bend_light();
	left = (int) (cx * town.zoom) - hole.side / 2;
	top = (int) (cy * town.zoom) - hole.side / 2;
	b = box_cut(box_make(left, top, left + hole.side, top + hole.side), box_cut(g->clip, box_make(0, 0, w, h)));
	if (box_empty(&b)) {
		return;
	}
	light_glow(g, cx, cy, 170, HEX(0xff8a3a), 0.1f * power);
	for (y = b.y0; y < b.y1; y++) {
		memcpy(
			hole.under + (y - top) * hole.side + b.x0 - left,
			g->im->px + y * w + b.x0,
			(size_t) (b.x1 - b.x0) * sizeof(u32)
		);
	}
	pull = (int) (power * 256);
	/* The gas winds up from the moment the hole opens. */
	spin = (int) (hole.spin * 95 * 16);
	for (y = b.y0; y < b.y1; y++) {
		u32* o = g->im->px + y * w;
		const Bend* m = hole.bend + (y - top) * hole.side - left;

		for (x = b.x0; x < b.x1; x++) {
			const Bend* p = m + x;
			int sx = (x << 4) + p->sx * pull / 256;
			int sy = (y << 4) + p->sy * pull / 256;
			u32 c;

			sx = sx < b.x0 << 4 ? b.x0 << 4 : sx >= (b.x1 - 1) << 4 ? ((b.x1 - 1) << 4) - 1 : sx;
			sy = sy < b.y0 << 4 ? b.y0 << 4 : sy >= (b.y1 - 1) << 4 ? ((b.y1 - 1) << 4) - 1 : sy;
			c = between_four(
				hole.under + ((sy >> 4) - top) * hole.side + (sx >> 4) - left,
				hole.side,
				sx & 15,
				sy & 15
			);
			if (p->deep) {
				c = sunk(c, (u32) (p->deep * pull >> 8));
			}
			if (p->dark) {
				c = color_mix(c, HEX(0x000000), (float) p->dark / 255 * power);
			}
			if (p->glow) {
				c = heated(c, (p->glow * disc_at(p, spin) >> 8) * (u32) pull >> 8, p->heat);
			}
			o[x] = c;
		}
	}
}

void hole_summon(void)
{
	if (hole.left <= 0) {
		hole.left = 13;
		hole.spin = 0;
	}
}

float hole_pull(void)
{
	return hole.open;
}

int hole_step(float step)
{
	int was = hole.left > 0;

	hole.spin += step;
	if (was) {
		hole.left -= step;
	}
	hole.open = clampf(hole.open + (hole.left > 0 ? step * 0.55f : -step * 1.1f), 0, 1);
	return was && hole.left <= 0;
}

void hole_free(void)
{
	free(hole.bend);
	free(hole.under);
	hole.bend = 0;
	hole.under = 0;
}
