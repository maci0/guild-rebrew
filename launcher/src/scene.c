#include "scene.h"

#include "birds.h"
#include "black_hole.h"
#include "dragon.h"
#include "effects.h"
#include "fall.h"
#include "fireworks.h"
#include "heavens.h"
#include "house_windows.h"
#include "life.h"
#include "passes.h"
#include "river.h"
#include "sound.h"
#include "sparks.h"
#include "town.h"
#include "weather.h"

#include <math.h>

#define SLICES_A_FRAME 40

static float hour_to;  /* the hour that town.hour runs to */
static double elapsed; /* seconds */
static float loud;     /* the volume */
static int hole_closed;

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

/* ---- Time ---- */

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

/* What the town sounds like at this hour. */
static void beds(void)
{
	float night = town.now.night;
	float hole = hole_pull();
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

/* A finger drawn through the river leaves a wake. */
static void wake(const Point* mouse)
{
	static Point last;
	float way = (float) fabs(mouse->x - last.x) + (float) fabs(mouse->y - last.y);

	if (scene_at(mouse->x, mouse->y) == ON_WATER && way > 1) {
		int n = (int) clampf(way / 7, 1, 9);
		int i;

		for (i = 0; i < n; i++) {
			float t = (float) (i + 1) / (float) n;

			river_touch(last.x + (mouse->x - last.x) * t, last.y + (mouse->y - last.y) * t, 0.8f);
		}
	}
	last = *mouse;
}

/* The letters change over fast: halfway they would sink into an evening sky. */
static void change_ink(float step)
{
	float to = town.now.night > 0.16f || town.dim > 0.3f || town.rain > 0.4f ? 1.0f : 0.0f;
	float most = step > 0 ? step * 1.8f : 1;

	town.ink += clampf(to - town.ink, -most, most);
}

void scene_step(float step, const Point* mouse)
{
	static const float depth[LAYERS] = {0, 2.2f, 4.6f, 8.6f};
	float lean = mouse ? clampf((mouse->x - 600) / 600, -1, 1) : 0.25f * (float) sin(town.seconds * 0.13f);
	int i;

	/* Small steps can be less than one float interval in a long session. */
	elapsed += step;
	town.seconds = (float) elapsed;
	for (i = 1; i < LAYERS; i++) {
		town.off[i] += (-lean * depth[i] - town.off[i]) * clampf(step * 4, 0, 1);
	}
	if (mouse && step > 0) {
		wake(mouse);
	}
	run_hours(step);
	life_step(step);
	effects_step(step);
	hole_closed |= heavens_step(step);
	beds();
	town_light(SLICES_A_FRAME);
	change_ink(step);
}

/* ---- What lies under the mouse ---- */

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
		dragon_summon();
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

/* ---- The fall ---- */

int scene_fall_open(void)
{
	return fall_open();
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
	if (hole_pull() <= 0 && end < g.clip.y1) {
		g.clip.y1 = end;
	}
	scene_live(&g, 0, arms, 1, 0, 0, 0);
	gfx_end(&g);
	fall_paint(frame, stage, down, dy);
}

void scene_fall_close(void)
{
	fall_close();
}

/* ---- For the rest of the window ---- */

void scene_hole(void)
{
	hole_summon();
}

int scene_lively(void)
{
	return town.dim > 0.02f || town.rain > 0.3f || hole_pull() > 0;
}

int scene_hole_closed(void)
{
	int closed = hole_closed;

	hole_closed = 0;
	return closed;
}

float scene_ink(void)
{
	return smooth(town.ink);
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
	passes_free();
	fall_close();
	town_free();
	life_free();
	heavens_free();
}
