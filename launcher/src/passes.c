/* Paints the town in bands that several processors share. */
#include "passes.h"

#include "arms.h"
#include "black_hole.h"
#include "effects.h"
#include "heavens.h"
#include "life.h"
#include "river.h"
#include "town.h"

#include <string.h>

#define BANK_X 930 /* reeds and heron stand to the right of it */
#define CACHED_BANDS 48

/* Each band owns its path and coverage buffers until the pass joins. */
static Gfx band_gfx[CACHED_BANDS];
static ArmsPaint band_paint[CACHED_BANDS];

/* ---- The layers of the town ---- */

static const float layer_top[LAYERS] = {0, 220, 170, 320};

static int layer_left(int i)
{
	return below((town.off[i] - MARGIN) * town.zoom + 0.5f);
}

static void layer(Gfx* g, int i)
{
	Box b = g->clip;
	int y = (int) (layer_top[i] * town.zoom);
	int x = layer_left(i);

	if (b.y0 < y) {
		b.y0 = y;
	}
	if (i) {
		art_blend_layer(g->im, town.picture + i - 1, i - 1, x, &b);
	}
	else {
		int row;

		b = box_cut(b, box_make(x, 0, x + town.sky.w, town.sky.h));
		if (box_empty(&b)) {
			return;
		}
		/* sky_rows writes whole opaque rows. Untouched rows are transparent. */
		for (row = b.y0; row < b.y1; row++) {
			const u32* sky = town.sky.px + row * town.sky.w;

			if (sky[0]) {
				memcpy(g->im->px + row * g->im->w + b.x0, sky + b.x0 - x, (b.x1 - b.x0) * sizeof(u32));
			}
		}
	}
}

static void draw_land(Gfx* g, ArmsPaint* paint)
{
	int first;

	for (first = LAYER_FRONT; first > LAYER_SKY; first--) {
		if (g->clip.y0 >= (int) (layer_top[first] * town.zoom) &&
			art_covers(town.picture + (first - 1), first - 1, layer_left(first), &g->clip)) {
			break;
		}
	}
	if (first == LAYER_SKY) {
		layer(g, LAYER_SKY);
		effects_sky(g);
	}
	if (first <= LAYER_HILLS) {
		layer(g, LAYER_HILLS);
		life_hills(g);
	}
	if (first <= LAYER_BACK) {
		layer(g, LAYER_BACK);
		life_back(g);
	}
	layer(g, LAYER_FRONT);
	life_front(g, paint);
	effects_mist(g);
}

static void draw_water(Gfx* g, ArmsPaint* paint)
{
	(void) paint;
	river_draw(g);
}

static void draw_river(Gfx* g, ArmsPaint* paint)
{
	(void) paint;
	life_river(g);
	life_bank(g);
	effects_weather(g);
}

/* ---- Bands ---- */

typedef struct {
	const Gfx* g;
	const Arms* arms;
	int band; /* rows */
	const Box* side;
	Box rows[2];
	int split;    /* bands in the main clip before tiling */
	int pairs;    /* river bands shared by the town and bank */
	int quarters; /* busiest pairs split again across the middle */
	int bank;
	int ship;
	int save_top;
	int save_side;
	int save_left;
	int save_right;
	void (*prior)(void*);
	SceneFinish finish;
	void* data;
	void (*draw)(Gfx* g, ArmsPaint* paint);
} Pass;

/* ---- Land for the reflection ---- */

/* Reflections read land while the foreground paints over it. Save only
 * the rows that can change and are within reach of the water. */
static Image saved_land;
static u32* reflected[SCENE_H * 3];

static int prepare_land(const Gfx* g, const Box* side, int first, int shore)
{
	int high = (int) (REFLECTION_TOP * town.zoom);
	int w = g->im->w;
	int top = g->clip.y0 > high ? g->clip.y0 : high;
	int y;

	if (!side || box_empty(side) || shore > (int) (sizeof(reflected) / sizeof(reflected[0])) ||
		g->im->h > (int) (SCENE_H * town.zoom) || box_empty(&g->clip) || top >= shore || g->clip.y1 <= shore) {
		return -1;
	}
	if (first) {
		/* Copying the wider bank only paid off with workers at native size or below. */
		if (!gfx_pool || w > SCENE_W) {
			return -1;
		}
		/* The left edge and the town cover the same heights. */
		if (side->x0 || side->x1 > g->clip.x0 || side->y0 > high || side->y1 < shore || g->clip.y0 > high) {
			return -1;
		}
	}
	else if (side->y1 > high || side->y1 > g->clip.y0 || g->clip.x1 > (int) (BANK_X * town.zoom)) {
		return -1;
	}
	/* Retain the larger buffer when the seal follows the town. */
	if (saved_land.w != w || saved_land.h < shore - top) {
		image_fit(&saved_land, w, shore - top);
	}
	for (y = 0; y < shore; y++) {
		reflected[y] = y < top ? g->im->px + y * w : saved_land.px + (y - top) * w;
	}
	return top;
}

