#include "scene.h"

#include "birds.h"
#include "effects.h"
#include "fireworks.h"
#include "heavens.h"
#include "house_windows.h"
#include "life.h"
#include "river.h"
#include "sound.h"
#include "sparks.h"
#include "town.h"
#include "weather.h"

#include <math.h>
#include <string.h>

#define SLICES_A_FRAME 40

static float hour_to;
static double elapsed;
static float loud;
static int hole_closed;

/* Lets the hours run until it is as late as it should be. */
static void run_hours(float step)
{
	float way = (float) fmod(hour_to - town.hour + 48, 24);
	float speed;

	if (way > 12) {
		way -= 24;
	}
	speed = (float) fabs(way) * 1.7f + 0.25f;
	if ((float) fabs(way) <= speed * step || step <= 0) {
		town.hour = hour_to;
		return;
	}
	town.hour = (float) fmod(town.hour + (way > 0 ? speed : -speed) * step + 24, 24);
}

void scene_paint(float zoom, float hour, int season)
{
	int first = town.zoom != zoom;

	town.season = season;
	town.zoom = zoom;
	town.moving = 1;
	hour_to = hour;
	if (first) {
		town.hour = hour;
	}
	town_fit();
}

void scene_title(const Image* title, float x, float y)
{
	town.title = title;
	town.title_at.x = x;
	town.title_at.y = y;
}

void scene_bells(void)
{
	doves_release();
}

void scene_clock(int hour, int minute)
{
	town.clock_hour = hour;
	town.clock_minute = minute;
}

/* What the town sounds like at this hour. */
static void beds(void)
{
	float night = town.now.night;
	float hole = heavens_pull();
	float air = loud * (1 - 0.85f * hole);

	sound_bed(SOUND_DAY, 0.34f * (1 - night) * (1 - town.rain * 0.8f) * air);
	sound_bed(SOUND_NIGHT, 0.42f * night * (1 - town.rain * 0.8f) * air);
	sound_bed(SOUND_RAIN, 0.42f * town.rain * air);
	sound_bed(SOUND_WIND, (0.07f + 0.25f * town.rain + (town.season == WINTER ? 0.12f : 0.0f)) * air);
	sound_bed(SOUND_LUTE, 0.17f * (1 - town.rain * 0.5f) * (1 - town.dim * 0.7f) * air);
	sound_bed(SOUND_HOLE, 0.9f * hole);
}

void scene_sound(float volume)
{
	loud = volume;
	beds();
}

void scene_step(float step, const Point* mouse)
{
	static const float depth[LAYERS] = {0, 2.2f, 4.6f, 8.6f};
	static Point last;
	float lean = mouse ? clampf((mouse->x - 600) / 600, -1, 1) : 0.25f * (float) sin(town.seconds * 0.13f);
	int i;

	/* Small steps can be less than one float interval in a long session. */
	elapsed += step;
	town.seconds = (float) elapsed;
	for (i = 1; i < LAYERS; i++) {
		town.off[i] += (-lean * depth[i] - town.off[i]) * clampf(step * 4, 0, 1);
	}
	if (mouse && step > 0) {
		float way = (float) fabs(mouse->x - last.x) + (float) fabs(mouse->y - last.y);

		/* A finger drawn through the river leaves a wake. */
		if (scene_at(mouse->x, mouse->y) == ON_WATER && way > 1) {
			int n = (int) clampf(way / 7, 1, 9);

			for (i = 0; i < n; i++) {
				float t = (float) (i + 1) / (float) n;

				river_touch(last.x + (mouse->x - last.x) * t, last.y + (mouse->y - last.y) * t, 0.8f);
			}
		}
		last = *mouse;
	}
	run_hours(step);
	life_step(step);
	effects_step(step);
	hole_closed |= heavens_step(step);
	beds();
	town_light(SLICES_A_FRAME);
	/* The letters change over fast: halfway they would sink into an evening sky. */
	{
		float to = town.now.night > 0.16f || town.dim > 0.3f || town.rain > 0.4f ? 1.0f : 0.0f;
		float most = step > 0 ? step * 1.8f : 1;

		town.ink += clampf(to - town.ink, -most, most);
	}
}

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

