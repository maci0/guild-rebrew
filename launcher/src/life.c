#include "life.h"

#include "bank.h"
#include "birds.h"
#include "ferry.h"
#include "fish.h"
#include "house_windows.h"
#include "people.h"
#include "rings.h"
#include "river.h"
#include "ship.h"
#include "sound.h"
#include "sparks.h"
#include "street.h"
#include "waterfowl.h"

#include <math.h>

/* ---- What stands on each layer ---- */

/* A moving thing stands on a layer of the town and shifts with it. */
static void on_layer(Gfx* g, int layer)
{
	gfx_translate(g, town.off[layer], 0);
}

void life_hills(Gfx* g)
{
	Matrix keep = g->m;

	on_layer(g, LAYER_HILLS);
	mill_draw(g);
	windows_draw(g, LAYER_HILLS);
	g->m = keep;
}

void life_back(Gfx* g)
{
	Matrix keep = g->m;

	on_layer(g, LAYER_BACK);
	bells_draw(g);
	clock_draw(g);
	windows_draw(g, LAYER_BACK);
	procession_draw(g, LAYER_BACK);
	glints_draw(g);
	smoke_draw(g, LAYER_BACK);
	birds_draw(g);
	cat_draw(g);
	g->m = keep;
}

void life_front(Gfx* g, ArmsPaint* paint)
{
	Matrix keep = g->m;

	on_layer(g, LAYER_FRONT);
	smoke_draw(g, LAYER_FRONT);
	laundry_draw(g);
	windows_draw(g, LAYER_FRONT);
	banner_draw(g, paint);
	arms_banner(g, paint, town.flag.x, town.flag.y, 33, 21, town.seconds * 3.1f, cloth_light());
	lanterns_draw(g);
	procession_draw(g, LAYER_FRONT);
	people_draw(g, paint);
	coins_draw(g);
	doves_draw(g);
	g->m = keep;
}

void life_river(Gfx* g)
{
	if (seen(g, 0, WATER_Y, SCENE_W, SCENE_H - WATER_Y)) {
		rings_draw(g);
	}
	ship_draw(g);
	pier_draw(g);
	fish_draw(g);
	/* The lantern of the ferry is the highest point of the rest. */
	if (g->clip.y1 > (FERRY_Y - 41) * town.zoom) {
		swans_draw(g);
		ferry_draw(g);
		mallard_draw(g);
	}
}

void life_bank(Gfx* g)
{
	bank_draw(g);
}

/* ---- Clicks ---- */

static int ship_at(float x, float y)
{
	int hull = fabs(x - SHIP_X) < 58 && y > 546 && y < 591;
	int sail = fabs(x - SHIP_X) < 30 && y > 488 && y <= 546;
	int pennant = x > SHIP_X - 6 && x < SHIP_X + 40 && y > 456 && y < 489;

	return hull || sail || pennant;
}

int life_at(float x, float y)
{
	if (ship_at(x, y)) {
		return ON_SHIP;
	}
	if (y <= WATER_Y + 3) {
		return cat_at(x, y) ? ON_CAT : chimney_at(x, y) >= 0 ? ON_CHIMNEY : ON_NOTHING;
	}
	if (heron_at(x, y)) {
		return ON_HERON;
	}
	if (reeds_at(x, y)) {
		return ON_REEDS;
	}
	if (y > FERRY_Y - 23 && y < FERRY_Y + 8 && fabs(x - ferry_x(town.seconds)) < 28) {
		return ON_BOAT;
	}
	if (y > DUCK_Y - 25 && y < DUCK_Y + 7 && fabs(x - duck_x(town.seconds)) < 24) {
		return ON_DUCK;
	}
	if (y > 635 && y < 683 && swan_at(x, y) >= 0) {
		return ON_SWAN;
	}
	if (fish_at(x, y)) {
		return ON_FISH;
	}
	if (y < 578 && fabs(x - PIER_X) < 49) {
		return ON_NOTHING;
	}
	return ON_WATER;
}

