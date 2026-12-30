#include "sky.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define CELL 2 /* units between two threads of the veil */
#define WIDE 1232
#define COLS (WIDE / CELL + 2)
#define ROWS (SKY_TALL / CELL + 2)
#define NEAR 4096
#define STARS 420

typedef struct {
	float x;
	float y;
	float r;
	float bright;
	int tint;
} Star;

static struct {
	u8* veil;
	u8* edge; /* where the veil is lit from below */
	u8* band; /* the milky way */
	Star star[STARS];
	float zoom;
	Sky now;
	int round[NEAR]; /* glow by the square of the distance */
	int along[NEAR]; /* and by the distance along the horizon */
} sky;

/* Ridges of noise, drawn out along the wind. */
static float wisp(float x, float y, int seed)
{
	float sum = 0;
	float power = 0.5f;
	int i;

	for (i = 0; i < 5; i++) {
		float v = noise2(x, y, seed + i);

		sum += power * (1 - (float) fabs(2 * v - 1));
		x = x * 2.03f + 7.1f;
		y = y * 2.03f + 3.7f;
		power *= 0.5f;
	}
	return sum;
}

/* How thick the clouds are at a place in units, 0 to 1. */
static float veil_at(float ux, float uy)
{
	/* The wind blows up to the right and curls the ends. */
	float bend = 60 * noise2(ux / 330, uy / 190, 5);
	float along = ux + uy * 0.55f;
	float across = uy - ux * 0.16f + bend;
	float patch = noise2(along / 430, across / 150, 9) * 0.62f + noise2(along / 190, across / 70, 10) * 0.38f;
	/* Most of the show is right of the charter. */
	float show = (float) exp(-(ux - 950) * (ux - 950) / 84000 - (uy - 230) * (uy - 230) / 17000);
	float v = wisp(along / 210, across / 27, 20) * clampf((patch - 0.42f + 0.15f * show) * 3.4f, 0, 1);
	float low = clampf((uy - 300) / 160, 0, 1);

	/* Near the horizon the clouds lie in long flat bars. */
	v = clampf((v - 0.36f) * 1.9f, 0, 1) * (1 - low) +
		low * clampf((wisp(ux / 330 + 40, uy / 13, 40) - 0.52f) * 2.6f, 0, 1) * 0.8f;
	/* The corner with the buttons stays clear, or they would be hard to read. */
	v *= 1 - 0.94f * smooth(clampf((ux - 975) / 60, 0, 1)) * smooth(clampf((84 - uy) / 34, 0, 1));
	return smooth(v);
}

/* The milky way, 0 to 1. */
static float band_at(float ux, float uy)
{
	float d = (ux - 1144 + uy * 0.86f) / 92;
	float a = 0;

	if (d > -1.6f && d < 1.6f) {
		a = (float) exp(-d * d * 2.2f) * (0.35f + 1.0f * noise2(ux / 34, uy / 30, 61) * noise2(ux / 11, uy / 12, 62) +
										  0.25f * noise2(ux / 4, uy / 4, 64));
		a *= clampf(1.2f - uy / 400, 0, 1);
		/* A dark rift runs along the middle. */
		a *= 1 - 0.75f * (float) exp(-(d - 0.12f) * (d - 0.12f) * 34) * smooth(noise2(ux / 20, uy / 16, 63) * 1.3f);
	}
	return clampf(a, 0, 1);
}

static void weave(void)
{
	int x;
	int y;

	for (y = 0; y < ROWS; y++) {
		for (x = 0; x < COLS; x++) {
			float ux = (float) (x * CELL);
			float uy = (float) (y * CELL);

			sky.veil[y * COLS + x] = (u8) (255 * veil_at(ux, uy));
			sky.band[y * COLS + x] = (u8) (255 * band_at(ux, uy));
		}
	}
	for (y = 0; y < ROWS; y++) {
		for (x = 0; x < COLS; x++) {
			int below = sky.veil[(y + 3 < ROWS ? y + 3 : ROWS - 1) * COLS + x];
			int here = sky.veil[y * COLS + x];

			sky.edge[y * COLS + x] = (u8) clampf((float) (128 + (here - below)), 0, 255);
		}
	}
}