static void save_land(const Pass* p, Box rows, int main_clip)
{
	const Image* im = p->g->im;
	int y = rows.y0 > p->save_top ? rows.y0 : p->save_top;
	int w = im->w;
	int x = main_clip ? p->save_left : 0;
	int end = main_clip ? p->save_right : p->save_side;

	for (; y < rows.y1; y++) {
		memcpy(reflected[y] + x, im->px + y * w + x, (size_t) (end - x) * sizeof(u32));
	}
}

static void draw_reflection(Gfx* g, ArmsPaint* paint)
{
	if (g->clip.y1 > (int) (WATER_Y * town.zoom)) {
		river_draw_from(g, reflected);
	}
	draw_river(g, paint);
}

static void draw_surface(Gfx* g, ArmsPaint* paint)
{
	river_draw(g);
	draw_river(g, paint);
}

/* ---- Sharing the work ---- */

/* The part of the picture that one job paints. */
typedef struct {
	Box rows;
	int main;   /* in the main clip, not in the side */
	int above;  /* rows of the band that another job paints */
	int prefix; /* pixels of the band that another job paints */
} Tile;

/* The busiest bands start first. Paired jobs paint opposite sides of
 * the river, each with its own path and coverage buffers. */
static Tile tile_at(const Pass* p, int i)
{
	Tile t;
	Box rows;
	int band;
	int index;

	if (i < 4 * p->quarters) {
		band = i / 4;
	}
	else {
		int tile = i - 2 * p->quarters;

		band = tile < 2 * p->pairs ? tile / 2 : tile - p->pairs;
	}
	t.main = band < p->split;
	t.above = 0;
	t.prefix = 0;
	rows = p->rows[!t.main];
	index = t.main ? band : band - p->split;
	if (t.main && (p->draw == draw_river || p->draw == draw_reflection || p->draw == draw_land)) {
		index = p->split - 1 - band;
	}
	if (band < p->pairs) {
		if (i & 1) {
			rows.x0 = p->bank;
			t.prefix = p->bank - p->rows[0].x0;
		}
		else {
			rows.x1 = p->bank;
		}
	}
	rows.y0 += index * p->band;
	if (rows.y1 > rows.y0 + p->band) {
		rows.y1 = rows.y0 + p->band;
	}
	if (band < p->quarters) {
		int middle = (rows.y0 + rows.y1) / 2;

		if (i & 2) {
			t.above = middle - rows.y0;
			rows.y0 = middle;
		}
		else {
			rows.y1 = middle;
		}
	}
	t.rows = rows;
	return t;
}

static void draw_tile(const Pass* p, const Tile* t, Gfx* g, ArmsPaint* paint)
{
	g->clip = t->rows;
	g->rows_above = t->above;
	g->prefix = t->prefix;
	if (p->draw == draw_land && p->g->covered && hole_pull() <= 0) {
		g->covered = p->g->covered;
	}
	paint->design = p->arms;
	p->draw(g, paint);
	if (p->save_top >= 0 && p->draw == draw_land) {
		save_land(p, t->rows, t->main);
	}
}

static void draw_band(void* data, int i)
{
	const Pass* p = (const Pass*) data;
	Tile t;

	if (p->prior) {
		if (!i) {
			p->prior(p->data);
			return;
		}
		i--;
	}
	if (p->ship) {
		if (!i) {
			life_ready(p->arms);
			return;
		}
		i--;
	}
	t = tile_at(p, i);
	if (p->draw && i < CACHED_BANDS) {
		gfx_reuse(band_gfx + i, p->g->im, town.zoom);
		draw_tile(p, &t, band_gfx + i, band_paint + i);
	}
	else if (p->draw) {
		Gfx g;
		ArmsPaint paint;

		memset(&paint, 0, sizeof(paint));
		gfx_begin(&g, p->g->im, town.zoom);
		draw_tile(p, &t, &g, &paint);
		gfx_end(&g);
		arms_end(&paint);
	}
	if (p->finish) {
		p->finish(p->data, t.rows);
	}
}

void (*scene_first_pass)(Job job, void* data, int count) = gfx_each;

