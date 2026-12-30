#include "town.h"

#include "light.h"
#include "scene.h"
#include "sky.h"
#include "town_map.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

Town town;
static int art_shading;

/* What the pictures are lit by. */
enum {
	SET_TOWN,
	SET_DISC, /* the sun or the moon */
	SET_CLOUD,
	SET_STORM,
	SET_CARD /* and the next: one for each edition */
};

int image_fit(Image* im, int w, int h)
{
	if (im->w == w && im->h == h && im->px) {
		return 1;
	}
	image_free(im);
	return image_new(im, w, h);
}

int seen(const Gfx* g, float x, float y, float w, float h)
{
	float z = town.zoom;

	return x * z < (float) g->clip.x1 && (x + w) * z > (float) g->clip.x0 && y * z < (float) g->clip.y1 &&
		   (y + h) * z > (float) g->clip.y0;
}

/* ---- Light ---- */

static const Hour hours[] = {
	{0.0f, {HEX(0x0b1230), HEX(0x152149), HEX(0x25355f), HEX(0x3d4a74)}, HEX(0x26345c), HEX(0x3b4a7d), 1},
	{4.6f, {HEX(0x10183c), HEX(0x202c5a), HEX(0x3d416f), HEX(0x6f5a7c)}, HEX(0x35406b), HEX(0x46538a), 1},
	{6.3f, {HEX(0x3a4d86), HEX(0x8d7ba0), HEX(0xe3a08e), HEX(0xf8cf98)}, HEX(0xc79aa0), HEX(0xb398a8), 0.55f},
	{8.0f, {HEX(0x5d93bd), HEX(0x97bccb), HEX(0xd6dcc8), HEX(0xf6e3b6)}, HEX(0xc9d3cb), HEX(0xf3e2c8), 0},
	{12.0f, {HEX(0x4a8cbc), HEX(0x86b7cf), HEX(0xc2dcd9), HEX(0xf0ead0)}, HEX(0xc0d6d8), HEX(0xffffff), 0},
	{16.0f, {HEX(0x4d86b4), HEX(0x92b6c6), HEX(0xdcd8bd), HEX(0xf7dfa8)}, HEX(0xcfd0c0), HEX(0xfff0d2), 0},
	{18.2f, {HEX(0x3c4f85), HEX(0x97709a), HEX(0xe88c6a), HEX(0xfbc266)}, HEX(0xc98a80), HEX(0xc99a8c), 0.35f},
	{19.8f, {HEX(0x1c2652), HEX(0x3f3b6e), HEX(0x8f5577), HEX(0xd98062)}, HEX(0x5a4a74), HEX(0x6d6590), 0.85f},
	{21.5f, {HEX(0x0d1535), HEX(0x182450), HEX(0x2c3966), HEX(0x4d4f79)}, HEX(0x2b3862), HEX(0x40508a), 1},
	{24.0f, {HEX(0x0b1230), HEX(0x152149), HEX(0x25355f), HEX(0x3d4a74)}, HEX(0x26345c), HEX(0x3b4a7d), 1}
};

/* Days are short in winter: stretch the hours around noon. */
static float solar(float hour, int season)
{
	static const float dawn[4] = {6.3f, 5.2f, 6.6f, 7.8f};
	static const float dusk[4] = {18.6f, 20.4f, 18.0f, 16.6f};
	float a = dawn[season];
	float b = dusk[season];

	if (hour < a) {
		return hour * 6.3f / a;
	}
	if (hour < b) {
		return 6.3f + (hour - a) * (18.2f - 6.3f) / (b - a);
	}
	return 18.2f + (hour - b) * (24 - 18.2f) / (24 - b);
}

static void light_at(Hour* out, float hour)
{
	int i = 0;
	int k;
	float t;

	while (hours[i + 1].hour < hour && i + 2 < (int) (sizeof(hours) / sizeof(hours[0]))) {
		i++;
	}
	t = clampf((hour - hours[i].hour) / (hours[i + 1].hour - hours[i].hour), 0, 1);
	out->hour = hour;
	for (k = 0; k < 4; k++) {
		out->sky[k] = color_mix(hours[i].sky[k], hours[i + 1].sky[k], t);
	}
	out->haze = color_mix(hours[i].haze, hours[i + 1].haze, t);
	out->light = color_mix(hours[i].light, hours[i + 1].light, t);
	out->night = hours[i].night + (hours[i + 1].night - hours[i].night) * t;
}