/* Each band owns its path and coverage buffers until the pass joins. */
#define CACHED_BANDS 48
#define BAND_HEIGHT 24
#define BANK_X 930
static Gfx band_gfx[CACHED_BANDS];
static ArmsPaint band_paint[CACHED_BANDS];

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

static void draw_band(void* data, int i)
{
	const Pass* p = (const Pass*) data;
	Gfx local;
	ArmsPaint spare;
	ArmsPaint* paint;
	Gfx* g;
	Box rows;
	int index;
	int band;
	int above = 0;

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
	/* The busiest bands start first. Paired jobs paint opposite sides of
	 * the river, each with its own path and coverage buffers. */
	if (i < 4 * p->quarters) {
		band = i / 4;
	}
	else {
		int tile = i - 2 * p->quarters;

		band = tile < 2 * p->pairs ? tile / 2 : tile - p->pairs;
	}
	rows = p->rows[band >= p->split];
	index = band >= p->split ? band - p->split : band;
	if (band < p->split && (p->draw == draw_river || p->draw == draw_reflection || p->draw == draw_land)) {
		index = p->split - 1 - band;
	}
	if (band < p->pairs) {
		if (i & 1) {
			rows.x0 = p->bank;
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
			above = middle - rows.y0;
			rows.y0 = middle;
		}
		else {
			rows.y1 = middle;
		}
	}
	if (p->draw) {
		if (i < CACHED_BANDS) {
			g = band_gfx + i;
			paint = band_paint + i;
			gfx_reuse(g, p->g->im, town.zoom);
		}
		else {
			g = &local;
			paint = &spare;
			memset(paint, 0, sizeof(*paint));
			gfx_begin(g, p->g->im, town.zoom);
		}
		g->clip = rows;
		g->rows_above = above;
		if (p->draw == draw_land && p->g->covered && heavens_pull() <= 0) {
			g->covered = p->g->covered;
		}
		if (band < p->pairs && (i & 1)) {
			g->prefix = rows.x0 - p->rows[0].x0;
		}
		paint->design = p->arms;
		p->draw(g, paint);
		if (p->save_top >= 0 && p->draw == draw_land) {
			save_land(p, rows, band < p->split);
		}
		if (g == &local) {
			gfx_end(g);
			arms_end(paint);
		}
	}
	if (p->finish) {
		p->finish(p->data, rows);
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
	int lens = heavens_pull() > 0;
	Pass p;

	if (first) {
		effects_ready(g->im->w);
		heavens_ready();
	}
	p.save_top = !lens && (first || prior) ? prepare_land(g, side, first, shore) : -1;
	if (p.save_top >= 0) {
		int margin = river_margin();
		int end = g->clip.x1 + margin;

		/* Only copy land the river can sample. Where the margins overlap,
		 * divide the gap without reading another worker's unfinished clip. */
		p.save_side = first ? side->x1 + margin : 0;
		if (p.save_side > g->clip.x0) {
			p.save_side = g->clip.x0;
		}
		p.save_left = g->clip.x0 - margin;
		if (p.save_left < p.save_side) {
			p.save_left = p.save_side;
		}
		p.save_right = end < g->im->w ? end : g->im->w;
	}
	p.g = g;
	p.side = side;
	p.arms = arms;
	p.prior = prior;
	p.finish = 0;
	p.data = data;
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
		heavens_lens(g);
		if (side) {
			Box keep = g->clip;

			g->clip = *side;
			heavens_lens(g);
			g->clip = keep;
		}
		if (finish) {
			p.finish = finish;
			pass(&p, 0, g->im->h, 2 * BAND_HEIGHT, 0, 0);
		}
	}
}