static void pass(Pass* p, int top, int low, int units, int ship, void (*draw)(Gfx* g, ArmsPaint* paint))
{
	int jobs = 0;
	int k;
	int shore = (int) (WATER_Y * town.zoom);

	p->band = (int) (units * town.zoom);
	p->ship = ship;
	p->draw = draw;
	for (k = 0; k < (p->side ? 2 : 1); k++) {
		Box clip = k ? *p->side : p->g->clip;

		clip.y0 = top > clip.y0 ? top : clip.y0;
		clip.y1 = low < clip.y1 ? low : clip.y1;
		p->rows[k] = clip;
		if (!box_empty(&clip)) {
			jobs += (clip.y1 - clip.y0 + p->band - 1) / p->band;
		}
		if (!k) {
			p->split = jobs;
		}
	}
	/* Separate the reeds and heron from the swans and merchant ship. */
	p->pairs = 0;
	p->bank = (int) (BANK_X * town.zoom);
	if ((draw == draw_river || draw == draw_reflection) && p->split && p->rows[0].y1 > shore &&
		p->rows[0].x0 < p->bank && p->rows[0].x1 > p->bank) {
		int land = shore - p->rows[0].y0;

		p->pairs = p->split - (land > 0 ? land / p->band : 0);
	}
	/* A strip along the bottom has no land jobs. In that case the
	 * previous clip can finish alongside the water instead. */
	if (!jobs && !ship && draw == draw_land) {
		return;
	}
	/* Swans, ferry and reeds crowd the bottom two bands. Larger windows
	 * spent more time repeating the paths than they saved by sharing them. */
	p->quarters = 0;
	if (gfx_pool && p->pairs >= 2 && !p->rows[0].y0 && p->rows[0].y1 == p->g->im->h && p->g->im->w <= SCENE_W) {
		p->quarters = 2;
	}
	jobs += p->pairs + 2 * p->quarters + (ship != 0) + (p->prior != 0);
	if (ship) {
		scene_first_pass(draw_band, p, jobs);
	}
	else if (jobs) {
		gfx_each(draw_band, p, jobs);
	}
	p->prior = 0;
}

/* Only copy land the river can sample. Where the margins overlap,
 * divide the gap without reading another worker's unfinished clip. */
static void limit_saving(Pass* p, int first)
{
	const Box* clip = &p->g->clip;
	int margin = river_margin();
	int end = clip->x1 + margin;
	int width = p->g->im->w;

	p->save_side = first ? p->side->x1 + margin : 0;
	if (p->save_side > clip->x0) {
		p->save_side = clip->x0;
	}
	p->save_left = clip->x0 - margin;
	if (p->save_left < p->save_side) {
		p->save_left = p->save_side;
	}
	p->save_right = end < width ? end : width;
}

/* The lens needs the whole picture, so nothing is finished before. */
static void bend(Gfx* g, const Box* side)
{
	Box keep = g->clip;

	hole_bend(g);
	if (side) {
		g->clip = *side;
		hole_bend(g);
		g->clip = keep;
	}
}

void scene_live(
	Gfx* g,
	const Box* side,
	const Arms* arms,
	int first,
	void (*prior)(void*),
	SceneFinish finish,
	void* data
)
{
	int shore = (int) (WATER_Y * town.zoom);
	int lens = hole_pull() > 0;
	Pass p;

	if (first) {
		effects_ready(g->im->w);
		heavens_ready();
	}
	p.g = g;
	p.side = side;
	p.arms = arms;
	p.prior = prior;
	p.finish = 0;
	p.data = data;
	p.save_top = !lens && (first || prior) ? prepare_land(g, side, first, shore) : -1;
	if (p.save_top >= 0) {
		limit_saving(&p, first);
	}
	/* The bottom strip reflects land that is already finished. Draw its
	 * single band alongside the seal, then join before copying the overlap. */
	if (!first && !side && !lens && prior && !box_empty(&g->clip) && g->clip.y0 >= shore &&
		g->clip.y1 - g->clip.y0 <= (int) (2 * BAND_HEIGHT * town.zoom) && g->clip.x1 <= (int) (BANK_X * town.zoom)) {
		pass(&p, shore, g->im->h, 2 * BAND_HEIGHT, 0, draw_surface);
		if (finish) {
			finish(data, g->clip);
		}
		return;
	}
	/* The ship has its own buffer. Paint it alongside the land before drawing its reflection. */
	pass(&p, 0, shore, BAND_HEIGHT, first, draw_land);
	if (p.save_top >= 0) {
		p.finish = finish;
		pass(&p, 0, g->im->h, 2 * BAND_HEIGHT, 0, draw_reflection);
		return;
	}
	/* The water mirrors the finished land, and what floats covers both. */
	pass(&p, shore, g->im->h, BAND_HEIGHT, 0, draw_water);
	/* Finish each band as soon as its weather is drawn, unless the lens still needs the whole picture. */
	p.finish = lens ? 0 : finish;
	pass(&p, 0, g->im->h, 2 * BAND_HEIGHT, 0, draw_river);
	if (lens) {
		bend(g, side);
		if (finish) {
			p.finish = finish;
			pass(&p, 0, g->im->h, 2 * BAND_HEIGHT, 0, 0);
		}
	}
}

void passes_free(void)
{
	int i;

	for (i = 0; i < CACHED_BANDS; i++) {
		gfx_end(band_gfx + i);
		arms_end(band_paint + i);
	}
	image_free(&saved_land);
}