u32 lit(u32 base, float distance, float shade)
{
	u32 c = color_mul(base, town.now.light);

	if (shade > 0) {
		c = color_mix(c, HEX(0x180f1c), shade);
	}
	else if (shade < 0) {
		c = color_mix(c, color_mul(HEX(0xfff6dc), town.now.light), -shade);
	}
	return color_mix(c, town.now.haze, distance);
}

u32 ink(float distance)
{
	return color_mix(color_mix(INK, HEX(0x0a0c1c), town.now.night * 0.7f), town.now.haze, distance * 0.9f);
}

u32 cloth_light(void)
{
	return color_mix(town.now.light, HEX(0xffffff), 0.14f);
}

/* ---- Things that also move around ---- */

void beam(Gfx* g, float x0, float y0, float x1, float y1, float w, u32 color)
{
	gfx_move(g, x0, y0);
	gfx_line(g, x1, y1);
	gfx_stroke(g, w, color);
}

void merlons(Gfx* g, float x, float y, float w, float size, float distance, u32 color)
{
	int n = (int) (w / (size * 1.8f));
	float step = w / (float) n;
	int i;

	for (i = 0; i < n; i++) {
		gfx_rect(g, x + step * (float) i, y - size, step * 0.56f, size + 1);
		gfx_fill(g, color);
		if (town.season == WINTER) {
			gfx_rect(g, x + step * (float) i - 0.5f, y - size - 1.6f, step * 0.56f + 1, 2.2f);
			gfx_fill(g, lit(SNOW, distance, 0));
		}
	}
}

void barrel(Gfx* g, float x, float y, float s)
{
	gfx_move(g, x - s * 0.36f, y);
	gfx_quad(g, x - s * 0.56f, y - s * 0.5f, x - s * 0.36f, y - s);
	gfx_line(g, x + s * 0.36f, y - s);
	gfx_quad(g, x + s * 0.56f, y - s * 0.5f, x + s * 0.36f, y);
	gfx_fill_linear(g, x - s / 2, y, lit(HEX(0xa2713f), 0, 0), x + s / 2, y, lit(HEX(0xa2713f), 0, 0.5f));
	gfx_rect(g, x - s * 0.46f, y - s * 0.3f, s * 0.92f, s * 0.09f);
	gfx_rect(g, x - s * 0.46f, y - s * 0.8f, s * 0.92f, s * 0.09f);
	gfx_fill(g, lit(HEX(0x4c4a4c), 0, 0));
}

/* ---- The rendered town in its light ---- */

typedef struct {
	float hour;
	float light[ART_LIGHTS][3];
	float lamps;
	float haze[3];
	float mist;
} Mood;

/* Linear colors by solar hour. The moon shines from behind the town, as it stands in the sky. */
static const Mood moods[] = {
	{0,
	 {{0.030f, 0.046f, 0.105f}, {0}, {0.010f, 0.016f, 0.034f}, {0.026f, 0.040f, 0.082f}, {0}, {0.16f, 0.23f, 0.42f}},
	 1.0f,
	 {0.020f, 0.032f, 0.080f},
	 0.8f},
	{4.8f,
	 {{0.036f, 0.050f, 0.110f}, {0}, {0.012f, 0.018f, 0.036f}, {0.022f, 0.034f, 0.070f}, {0}, {0.13f, 0.18f, 0.34f}},
	 1.0f,
	 {0.030f, 0.042f, 0.095f},
	 1.1f},
	{6.3f,
	 {{0.19f, 0.19f, 0.29f}, {1.25f, 0.58f, 0.27f}, {0}, {0}, {0}, {1.10f, 0.55f, 0.28f}},
	 0.55f,
	 {0.52f, 0.31f, 0.29f},
	 1.5f},
	{8.0f,
	 {{0.27f, 0.31f, 0.41f}, {1.15f, 0.84f, 0.52f}, {0.40f, 0.33f, 0.24f}, {0}, {0}, {0.35f, 0.26f, 0.16f}},
	 0,
	 {0.52f, 0.55f, 0.54f},
	 1.0f},
	{12.0f,
	 {{0.29f, 0.35f, 0.46f}, {0}, {0.98f, 0.89f, 0.72f}, {0.26f, 0.23f, 0.18f}, {0}, {0.12f, 0.11f, 0.09f}},
	 0,
	 {0.42f, 0.57f, 0.70f},
	 0.75f},
	{16.0f,
	 {{0.28f, 0.32f, 0.41f},
	  {0},
	  {0.10f, 0.09f, 0.07f},
	  {1.06f, 0.88f, 0.60f},
	  {0.28f, 0.21f, 0.13f},
	  {0.16f, 0.13f, 0.08f}},
	 0,
	 {0.52f, 0.54f, 0.50f},
	 0.85f},
	{18.2f,
	 {{0.20f, 0.18f, 0.30f}, {0}, {0}, {0.10f, 0.06f, 0.03f}, {1.40f, 0.60f, 0.24f}, {1.25f, 0.50f, 0.20f}},
	 0.45f,
	 {0.58f, 0.27f, 0.20f},
	 1.3f},
	{19.0f,
	 {{0.15f, 0.12f, 0.24f}, {0}, {0}, {0.05f, 0.04f, 0.05f}, {0.80f, 0.27f, 0.14f}, {1.10f, 0.34f, 0.20f}},
	 0.75f,
	 {0.42f, 0.16f, 0.17f},
	 1.4f},
	{19.8f,
	 {{0.10f, 0.10f, 0.21f}, {0}, {0}, {0.03f, 0.03f, 0.06f}, {0.10f, 0.05f, 0.05f}, {0.34f, 0.17f, 0.24f}},
	 0.95f,
	 {0.12f, 0.08f, 0.16f},
	 1.2f},
	{21.5f,
	 {{0.036f, 0.052f, 0.118f}, {0}, {0.010f, 0.016f, 0.034f}, {0.026f, 0.040f, 0.082f}, {0}, {0.17f, 0.23f, 0.42f}},
	 1.0f,
	 {0.026f, 0.036f, 0.090f},
	 0.8f},
	{24.0f,
	 {{0.030f, 0.046f, 0.105f}, {0}, {0.010f, 0.016f, 0.034f}, {0.026f, 0.040f, 0.082f}, {0}, {0.16f, 0.23f, 0.42f}},
	 1.0f,
	 {0.020f, 0.032f, 0.080f},
	 0.8f}
};