int scene_at(float x, float y)
{
	float dx = x - town.lamp_x;
	float dy = y - town.lamp_y;
	int what;

	if (x >= 640 && y < 330) {
		what = heavens_at(x, y);
		if (what != ON_NOTHING) {
			return what;
		}
	}
	if (dx * dx + dy * dy < 46 * 46) {
		return ON_LIGHT;
	}
	if (x < 640) {
		return ON_NOTHING;
	}
	what = life_at(x, y);
	if (what != ON_NOTHING || y > WATER_Y + 3) {
		return what;
	}
	dx = x - town.mill.x - town.off[LAYER_HILLS];
	dy = y - town.mill.y;
	if (dx * dx + dy * dy < 34 * 34) {
		return ON_MILL;
	}
	if (x > 1080 && x < 1194 && y > 430 && y < 565) {
		return ON_CRANE;
	}
	dx = x - town.off[LAYER_FRONT];
	if ((fabs(dx - 1063) < 14 && y > 465 && y < 515) ||
		(dx > town.flag.x - 4 && dx < town.flag.x + 38 && y > town.flag.y - 5 && y < town.flag.y + 27)) {
		return ON_BANNER;
	}
	if (fabs(dx - 1062) < 15 && y > 518 && y < 558) {
		return ON_GATE;
	}
	if (fabs(x - town.clock.x - town.off[LAYER_BACK]) < 14 && fabs(y - town.clock.y) < 14) {
		return ON_CLOCK;
	}
	if (x - town.off[LAYER_HILLS] > 1096 && y > 252 && y < 344) {
		return ON_CASTLE;
	}
	if (x > 878 && x < 992 && y > 190 && y < 400) {
		return ON_CHURCH;
	}
	if (y >= 330 && town.now.night > 0.3f && window_at(x, y)) {
		return ON_WINDOW;
	}
	return y > 176 && y < 330 ? ON_CLOUD : ON_NOTHING;
}

void scene_click(int what, float x, float y, const Arms* arms)
{
	switch (what) {
	case ON_COMET:
	case ON_DRAGON:
		heavens_click(what, x);
		break;
	case ON_CASTLE:
		heavens_dragon();
		sparks_gold(x, y, 25, 68);
		break;
	case ON_CLOUD:
		weather_shower();
		break;
	case ON_CHURCH:
		doves_release();
		break;
	case ON_BANNER:
		sparks_gold(x, y, 35, 110);
		fireworks_start(arms, 6);
		break;
	default:
		life_click(what, x, y);
		break;
	}
}

void scene_celebrate(const Arms* arms, float seconds)
{
	doves_release();
	fireworks_start(arms, seconds);
}

float scene_ink(void)
{
	return smooth(town.ink);
}

int scene_fall_open(void)
{
	return heavens_open();
}

void scene_fall(Image* frame, Image* stage, const Arms* arms, float down)
{
	int dy = (int) (down * town.zoom);
	int band = (int) (2 * BAND_HEIGHT * town.zoom);
	int end = (frame->h - dy + band - 1) / band * band;
	Gfx g;

	/* Finish the last visible band so lights just below the window still reach it.
	 * The lens can sample even farther down. */
	gfx_begin(&g, stage, town.zoom);
	if (heavens_pull() <= 0 && end < g.clip.y1) {
		g.clip.y1 = end;
	}
	scene_live(&g, 0, arms, 1, 0, 0, 0);
	gfx_end(&g);
	heavens_fall(frame, stage, down, dy);
}

void scene_fall_close(void)
{
	heavens_close();
}

void scene_hole(void)
{
	heavens_hole();
}

int scene_lively(void)
{
	return town.dim > 0.02f || town.rain > 0.3f || heavens_pull() > 0;
}

int scene_hole_closed(void)
{
	int closed = hole_closed;

	hole_closed = 0;
	return closed;
}

float scene_gloom(void)
{
	float night = clampf(town.now.night * 1.1f, 0, 1);
	float dark = town.dim > town.rain * 0.3f ? town.dim : town.rain * 0.3f;

	return night > dark ? night : dark;
}

float scene_flash(void)
{
	return effects_flash();
}

void scene_free(void)
{
	int i;

	for (i = 0; i < CACHED_BANDS; i++) {
		gfx_end(band_gfx + i);
		arms_end(band_paint + i);
	}
	image_free(&saved_land);
	town_free();
	life_free();
	heavens_free();
}
