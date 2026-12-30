#include "sparks.h"

#include "fireworks.h"
#include "light.h"

#include <math.h>
#include <string.h>

#define SPARKS 1500

static struct {
	Spark spark[SPARKS];
	int next;
	u16 visible[SPARK_LAYERS][SPARKS];
	int visible_count[SPARK_LAYERS];
	int over_charter;
	int changed;
	int alive;
	u32 dice;
} sparks;

float roll(float low, float high)
{
	if (!sparks.dice) {
		sparks.dice = 20021004u;
	}
	return rnd_float(&sparks.dice, low, high);
}

Spark* spark_new(int kind, float x, float y, float vx, float vy, float span, float size, u32 color)
{
	Spark* s = sparks.spark + sparks.next;

	sparks.changed = 1;
	sparks.alive = 1;
	sparks.next = (sparks.next + 1) % SPARKS;
	s->kind = kind;
	s->x = x;
	s->y = y;
	s->vx = vx;
	s->vy = vy;
	s->tx = x;
	s->ty = y;
	s->age = 0;
	s->span = span;
	s->size = size;
	s->color = color;
	return s;
}

static int over_charter(int kind)
{
	return kind == SPARK_GOLD || kind == SPARK_STREAM || kind == SPARK_EMBER;
}

void sparks_gold(float x, float y, int count, float speed)
{
	int i;

	for (i = 0; i < count; i++) {
		float t = roll(0, 2 * PI);
		float v = speed * (float) sqrt(roll(0.02f, 1));

		spark_new(
			SPARK_GOLD,
			x,
			y,
			v * (float) cos(t),
			v * (float) sin(t) - speed * 0.3f,
			roll(0.5f, 1.2f),
			roll(1.2f, 2.6f),
			color_mix(HEX(0xffb52e), HEX(0xfff2b8), roll(0, 1))
		);
	}
}

void sparks_stream(float x0, float y0, float x1, float y1, u32 color)
{
	int i;

	for (i = 0; i < 26; i++) {
		Spark* s = spark_new(
			SPARK_STREAM,
			x0,
			y0,
			x0 + roll(-3, 3),
			y0 + roll(-3, 3),
			0.62f + roll(0, 0.16f),
			roll(1.4f, 2.8f),
			color
		);

		s->tx = x1 + roll(-2, 2);
		s->ty = y1 + roll(-2, 2);
		s->age = -0.012f * (float) i;
	}
}

void sparks_ember(float x, float y)
{
	spark_new(
		SPARK_EMBER,
		x,
		y,
		roll(-9, 9),
		roll(-34, -14),
		roll(0.8f, 1.7f),
		roll(1, 2.1f),
		color_mix(HEX(0xff7a2a), HEX(0xffd070), roll(0, 1))
	);
}

/* ---- Motion ---- */

/* How far a spark of a shape has flown at an age, 0 to 1. */
static float flown(float age)
{
	float t = 1 - clampf(age / 0.75f, 0, 1);

	return 1 - t * t * t;
}

static void fly(Spark* s, float step)
{
	s->x += s->vx * step;
	s->y += s->vy * step;
}

/* The air slows a spark down while it falls. */
static void fly_through_air(Spark* s, float drag, float weight, float step)
{
	float keep = 1 - drag * step;

	s->vx *= keep;
	s->vy = s->vy * keep + weight * step;
	fly(s, step);
}

/* A spark of the arms: vx and vy hold the middle of the burst, tx and ty its place in the shape. */
static void fly_to_shape(Spark* s)
{
	float t = flown(s->age);
	float fall = s->age > 1.5f ? (s->age - 1.5f) * (s->age - 1.5f) * 11 : 0;

	s->x = s->vx + (s->tx - s->vx) * t;
	s->y = s->vy + (s->ty - s->vy) * t + fall;
}

/* A spark of a stream: vx and vy hold its start, tx and ty its end. */
static void fly_in_stream(Spark* s)
{
	float t = smooth(clampf(s->age / s->span, 0, 1));
	float bend = (s->tx - s->vx) * 0.16f - 26;

	s->x = s->vx + (s->tx - s->vx) * t;
	s->y = s->vy + (s->ty - s->vy) * t + bend * 4 * t * (1 - t);
}

/* A rocket leaves a trail and bursts at the end. */
static void fly_rocket(Spark* s, float step)
{
	fly(s, step);
	s->vy += 60 * step;
	spark_new(
		SPARK_BALL,
		s->x + roll(-0.8f, 0.8f),
		s->y + 3,
		roll(-6, 6),
		roll(8, 26),
		roll(0.2f, 0.5f),
		1.4f,
		HEX(0xffb860)
	);
	if (s->age >= s->span) {
		fireworks_burst(s->x, s->y, (int) s->tx);
	}
}