static void scatter_stars(void)
{
	u32 state = 77;
	int i;

	for (i = 0; i < STARS; i++) {
		Star* s = sky.star + i;
		float y2 = rnd_float(&state, 0, 1);
		float size = rnd_float(&state, 0, 1);

		s->x = rnd_float(&state, 0, WIDE);
		s->y = y2 * y2 * 440;
		/* Many faint ones, few bright ones. */
		s->r = 0.36f + 0.95f * size * size * size;
		s->bright = 0.25f + 0.75f * size * size;
		s->tint = (int) (rnd(&state) % 5);
	}
}

static void spread_glow(void)
{
	int i;

	for (i = 0; i < NEAR; i++) {
		float d = (float) sqrt((float) i * 64); /* units */

		sky.round[i] = (int) (256 * (0.62f * (float) exp(-d / 58) + 0.38f * (float) exp(-d / 190)));
		d = (float) i * 0.5f;
		sky.along[i] = (int) (256 * (float) exp(-d / 330));
	}
}

void sky_open(void)
{
	if (sky.veil) {
		return;
	}
	sky.veil = (u8*) gfx_alloc(COLS * ROWS);
	sky.edge = (u8*) gfx_alloc(COLS * ROWS);
	sky.band = (u8*) gfx_alloc(COLS * ROWS);
	weave();
	scatter_stars();
	spread_glow();
}

int sky_light(const Sky* now, float zoom)
{
	int changed = sky.zoom != zoom || memcmp(&sky.now, now, sizeof(*now)) != 0;

	sky.now = *now;
	sky.zoom = zoom;
	return changed;
}

static int sample(const u8* map, int cx, int cy, int fx, int fy)
{
	const u8* p = map + cy * COLS + cx;

	return ((p[0] * (256 - fx) + p[1] * fx) * (256 - fy) + (p[COLS] * (256 - fx) + p[COLS + 1] * fx) * fy) >> 16;
}

/* A star is a soft dot, so rows can be painted apart from each other. */
static void stars(Image* to, int y0, int y1)
{
	static const u8 tints[5][3] = {{255, 243, 214}, {214, 226, 255}, {255, 255, 255}, {255, 216, 170}, {190, 208, 255}};
	int i;

	for (i = 0; i < STARS; i++) {
		const Star* s = sky.star + i;
		float cx = s->x * sky.zoom;
		float cy = s->y * sky.zoom;
		float r = s->r * sky.zoom + 0.6f;
		int x;
		int y;

		for (y = (int) (cy - r); y <= (int) (cy + r) + 1; y++) {
			if (y < y0 || y >= y1) {
				continue;
			}
			for (x = (int) (cx - r); x <= (int) (cx + r) + 1; x++) {
				float d = (float) sqrt(((float) x - cx) * ((float) x - cx) + ((float) y - cy) * ((float) y - cy)) / r;
				int power;
				u32 c;
				u32 out = 0xff000000u;
				int k;

				if (d >= 1 || x < 0 || x >= to->w) {
					continue;
				}
				power = (int) (256 * (1 - d * d) * sky.now.stars * s->bright * (1 - s->y / 520));
				c = to->px[y * to->w + x];
				for (k = 0; k < 3; k++) {
					int v = (int) (c >> (16 - 8 * k) & 255);

					v += (tints[s->tint][k] - v) * power >> 8;
					out |= (u32) v << (16 - 8 * k);
				}
				to->px[y * to->w + x] = out;
			}
		}
	}
}