static void mood_at(ArtLight* out, float hour)
{
	const Mood* a = moods;
	float t;
	int i;
	int k;

	while (a[1].hour < hour && a + 2 < moods + sizeof(moods) / sizeof(moods[0])) {
		a++;
	}
	t = clampf((hour - a[0].hour) / (a[1].hour - a[0].hour), 0, 1);
	for (k = 0; k < 3; k++) {
		for (i = 0; i < ART_LIGHTS; i++) {
			out->light[i][k] = a[0].light[i][k] + (a[1].light[i][k] - a[0].light[i][k]) * t;
		}
		out->haze[k] = a[0].haze[k] + (a[1].haze[k] - a[0].haze[k]) * t;
	}
	out->flat = 0;
	out->lamps = a[0].lamps + (a[1].lamps - a[0].lamps) * t;
	out->mist = a[0].mist + (a[1].mist - a[0].mist) * t;
}

/* Sun and moon hurry past the spires of the church, so they are rarely behind them. */
static float light_x(float t)
{
	if (t < 0.3f) {
		return 704 + t / 0.3f * 122;
	}
	if (t < 0.42f) {
		return 826 + (t - 0.3f) / 0.12f * 228;
	}
	return 1054 + (t - 0.42f) / 0.58f * 96;
}

static void place_light(float hour, int season)
{
	float h = solar(hour, season);
	float t;

	town.moon = h < 5.4f || h > 19.2f;
	if (town.moon) {
		t = (h > 12 ? h - 19.2f : h + 24 - 19.2f) / 10.2f;
		town.lamp_y = 262 - 40 * (float) sin(t * PI);
	}
	else {
		t = (h - 5.4f) / 13.8f;
		town.lamp_y = 424 - 214 * (float) sin(clampf(t * 1.04f - 0.02f, 0, 1) * PI);
	}
	town.lamp_x = light_x(t);
	if (town.moon) {
		/* It climbs over the two spires, so that no cross hides its face. */
		town.lamp_y -= 32 * smooth(clampf(1 - (float) fabs(town.lamp_x - 900) / 58, 0, 1));
		town.lamp_y -= 38 * smooth(clampf(1 - (float) fabs(town.lamp_x - 963) / 58, 0, 1));
	}
}