void sparks_step(float step)
{
	int i;

	if (!sparks.alive) {
		return;
	}
	sparks.changed = 1;
	for (i = 0; i < SPARKS; i++) {
		Spark* s = sparks.spark + i;

		if (s->age >= s->span) {
			continue;
		}
		s->age += step;
		if (s->age < 0) {
			continue;
		}
		switch (s->kind) {
		case SPARK_BALL:
			fly_through_air(s, 1.5f, 26, step);
			break;
		case SPARK_SHAPE:
			fly_to_shape(s);
			break;
		case SPARK_ROCKET:
			fly_rocket(s, step);
			break;
		case SPARK_GOLD:
			fly_through_air(s, 2.4f, 70, step);
			break;
		case SPARK_STREAM:
			fly_in_stream(s);
			break;
		case SPARK_EMBER:
			s->x += (s->vx + 9 * (float) sin(s->age * 6 + s->size * 9)) * step;
			s->y += s->vy * step;
			break;
		default: /* a drop of water */
			s->vy += 210 * step;
			fly(s, step);
			break;
		}
	}
}

/* ---- Drawing ---- */

/* A spark of the fireworks with its trail. */
static void fire(Gfx* g, const Spark* s, float power)
{
	float young = 1 - clampf(s->age / 0.5f, 0, 1);
	float back = s->kind == SPARK_BALL ? 0.024f * s->span : 0.035f;
	int i;

	for (i = s->span > 0.6f ? 5 : 0; i > 0; i--) {
		float x = s->x - s->vx * back * (float) i;
		float y = s->y - s->vy * back * (float) i;

		if (s->kind == SPARK_SHAPE) {
			float t = flown(s->age) - flown(s->age - back * (float) i);

			if (s->age > 0.8f) {
				break;
			}
			x = s->x - (s->tx - s->vx) * t;
			y = s->y - (s->ty - s->vy) * t;
		}
		light_spot(
			g,
			x,
			y,
			s->size * (1.1f - 0.12f * (float) i),
			s->color,
			power * (0.95f - 0.15f * (float) i),
			LIGHT_LIFT
		);
	}
	light_glow(g, s->x, s->y, s->size * 4, s->color, (0.10f + 0.12f * young) * power);
	light_spot(
		g,
		s->x,
		s->y,
		s->size * 1.35f,
		color_mix(s->color, HEX(0xffffff), 0.28f + 0.6f * young),
		1.25f * power,
		LIGHT_LIFT
	);
}

void sparks_ready(void)
{
	static const u8 layer_of[] = {
		SPARK_SKY_LAYER,
		SPARK_SKY_LAYER,
		SPARK_SKY_LAYER,
		SPARK_CHARTER_LAYER,
		SPARK_CHARTER_LAYER,
		SPARK_RAIN_LAYER,
		SPARK_EMBER_LAYER
	};
	int i;

	if (!sparks.changed) {
		return;
	}
	sparks.changed = 0;
	memset(sparks.visible_count, 0, sizeof(sparks.visible_count));
	sparks.over_charter = 0;
	sparks.alive = 0;
	for (i = 0; i < SPARKS; i++) {
		const Spark* s = sparks.spark + i;

		if (s->age < s->span) {
			sparks.alive = 1;
			sparks.over_charter |= over_charter(s->kind);
			if (s->age >= 0) {
				int layer = layer_of[s->kind];

				sparks.visible[layer][sparks.visible_count[layer]++] = (u16) i;
			}
		}
	}
}

void sparks_draw(Gfx* g, int layer)
{
	int j;

	for (j = 0; j < sparks.visible_count[layer]; j++) {
		int i = sparks.visible[layer][j];
		const Spark* s = sparks.spark + i;
		float left;
		float power;

		left = 1 - s->age / s->span;
		power = left > 0.4f ? 1 : left / 0.4f;
		if (s->kind == SPARK_BALL || s->kind == SPARK_SHAPE) {
			/* They crackle as they die. */
			power *= 0.72f + 0.28f * (float) sin(s->age * 31 + (float) i);
			fire(g, s, power);
			continue;
		}
		light_glow(g, s->x, s->y, s->size * 3.4f, s->color, 0.34f * power);
		light_glow(g, s->x, s->y, s->size * 1.25f, color_mix(s->color, HEX(0xffffff), 0.5f), power);
	}
}

void sparks_over_charter(Gfx* g)
{
	sparks_ready();
	sparks_draw(g, SPARK_CHARTER_LAYER);
	sparks_draw(g, SPARK_EMBER_LAYER);
}

int sparks_charter_alive(void)
{
	sparks_ready();
	return sparks.over_charter;
}
