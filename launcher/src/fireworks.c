#include "fireworks.h"

#include "arms_shapes.h"
#include "sound.h"
#include "sparks.h"

#include <math.h>
#include <string.h>

#define FINALE 2.3f      /* seconds before the end of the show */
#define SHOW_END (-1.6f) /* the last sparks fade in the dark */
#define LAMP_ROOM 150    /* from the moon to the middle of a burst */
#define SHAPE_POINTS 260 /* sparks that draw the charge of the arms */
#define MASK 90          /* side of the picture they are sampled from */

/* How a rocket bursts. */
enum {
	BURST_ARMS,
	BURST_BALL,
	BURST_RING,
	BURST_WILLOW
};

BurstLight burst_light;

static struct {
	float left;    /* seconds until the end */
	float big_x;   /* where the last charge of the arms bursts, */
	float big_age; /* and how long ago it rose */
	float rocket_in;
	int rockets;
	u32 color[3];
	Point shape[SHAPE_POINTS];
	int shape_points;
} show;

static int by_lamp(float x, float y)
{
	/* The sun has set for the show. */
	return town.moon && fabs(x - town.lamp_x) < LAMP_ROOM && fabs(y - town.lamp_y) < LAMP_ROOM;
}

/* Rises to `high` in `rise` seconds and bursts there. */
static void rocket(float x, float high, float rise, int style)
{
	float side = x < town.lamp_x ? -1.0f : 1.0f;
	Spark* s;

	/* No burst covers the moon. */
	if (by_lamp(x, high)) {
		x = town.lamp_x + side * LAMP_ROOM;
		if (x < 680 || x > 1160) {
			x = town.lamp_x - side * LAMP_ROOM;
		}
	}
	s = spark_new(
		SPARK_ROCKET,
		x,
		470,
		roll(-12, 12),
		(high - 470 - 30 * rise * rise) / rise,
		rise,
		2.2f,
		HEX(0xffe0a0)
	);

	sound_play(SOUND_ROCKET, 0.22f, sound_pan(x));
	s->tx = (float) style;
	show.rockets++;
}

/* The charge of the arms, drawn by its own points. */
static void burst_arms(float x, float y)
{
	int i;

	for (i = 0; i < show.shape_points; i++) {
		Spark* s = spark_new(
			SPARK_SHAPE,
			x,
			y,
			0,
			0,
			roll(2.5f, 3.3f),
			roll(1.8f, 2.6f),
			i % 9 ? show.color[2] : HEX(0xffffff)
		);

		s->tx = x + show.shape[i].x;
		s->ty = y + show.shape[i].y;
		s->vx = x;
		s->vy = y;
	}
}

static void burst_ball(float x, float y, u32 a, u32 b)
{
	int i;

	for (i = 0; i < 160; i++) {
		float t = roll(0, 2 * PI);
		float v = 150 * (float) sqrt(roll(0.02f, 1));

		spark_new(
			SPARK_BALL,
			x,
			y,
			v * (float) cos(t),
			v * (float) sin(t),
			roll(1.3f, 2.2f),
			roll(1.6f, 2.8f),
			i & 1 ? a : b
		);
	}
}

/* A ring around a small ball. */
static void burst_ring(float x, float y, u32 a, u32 b)
{
	int i;

	for (i = 0; i < 100; i++) {
		float t = (float) i * 2 * PI / 64;
		float v = i < 64 ? 138.0f : roll(10, 62);
		float tilt = i < 64 ? 0.55f : 1.0f;

		spark_new(
			SPARK_BALL,
			x,
			y,
			v * (float) cos(t),
			v * tilt * (float) sin(t),
			roll(1.3f, 1.8f),
			roll(1.8f, 2.6f),
			i < 64 ? a : b
		);
	}
}

/* Golden branches that sink slowly. */
static void burst_willow(float x, float y)
{
	int i;

	for (i = 0; i < 130; i++) {
		float t = roll(0, 2 * PI);
		float v = 112 * (float) sqrt(roll(0.1f, 1));

		spark_new(
			SPARK_BALL,
			x,
			y,
			v * (float) cos(t),
			v * (float) sin(t) - 14,
			roll(2.2f, 3.4f),
			roll(1.5f, 2.3f),
			HEX(0xffc24a)
		);
	}
}