static void place_things(void)
{
	int i;

	town.lamps = 0;
	memset(town.windows, 0, sizeof(town.windows));
	for (i = 0; i < DARK_WINDOWS_COUNT && i < (int) (sizeof(town.lamp) / sizeof(town.lamp[0])); i++) {
		Lamp* l = town.lamp + town.lamps++;
		LampRange* range = town.windows + dark_windows[i].layer;
		float center, radius;

		l->x = dark_windows[i].x;
		l->y = dark_windows[i].y;
		l->w = dark_windows[i].w;
		l->h = dark_windows[i].h;
		l->layer = dark_windows[i].layer;
		l->phase = (float) (i * 37 % 101);
		/* Skip bands outside the candle halos. Keep the original indices for flicker. */
		center = l->y + l->h / 2;
		radius = l->w * 2.6f;
		if (!range->end) {
			range->first = i;
		}
		if (!range->end || (center - radius) * town.zoom < range->top) {
			range->top = (center - radius) * town.zoom;
		}
		if (!range->end || (center + radius) * town.zoom > range->bottom) {
			range->bottom = (center + radius) * town.zoom;
		}
		range->end = i + 1;
	}
	town.smokes = 0;
	for (i = 0; i < CHIMNEYS_COUNT && town.smokes < SMOKES; i++) {
		town.smoke_layer[town.smokes] = chimneys[i].layer;
		town.smoke[town.smokes++] = chimneys[i].at;
	}
	for (i = 0; i < LANTERNS; i++) {
		town.lantern[i] = lantern_at[i];
	}
	for (i = 0; i < 4; i++) {
		town.bell[i] = bell_at[i];
	}
	town.clock = clock_at;
	town.flag = flag_at;
	town.mill = mill_at;
}

/* ---- The sky of the hour ---- */

typedef struct {
	float hour;
	float glow[3];
	float band;
	u32 veil_high;
	u32 veil_low;
	float veil;
	float disc[3]; /* light on the gilded sun or moon */
} Air;

static const Air airs[] = {
	{0.0f, {0.24f, 0.30f, 0.52f}, 0.25f, HEX(0x1d2850), HEX(0x33416c), 0.55f, {0.95f, 1.35f, 3.4f}},
	{4.8f, {0.26f, 0.30f, 0.50f}, 0.40f, HEX(0x232d58), HEX(0x5a5078), 0.60f, {0.95f, 1.30f, 3.0f}},
	{5.4f, {0.80f, 0.42f, 0.34f}, 0.80f, HEX(0x4a4676), HEX(0xb4707c), 0.80f, {1.9f, 1.0f, 0.5f}},
	{6.3f, {1.00f, 0.58f, 0.30f}, 0.95f, HEX(0xa77e9c), HEX(0xffb27a), 0.90f, {2.3f, 1.5f, 0.8f}},
	{8.0f, {0.80f, 0.70f, 0.50f}, 0.45f, HEX(0xeaf0ea), HEX(0xfff2d4), 0.70f, {2.5f, 2.1f, 1.4f}},
	{12.0f, {0.62f, 0.62f, 0.56f}, 0.15f, HEX(0xf4f9fc), HEX(0xffffff), 0.62f, {2.6f, 2.4f, 1.8f}},
	{16.0f, {0.80f, 0.68f, 0.44f}, 0.45f, HEX(0xf6eede), HEX(0xffeec8), 0.70f, {2.6f, 2.1f, 1.3f}},
	{18.2f, {1.00f, 0.50f, 0.20f}, 1.00f, HEX(0xc0587c), HEX(0xff9a44), 0.95f, {2.4f, 1.2f, 0.45f}},
	{19.2f, {0.95f, 0.36f, 0.22f}, 0.90f, HEX(0x74406e), HEX(0xe8684a), 0.90f, {1.9f, 0.9f, 0.5f}},
	{19.8f, {0.36f, 0.26f, 0.42f}, 0.55f, HEX(0x40336a), HEX(0x96506c), 0.80f, {1.0f, 1.25f, 2.6f}},
	{21.5f, {0.24f, 0.30f, 0.52f}, 0.25f, HEX(0x1f2a54), HEX(0x3a4470), 0.55f, {0.95f, 1.35f, 3.4f}},
	{24.0f, {0.24f, 0.30f, 0.52f}, 0.25f, HEX(0x1d2850), HEX(0x33416c), 0.55f, {0.95f, 1.35f, 3.4f}}
};

static void air_at(Air* out, float hour)
{
	const Air* a = airs;
	float t;
	int k;

	while (a[1].hour < hour && a + 2 < airs + sizeof(airs) / sizeof(airs[0])) {
		a++;
	}
	t = clampf((hour - a[0].hour) / (a[1].hour - a[0].hour), 0, 1);
	*out = a[0];
	for (k = 0; k < 3; k++) {
		out->glow[k] += (a[1].glow[k] - a[0].glow[k]) * t;
		out->disc[k] += (a[1].disc[k] - a[0].disc[k]) * t;
	}
	out->band += (a[1].band - a[0].band) * t;
	out->veil += (a[1].veil - a[0].veil) * t;
	out->veil_high = color_mix(a[0].veil_high, a[1].veil_high, t);
	out->veil_low = color_mix(a[0].veil_low, a[1].veil_low, t);
}

