#include "town.h"

#include "cards.h"
#include "cloud_shadows.h"
#include "sky.h"
#include "town_map.h"

#include <math.h>
#include <string.h>

Town town;

int seen(const Gfx* g, float x, float y, float w, float h)
{
	float z = town.zoom;

	return x * z < (float) g->clip.x1 && (x + w) * z > (float) g->clip.x0 && y * z < (float) g->clip.y1 &&
		   (y + h) * z > (float) g->clip.y0;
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

/* ---- Painting in slices ---- */

#define SLICE 16
#define SLICES 900

typedef struct {
	short picture; /* -1 for the sky */
	short y;
	int dirty;   /* needs a full repaint even if the cloud shadows match */
	Box cells;   /* of the cloud shadows on it */
	u32 checked; /* the revision of the shadows that it was last compared with */
} Slice;

static Slice slice[SLICES];
static int slices;
static int turn;     /* the next slice to refresh */
static int fresh;    /* slices that have the present light */
static int shadowed; /* by clouds */

static void add_slices(int picture, int tall)
{
	int y;

	for (y = 0; y < tall && slices < SLICES; y += SLICE) {
		slice[slices].picture = (short) picture;
		slice[slices].y = (short) y;
		slice[slices].dirty = 1;
		slice[slices].checked = 0;
		if (picture >= 0) {
			slice[slices].cells = shadows_under(picture, y, y + SLICE < tall ? y + SLICE : tall);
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

static void soil(int sky)
{
	int i;

	for (i = 0; i < slices; i++) {
		if ((slice[i].picture < 0) == sky) {
			slice[i].dirty = 1;
		}
	}
}

/* Returns 1 if the pictures need a full repaint. */
static int move_shadows(void)
{
	float sun = (1 - town.now.night) * (1 - town.rain);
	int before = shadowed;
	int restarted = 0;

	shadowed = sun > 0.05f && town.moving;
	if (shadowed && (shadows_due() || !before)) {
		restarted = shadows_cast(0.74f * sun);
	}
	art_shade(shadowed ? shadows_map() : 0);
	return shadowed != before || restarted;
}

/* Puts the light of this moment into the tables of the painters. */
static void set_lights(void)
{
	Sky sky;
	int changed = set_daylight(&sky);

	if (sky_light(&sky, town.zoom)) {
		soil(1);
	}
	if (move_shadows() || changed) {
		soil(0);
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
	if (light_changed() || (shadowed && shadows_due())) {
		all = jumped();
		if (all) {
			fresh = 0;
		}
		set_lights();
	}
	if (shadowed) {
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

		if (shadowed && s->picture >= 0 && s->checked != shadows_revision()) {
			update = update || shadows_changed(&s->cells, s->checked);
			s->checked = shadows_revision();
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

void town_free(void)
{
	int i;

	for (i = 0; i < ART_PICTURES; i++) {
		image_free(town.picture + i);
	}
	image_free(&town.sky);
	cards_free();
	sky_free();
	slices = 0;
}