/* The row setup stays in here: arrays filled by another function make every pixel slower with VC6. */
void sky_rows(Image* to, int y0, int y1)
{
	static const float at[4] = {0, 190, 380, 540};
	const Sky* s = &sky.now;
	int step = (int) (65536 / (sky.zoom * CELL));
	int glow[3];
	int flash[3];
	int keep = (int) (256 * (1 - s->dim));
	int milky = (int) (256 * s->stars * 0.42f);
	int thick = (int) (256 * s->veil);
	int k;
	int x;
	int y;

	if (!sky.veil) {
		return;
	}
	for (k = 0; k < 3; k++) {
		glow[k] = (int) (s->glow[k] * 256);
		flash[k] = (int) (s->flash[k] * 255);
	}
	y1 = y1 < to->h ? y1 : to->h;
	for (y = y0; y < y1; y++) {
		u32* o = to->px + y * to->w;
		float uy = (float) y / sky.zoom;
		int stop = uy < at[1] ? 0 : uy < at[2] ? 1 : 2;
		float t = clampf((uy - at[stop]) / (at[stop + 1] - at[stop]), 0, 1);
		u32 a = s->stops[stop];
		u32 b = s->stops[stop + 1];
		float dy = uy - s->y;
		int cy = (int) (uy / CELL * 256);
		int cell_y = cy >> 8;
		int frac_y = cy & 255;
		/* The glow hugs the horizon, whatever the height of the sun. */
		int band = (int) (256 * s->band * (float) exp(-(uy - 400) * (uy - 400) / 21000));
		/* The clouds end above the river. */
		int fade = (int) (256 * clampf((520 - uy) / 90, 0, 1));
		int base[3];
		int veil[3];
		u32 v = color_mix(s->veil_high, s->veil_low, smooth(clampf((uy - 40) / 360, 0, 1)));
		int noise = (y * 7 + 3) & 15;
		int px;

		if (uy >= SKY_TALL) {
			break;
		}
		for (k = 0; k < 3; k++) {
			int shift = 16 - 8 * k;

			base[k] = (int) (((float) (a >> shift & 255) * (1 - t) + (float) (b >> shift & 255) * t) * 256);
			veil[k] = (int) (v >> shift & 255) << 8;
		}
		for (x = 0, px = 0; x < to->w; x++, px += step) {
			int cx = px >> 16;
			int fx = px >> 8 & 255;
			float dx = (float) x / sky.zoom - s->x;
			int distance = (int) ((dx * dx + dy * dy) / 64);
			int side = (int) (dx < 0 ? -dx * 2 : dx * 2);
			int light = sky.round[distance < NEAR ? distance : NEAR - 1] +
						(sky.along[side < NEAR ? side : NEAR - 1] * band >> 8);
			int alpha;
			int rim;
			int milk;
			int grain = ((noise * 37 + x * 11 + (x >> 3) * 5) & 15) << 4;
			u32 out = 0xff000000u;

			if (cx > COLS - 2) {
				cx = COLS - 2;
			}
			alpha = sample(sky.veil, cx, cell_y, fx, frac_y) * thick >> 8;
			alpha = alpha * fade >> 8;
			rim = (sample(sky.edge, cx, cell_y, fx, frac_y) - 128) * 90;
			milk = milky ? sample(sky.band, cx, cell_y, fx, frac_y) * milky : 0;
			for (k = 0; k < 3; k++) {
				int c = base[k];
				int shine = glow[k] * light >> 8;
				int w;

				c += milk * (k == 0 ? 170 : k == 1 ? 178 : 232) >> 8;
				/* Screen, so the glow never burns out. */
				c += (65280 - c) * (shine > 256 ? 256 : shine) >> 8;
				w = veil[k] + rim + ((65280 - veil[k]) * (shine > 256 ? 256 : shine) >> 9);
				w = w < 0 ? 0 : w > 65280 ? 65280 : w;
				c += (w - c) * alpha >> 8;
				c = c * keep >> 8;
				c += (65280 - c) * flash[k] >> 8;
				/* A little grain hides the steps of the gradient. */
				c = (c + grain) >> 8;
				out |= (u32) (c > 255 ? 255 : c) << (16 - 8 * k);
			}
			o[x] = out;
		}
	}
	if (s->stars > 0.02f) {
		stars(to, y0, y1);
	}
}

void sky_free(void)
{
	free(sky.veil);
	free(sky.edge);
	free(sky.band);
	memset(&sky, 0, sizeof(sky));
}