/* ---- Painting in slices ---- */

#define SLICE 16
#define SLICES 900

typedef struct {
	short picture; /* -1 for the sky */
	short y;
	int dirty; /* needs a full repaint even if the cloud shadows match */
	Box shade_cells;
	u32 shade_checked;
} Slice;

static Slice slice[SLICES];
static int slices;
static int turn;  /* the next slice to refresh */
static int fresh; /* slices that have the present light */
static u8 shade[ART_CELLS_X * ART_CELLS_Y];
static u32 shade_changed[ART_CELLS_X * ART_CELLS_Y];
static u32 shade_revision;
static float shaded_at;

/* Include the neighboring samples read by the bilinear lookup. */
static Box shade_region(int picture, int y, int tall)
{
	const ArtFrame* f = art_frame(picture);
	int last = y + SLICE < tall ? y + SLICE - 1 : tall - 1;
	float next = f->x + 16 + (float) f->w / town.zoom;
	float top = f->y + (float) y / town.zoom;
	float bottom = f->y + (float) last / town.zoom;

	return box_make(
		(int) clampf((f->x + 16) / ART_CELL - 1, 0, ART_CELLS_X - 2),
		(int) clampf(top / ART_CELL - 1, 0, ART_CELLS_Y - 2),
		(int) clampf(next / ART_CELL + 3, 2, ART_CELLS_X),
		(int) clampf(bottom / ART_CELL + 3, 2, ART_CELLS_Y)
	);
}

static int shade_stale(const Slice* s)
{
	const Box* b = &s->shade_cells;
	int x;
	int y;

	for (y = b->y0; y < b->y1; y++) {
		for (x = b->x0; x < b->x1; x++) {
			if (shade_changed[y * ART_CELLS_X + x] > s->shade_checked) {
				return 1;
			}
		}
	}
	return 0;
}

static void add_slices(int picture, int tall)
{
	int y;

	for (y = 0; y < tall && slices < SLICES; y += SLICE) {
		slice[slices].picture = (short) picture;
		slice[slices].y = (short) y;
		slice[slices].dirty = 1;
		slice[slices].shade_checked = 0;
		if (picture >= 0) {
			slice[slices].shade_cells = shade_region(picture, y, tall);
		}
		slices++;
	}
}

static void paint_slice(void* data, int i)
{
	Slice* s = ((Slice**) data)[i];

	if (s->picture < 0) {
		sky_rows(&town.sky, s->y, s->y + SLICE);
	}
	else {
		int set = s->picture >= ART_SUN     ? SET_DISC
				  : s->picture >= ART_LOAD  ? SET_TOWN
				  : s->picture >= ART_STORM ? SET_STORM
				  : s->picture >= ART_CLOUD ? SET_CLOUD
											: SET_TOWN;

		art_rows(town.picture + s->picture, s->picture, set, s->y, s->y + SLICE, !s->dirty);
	}
	s->dirty = 0;
}

static void shade_row(void* data, int y)
{
	float power = *(const float*) data;
	int x;

	for (x = 0; x < ART_CELLS_X; x++) {
		/* The pattern lies on the ground, so it is flatter near the horizon. */
		float ux = (float) x * ART_CELL - town.seconds * 15;
		float uy = (float) y * ART_CELL + town.seconds * 1.5f;
		float v = noise2(ux / 300, uy / 150, 91) * 0.72f + noise2(ux / 115, uy / 62, 92) * 0.28f;
		int at = y * ART_CELLS_X + x;
		u8 next;

		v = smooth(clampf((v - 0.44f) * 5.0f, 0, 1));
		next = (u8) (255 * (1 - power * v));
		if (next != shade[at]) {
			shade[at] = next;
			shade_changed[at] = shade_revision;
		}
	}
}

/* Shadows of clouds drift over the town. */
static void cast_shade(float power)
{
	int x;

	if (++shade_revision == 0) {
		memset(shade_changed, 0, sizeof(shade_changed));
		shade_revision = 1;
		for (x = 0; x < slices; x++) {
			slice[x].dirty = 1;
		}
	}
	gfx_each(shade_row, &power, ART_CELLS_Y);
	shaded_at = town.seconds;
}

static int shade_due(void)
{
	return town.seconds < shaded_at || town.seconds > shaded_at + 0.2f;
}