void life_click(int what, float x, float y)
{
	float pan = sound_pan(x);
	int i;

	switch (what) {
	case ON_FISH:
		fish_gild();
		sparks_gold(x, y, 18, 52);
		sound_play(SOUND_STAR, 0.48f, pan);
		break;
	case ON_WINDOW:
		windows_knock(x, y);
		sound_play(SOUND_CHIME, 0.42f, pan);
		break;
	case ON_SHIP:
		sound_play(ship_furl() ? SOUND_CRANE : SOUND_UNROLL, 0.52f, pan);
		rings_add(SHIP_X + 48, 591);
		break;
	case ON_CAT:
		cat_leap();
		sound_play(SOUND_CAT, 0.7f, pan);
		break;
	case ON_GATE:
		gate_spill();
		sparks_gold(x, y, 24, 72);
		sound_play(SOUND_CHEST, 0.7f, pan);
		break;
	case ON_CLOCK:
		clock_spin();
		sound_play(SOUND_CHIME, 0.62f, pan);
		break;
	case ON_REEDS:
		meadow_stir(x, y);
		sound_play(SOUND_LEAF, 0.54f, pan);
		break;
	case ON_CHIMNEY:
		i = chimney_at(x, y);
		if (i >= 0) {
			chimney_heart(i);
			sound_play(SOUND_SMITH, 0.42f, pan);
		}
		break;
	case ON_WATER:
		river_splash(x, y);
		rings_add(x, y);
		break;
	case ON_DUCK:
		duck_call();
		sound_play(SOUND_QUACK, 0.72f, pan);
		river_touch(duck_x(town.seconds), DUCK_Y, 2);
		rings_add(duck_x(town.seconds), DUCK_Y);
		break;
	case ON_SWAN:
		i = swan_at(x, y);
		if (i >= 0) {
			swan_call(i);
			sound_play(SOUND_GOOSE, 0.5f, pan);
			river_touch(swan_x(i, town.seconds), swan_y(i, town.seconds), 2);
			rings_add(swan_x(i, town.seconds), swan_y(i, town.seconds));
		}
		break;
	case ON_HERON:
		heron_strike();
		break;
	case ON_BOAT:
		ferry_hurry();
		river_splash(ferry_x(town.seconds) + 18, FERRY_Y + 4);
		rings_add(ferry_x(town.seconds) + 18, FERRY_Y + 4);
		break;
	case ON_CRANE:
		if (crane_call()) {
			sound_play(SOUND_CRANE, 0.42f, pan);
		}
		break;
	case ON_MILL:
		mill_gust();
		sound_play(SOUND_SLIDE, 0.38f, pan);
		break;
	default:
		break;
	}
}

/* ---- Time ---- */

/* A smith works by day, and a goose calls now and then. */
static void noises(float step)
{
	static float smith_in = 9;
	static float goose_in = 21;
	static int blows;

	smith_in -= step;
	if (smith_in < 0) {
		blows = blows > 0 ? blows - 1 : 5;
		smith_in = blows ? 0.62f : 11 + (float) fmod(town.seconds * 7.3f, 14);
		if (town.now.night < 0.3f && town.rain < 0.3f) {
			sound_play(SOUND_SMITH, blows % 3 ? 0.07f : 0.1f, 0.35f);
		}
	}
	goose_in -= step;
	if (goose_in < 0) {
		goose_in = 26 + (float) fmod(town.seconds * 5.1f, 30);
		if (town.now.night < 0.5f) {
			sound_play(SOUND_GOOSE, 0.13f, 0.1f);
		}
	}
}

void life_wake(float seconds)
{
	waterfowl_wake(seconds);
	ferry_wake(seconds);
}

/* The heron moves before the fish, which it can scare up. */
void life_step(float step)
{
	ship_step(step);
	noises(step);
	rings_step(step);
	waterfowl_step(step);
	windows_step(step);
	street_step(step);
	ferry_step(step);
	bank_step(step);
	birds_step(step);
	fish_step(step);
}

void life_ready(const Arms* arms)
{
	ship_ready(arms);
}

void life_free(void)
{
	ship_free();
}