void fireworks_burst(float x, float y, int style)
{
	u32 a = show.color[show.rockets % 3];
	u32 b = show.color[(show.rockets + 1) % 3];

	sound_play(SOUND_BURST, style == BURST_ARMS ? 0.6f : roll(0.25f, 0.42f), sound_pan(x));
	burst_light.power = 1;
	burst_light.at.x = x;
	burst_light.at.y = y;
	burst_light.color = a;
	switch (style) {
	case BURST_ARMS:
		burst_arms(x, y);
		break;
	case BURST_BALL:
		burst_ball(x, y, a, b);
		break;
	case BURST_RING:
		burst_ring(x, y, a, b);
		break;
	default:
		burst_willow(x, y);
		break;
	}
}

/* Samples the charge, then thins the points to the number of sparks. */
static void sample_charge(int charge)
{
	static u8 mask[MASK * MASK];
	Image blank = {0, 0, 0};
	Gfx g;
	int inside = 0;
	int i;

	image_new(&blank, MASK, MASK);
	memset(mask, 0, sizeof(mask));
	gfx_begin(&g, &blank, 1);
	charge_path(&g, charge, MASK / 2, MASK / 2, 42);
	gfx_mask(&g, mask, MASK, MASK);
	gfx_end(&g);
	image_free(&blank);
	for (i = 0; i < MASK * MASK; i++) {
		inside += mask[i] > 128;
	}
	show.shape_points = 0;
	for (i = 0; i < MASK * MASK && inside; i++) {
		if (mask[i] > 128 && roll(0, 1) * (float) inside < SHAPE_POINTS - 2 && show.shape_points < SHAPE_POINTS) {
			Point* p = show.shape + show.shape_points++;

			p->x = ((float) (i % MASK) - MASK / 2) * 1.75f;
			p->y = ((float) (i / MASK) - MASK / 2) * 1.75f;
		}
	}
}

void fireworks_start(const Arms* arms, float seconds)
{
	/* Fire shows the colors brighter than cloth does, and black as silver. */
	static const u32 fires[TINCTURES] =
		{HEX(0xffb52a), HEX(0xf2f4ff), HEX(0xff3b2a), HEX(0x3f86ff), HEX(0x3fe070), HEX(0xb9c6ff), HEX(0xc35cff)};

	show.left = seconds;
	show.rocket_in = 0.25f;
	show.rockets = 0;
	show.color[0] = fires[arms->tincture[0]];
	show.color[1] = fires[arms->tincture[1]];
	show.color[2] = fires[arms->charge_tincture];
	sample_charge(arms->charge);
}

/* ---- The course of the show ---- */

/* All together at the end: the charge in the free sky at the left, the rest beside it. */
static void finale(void)
{
	static const struct {
		short x, high, style;
	} last[5] = {
		{800, 240, BURST_ARMS},
		{1085, 250, BURST_BALL},
		{985, 200, BURST_RING},
		{930, 236, BURST_WILLOW},
		{1140, 214, BURST_WILLOW}
	};
	int i;

	for (i = 0; i < 5; i++) {
		if (!i || !by_lamp(last[i].x, last[i].high)) {
			rocket(last[i].x, last[i].high, i ? 1.15f : 1.0f, last[i].style);
		}
	}
}

/* Every seventh rocket carries the arms, which have the sky around them for themselves. */
static void next_rocket(void)
{
	int big = show.rockets % 7 == 2;
	float x = big ? (show.rockets & 8 ? 1080.0f : 800.0f) + roll(-8, 8) : roll(690, 1150);
	float high = big ? 236 : roll(196, 330);

	if (big) {
		show.big_x = x;
		show.big_age = 0;
	}
	else if (show.big_age < 3.6f && fabs(x - show.big_x) < 150) {
		x = show.big_x < 940 ? roll(960, 1150) : roll(690, 910);
	}
	rocket(x, high, big ? 1.05f : roll(0.75f, 1), big ? BURST_ARMS : BURST_BALL + show.rockets % 3);
	show.rocket_in = big ? 1.4f : roll(0.16f, 0.42f);
}

void fireworks_step(float step)
{
	int on = show.left > SHOW_END;
	int last;

	town.curtain = toward(town.curtain, on ? 1.0f : 0.0f, step * 1.7f);
	show.big_age += step;
	town.dim = toward(town.dim, on ? 0.78f * (1 - town.now.night * 0.85f) : 0, step * 1.5f);
	if (!on) {
		return;
	}
	last = show.left > FINALE && show.left - step <= FINALE;
	show.left -= step;
	show.rocket_in -= step;
	if (last) {
		finale();
	}
	else if (show.rocket_in < 0 && show.left > FINALE + 0.4f) {
		next_rocket();
	}
}