/* Until the light changes, only the cloud shadows need to move. */
static float last_light[9];

static int light_changed(void)
{
	float now[9];

	now[0] = town.zoom;
	now[1] = town.hour;
	now[2] = (float) town.season;
	now[3] = town.rain;
	now[4] = town.dim;
	now[5] = town.flash[0];
	now[6] = town.flash[1];
	now[7] = town.flash[2];
	now[8] = (float) town.moving;
	if (!memcmp(last_light, now, sizeof(now))) {
		return 0;
	}
	memcpy(last_light, now, sizeof(now));
	return 1;
}

/* Puts the light of this moment into the tables of the painters. */
static void set_lights(void)
{
	ArtLight light;
	ArtLight dark;
	ArtLight disc;
	Air air;
	Sky sky;
	float h = solar(town.hour, town.season);
	float storm = town.rain;
	int i;
	int k;
	int changed;

	light_at(&town.now, h);
	/* People, flags and boats darken with the town and flare up with a burst. */
	town.now.light = color_mix(town.now.light, hours[0].light, town.dim);
	town.now.light = color_mix(town.now.light, HEX(0x5d6878), 0.4f * storm * (1 - town.now.night));
	town.now.light = color_mix(
		town.now.light,
		HEX(0xffffff),
		clampf((town.flash[0] + town.flash[1] + town.flash[2]) * 0.3f, 0, 0.6f)
	);
	town.now.haze = color_mix(town.now.haze, hours[0].haze, town.dim);
	place_light(town.hour, town.season);
	mood_at(&light, h);
	air_at(&air, h);
	mood_at(&dark, 23);
	for (k = 0; k < 3; k++) {
		for (i = 0; i < ART_LIGHTS; i++) {
			float* c = &light.light[i][k];

			*c += (dark.light[i][k] * 1.2f - *c) * town.dim;
			*c *= i == ART_SKY ? 1 - 0.3f * storm : 1 - 0.85f * storm;
		}
		light.haze[k] += (dark.haze[k] - light.haze[k]) * town.dim;
		light.haze[k] *= 1 - 0.35f * storm;
		light.light[ART_SKY][k] += 0.55f * town.flash[k];
		light.light[ART_BEHIND][k] += 1.9f * town.flash[k];
	}
	light.lamps += (1 - light.lamps) * (town.dim > storm * 0.4f ? town.dim : storm * 0.4f);
	light.mist += 1.4f * storm;
	light.grey = 0.62f * (town.dim > town.now.night ? town.dim : town.now.night);
	changed = art_light(SET_TOWN, &light);
	memset(&disc, 0, sizeof(disc));
	for (k = 0; k < 3; k++) {
		disc.light[ART_SKY][k] = air.disc[k] / 1.2f * (1 - 0.6f * town.dim) * (1 - 0.7f * storm);
	}
	changed |= art_light(SET_DISC, &disc);
	/* Clouds are whiter than anything below them, and light passes through them. */
	for (k = 0; k < 3; k++) {
		float day = (1 - town.now.night) * (1 - 0.7f * storm);

		for (i = 0; i < ART_LIGHTS; i++) {
			light.light[i][k] *= 1 + 0.65f * day;
		}
		light.light[ART_SKY][k] += light.haze[k] * 0.40f * day + light.light[ART_BEHIND][k] * 0.12f;
	}
	changed |= art_light(SET_CLOUD, &light);
	/* Thunderclouds keep the light out: lead gray below, a pale rim above, and white inside at a flash. */
	for (k = 0; k < 3; k++) {
		static const float lead[3] = {0.34f, 0.40f, 0.52f};

		light.light[ART_SKY][k] =
			light.light[ART_SKY][k] * (1 - (1 - lead[k]) * storm * (1 - town.now.night)) + 0.7f * town.flash[k];
		light.light[ART_BEHIND][k] += 1.2f * town.flash[k];
	}
	changed |= art_light(SET_STORM, &light);
	for (i = 0; i < 4; i++) {
		sky.stops[i] = color_mix(town.now.sky[i], HEX(0x3d4757), storm * 0.62f * (1 - town.now.night));
		/* For the fireworks night falls early. */
		sky.stops[i] = color_mix(sky.stops[i], hours[0].sky[i], clampf(town.dim * 1.2f, 0, 1));
	}
	sky.x = town.lamp_x + MARGIN;
	sky.y = town.lamp_y;
	for (k = 0; k < 3; k++) {
		sky.glow[k] = air.glow[k] * (1 - 0.8f * storm) * (1 - 0.9f * town.dim);
		sky.flash[k] = clampf(0.5f * town.flash[k], 0, 0.8f);
	}
	sky.band = air.band;
	sky.veil_high = air.veil_high;
	sky.veil_low = air.veil_low;
	sky.veil = air.veil * (1 - 0.7f * town.dim);
	sky.stars = clampf(((town.dim > town.now.night ? town.dim : town.now.night) - 0.4f) / 0.6f, 0, 1) * (1 - storm);
	sky.dim = 0;
	if (sky_light(&sky, town.zoom)) {
		for (i = 0; i < slices && slice[i].picture < 0; i++) {
			slice[i].dirty = 1;
		}
	}
	{
		float sun = (1 - town.now.night) * (1 - storm);

		if (sun > 0.05f && town.moving) {
			if (shade_due() || !art_shading) {
				cast_shade(0.74f * sun);
				changed |= !art_shading;
			}
			art_shading = 1;
		}
		else {
			changed |= art_shading;
			art_shading = 0;
		}
		art_shade(art_shading ? shade : 0);
	}
	if (changed) {
		for (i = 0; i < slices; i++) {
			if (slice[i].picture >= 0) {
				slice[i].dirty = 1;
			}
		}
	}
}

/* Whether the light moved so far that every slice must follow at once. */
static int jumped(void)
{
	static float was[8];
	float is[8];
	float way = 0;
	int i;

	is[0] = town.hour * 8;
	is[1] = town.dim * 4;
	is[2] = town.rain * 3;
	is[3] = town.flash[0] * 6;
	is[4] = town.flash[1] * 6;
	is[5] = town.flash[2] * 6;
	is[6] = (float) town.season * 9;
	is[7] = town.zoom * 9;
	for (i = 0; i < 8; i++) {
		way = (float) fabs(is[i] - was[i]) > way ? (float) fabs(is[i] - was[i]) : way;
	}
	if (way < 0.12f) {
		return 0;
	}
	memcpy(was, is, sizeof(was));
	return 1;
}

int town_fit(void)
{
	static float zoom;
	static int season = -1;
	int i;
	int ok = 1;

	if (zoom == town.zoom && season == town.season) {
		return 1;
	}
	last_light[0] = 0;
	sky_open();
	place_things();
	slices = 0;
	turn = 0;
	if (!image_fit(&town.sky, (int) ((SCENE_W + 2 * MARGIN) * town.zoom) + 1, (int) (SKY_TALL * town.zoom) + 1)) {
		return 0;
	}
	add_slices(-1, town.sky.h);
	for (i = 0; i < ART_PICTURES; i++) {
		if (art_fit(i, town.zoom, town.season) && image_fit(town.picture + i, art_frame(i)->w, art_frame(i)->h)) {
			add_slices(i, art_frame(i)->h);
		}
		else {
			image_free(town.picture + i);
			ok = 0;
		}
	}
	zoom = town.zoom;
	season = town.season;
	fresh = 0;
	return ok;
}

void town_light(int most)
{
	Slice* pending[SLICES];
	int all = 0;
	int n;
	int count = 0;
	int i;

	if (!slices) {
		return;
	}
	if (light_changed() || (art_shading && shade_due())) {
		all = jumped();
		if (all) {
			fresh = 0;
		}
		set_lights();
	}
	if (art_shading) {
		n = most;
	}
	else {
		/* Nothing moves: finish the round, then rest until the hour has moved on. */
		n = slices - fresh < most ? slices - fresh : most;
		if ((int) (town.hour * 60) != town.painted_minute) {
			town.painted_minute = (int) (town.hour * 60);
			fresh = 0;
		}
	}
	if (all || n > slices) {
		n = slices;
	}
	if (n < 1) {
		return;
	}
	for (i = 0; i < n; i++) {
		Slice* s = slice + (turn + i) % slices;
		int update = s->dirty;

		if (art_shading && s->picture >= 0 && s->shade_checked != shade_revision) {
			update = update || shade_stale(s);
			s->shade_checked = shade_revision;
		}
		if (update) {
			pending[count++] = s;
		}
	}
	if (count) {
		gfx_each(paint_slice, pending, count);
	}
	turn = (turn + n) % slices;
	fresh += n;
	if (fresh > slices) {
		fresh = slices;
	}
}

/* ---- A corner of the town on two cards ---- */

#define CARD_X 230
#define CARD_Y 330
#define CARD_VIEW 1.204f /* units of the town for one unit of the card */

static struct {
	Image card[2];
	Image view;
	Image part;
	float hour[2];
	float zoom;
	int season;
} cards;

/* The colors of 2002: four bits for each, with a pattern of dots in between. */
static void dither(Image* im)
{
	static const u8 dots[16] = {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5};
	int dot = (int) (town.zoom + 0.5f);
	int x;
	int y;
	int k;

	dot = dot < 1 ? 1 : dot;
	for (y = 0; y < im->h; y++) {
		for (x = 0; x < im->w; x++) {
			u32* o = im->px + y * im->w + x;
			u32 c = im->px[y / dot * dot * im->w + x / dot * dot];
			u32 out = 0xff000000u;

			if (y % dot || x % dot) {
				*o = c;
				continue;
			}
			for (k = 0; k < 24; k += 8) {
				u32 v = (c >> k & 255) * 15 + dots[(y / dot & 3) * 4 + (x / dot & 3)] * 16;

				v = v / 255;
				out |= (v > 15 ? 15 : v) * 17 << k;
			}
			*o = out;
		}
	}
}

const Image* scene_card(int flat, float hour)
{
	static const float stop[4] = {0, 34, 68, 101};
	Image* card = cards.card + flat;
	int w = (int) (SCENE_CARD_W * town.zoom + 0.5f);
	int h = (int) (SCENE_CARD_H * town.zoom + 0.5f);
	int vw = (int) (SCENE_CARD_W * CARD_VIEW * town.zoom);
	int vh = (int) (SCENE_CARD_H * CARD_VIEW * town.zoom);
	ArtLight light;
	Hour now;
	Gfx g;
	int i;

	if (cards.zoom != town.zoom || cards.season != town.season) {
		cards.zoom = town.zoom;
		cards.season = town.season;
		cards.hour[0] = -1;
		cards.hour[1] = -1;
	}
	if ((float) fabs(cards.hour[flat] - hour) < 0.02f) {
		return card;
	}
	if (!image_fit(card, w, h) || !image_fit(&cards.view, vw, vh) || !image_fit(&cards.part, vw, vh)) {
		return card;
	}
	cards.hour[flat] = hour;
	light_at(&now, hour);
	mood_at(&light, hour);
	light.flat = flat;
	light.mist *= 0.8f;
	light.grey = 0;
	if (flat) {
		/* One white light from the left, and enough of it everywhere that nothing is dark. */
		memset(light.light, 0, sizeof(light.light));
		for (i = 0; i < 3; i++) {
			light.light[ART_SKY][i] = 0.62f;
			light.light[ART_MORNING][i] = 0.42f;
		}
	}
	art_light(SET_CARD + flat, &light);
	gfx_begin(&g, &cards.view, town.zoom);
	if (flat) {
		image_clear(&cards.view, HEX(0x8fbcd0));
	}
	else {
		float t = clampf((hour - 5.4f) / 13.8f, 0, 1);
		float x = 20 + 220 * t;
		float y = 78 - 64 * (float) sin(t * PI);
		Box all = box_make(0, 0, vw, vh);

		gfx_sky(&g, stop, now.sky, 4, &all);
		if (now.night < 0.9f) {
			u32 c = color_mix(HEX(0xffb060), HEX(0xfff4d0), (float) sin(t * PI));

			light_glow(&g, x, y, 90, c, 0.8f * (1 - now.night));
			light_glow(&g, x, y, 16, HEX(0xffffff), 1 - now.night);
		}
	}
	for (i = ART_HILLS; i <= ART_FRONT; i++) {
		const ArtFrame* f = art_frame(i);

		art_part(
			&cards.part,
			i,
			SET_CARD + flat,
			(int) ((CARD_X - f->x) * town.zoom),
			(int) ((CARD_Y - f->y) * town.zoom)
		);
		image_blend(&cards.view, &cards.part, 0, 0, 0, 1);
	}
	gfx_end(&g);
	gfx_begin(&g, card, town.zoom);
	gfx_scale(&g, 1 / CARD_VIEW, 1 / CARD_VIEW);
	gfx_picture(&g, &cards.view, 0, 0);
	gfx_end(&g);
	if (flat) {
		dither(card);
	}
	return card;
}

void town_free(void)
{
	int i;

	for (i = 0; i < ART_PICTURES; i++) {
		image_free(town.picture + i);
	}
	image_free(&town.sky);
	image_free(cards.card);
	image_free(cards.card + 1);
	image_free(&cards.view);
	image_free(&cards.part);
	cards.zoom = 0;
	sky_free();
	slices = 0;
}
