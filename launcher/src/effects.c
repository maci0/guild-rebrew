#include "effects.h"

#include "heavens.h"
#include "life.h"
#include "sound.h"

#include <emmintrin.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define SPARKS 1500
#define WAKE_HZ 60
#define WAVE_HZ 50
#define DROPS 520
#define FLAKES 190
#define FINALE 2.3f      /* seconds before the end of the show */
#define SHOW_END (-1.6f) /* the last sparks fade in the dark */
#define LAMP_ROOM 150    /* from the moon to the middle of a burst */
/* Cells of the river surface: 3 units wide and 1 unit deep, so round waves look flat. */
#define POOL_W 402
#define POOL_H 158

enum {
	SPARK_BALL,
	SPARK_SHAPE,
	SPARK_ROCKET,
	SPARK_GOLD,
	SPARK_STREAM,
	SPARK_DROP,
	SPARK_EMBER
};

enum {
	SPARK_SKY_LAYER,
	SPARK_CHARTER_LAYER,
	SPARK_RAIN_LAYER,
	SPARK_EMBER_LAYER,
	SPARK_LAYERS
};

typedef struct {
	float x, y;
	float vx, vy;
	float tx, ty; /* where a shape or a stream leads */
	float age, span;
	float size;
	u32 color;
	int kind;
} Spark;

static struct {
	Spark spark[SPARKS];
	int next;
	u16 visible[SPARK_LAYERS][SPARKS];
	int visible_count[SPARK_LAYERS];
	int charter_sparks;
	int sparks_changed;
	int sparks_alive;
	u32 dice;
	float pool[2][POOL_H][POOL_W];
	int front;
	double wake_due; /* fractional wake ticks */
	double wake_time;
	int wave_phase;
	u32 rain_seed;
	unsigned char stirred[POOL_H];
	int ripples_dirty;
	int water_left[POOL_H];
	int water_right[POOL_H];
	/* Fireworks. */
	float show;
	float show_age;
	float curtain; /* 1 while the sun and the clouds make room for the show */
	float big_x;   /* where the last charge of the arms bursts, */
	float big_age; /* and how long ago it rose */
	float rocket_in;
	int rockets;
	u32 color[3];
	Point shape[260];
	int shape_points;
	Point flash_at;
	u32 flash_color;
	float flash;
	/* Weather. */
	float shower;
	float rainbow;
	float bolt;
	float bolt_in;
	float thunder; /* seconds until it is heard */
	float bolt_x;
	float star;
	float star_in;
	Point star_at;
} fx;

static float roll(float low, float high)
{
	if (!fx.dice) {
		fx.dice = 20021004u;
	}
	return rnd_float(&fx.dice, low, high);
}

/* ---- Light ---- */

static u32 brighter(u32 d, u32 r, u32 g, u32 b)
{
	r += d >> 16 & 255;
	g += d >> 8 & 255;
	b += d & 255;
	return (d & 0xff000000u) | (r > 255 ? 255 : r) << 16 | (g > 255 ? 255 : g) << 8 | (b > 255 ? 255 : b);
}

/* Adds light, or with `keep` only lifts the pixels to it, so that lights that overlap keep their color. */
static void light_up(Gfx* g, float x, float y, float r, u32 color, float power, int keep)
{
	const Matrix* m = &g->m;
	float px = x * m->a + y * m->c + m->e;
	float py = x * m->b + y * m->d + m->f;
	float pr = r * gfx_zoom(g);
	Box b = box_cut(box_make((int) (px - pr), (int) (py - pr), (int) (px + pr) + 2, (int) (py + pr) + 2), g->clip);
	float cr = (float) (color >> 16 & 255) * power;
	float cg = (float) (color >> 8 & 255) * power;
	float cb = (float) (color & 255) * power;
	float k;
	__m128 light;
	const __m128 zero = _mm_setzero_ps();
	const __m128 one = _mm_set1_ps(1);
	const __m128 half = _mm_set1_ps(0.5f);
	const __m128i empty = _mm_setzero_si128();
	int i;
	int j;

	if (pr < 0.5f || power <= 0.004f || box_empty(&b)) {
		return;
	}
	k = 1 / (pr * pr);
	light = _mm_set_ps(0, cr, cg, cb);
	for (j = b.y0; j < b.y1; j++) {
		u32* o = g->im->px + j * g->im->w;
		float dy = (float) j + 0.5f - py;
		__m128 yy = _mm_set1_ps(dy * dy);

		for (i = b.x0; i + 4 <= b.x1; i += 4) {
			__m128 xx = _mm_cvtepi32_ps(_mm_set_epi32(i + 3, i + 2, i + 1, i));
			__m128 f;
			__m128i blue;
			__m128i green;
			__m128i red;
			__m128i bg;
			__m128i ra;
			__m128i add;
			__m128i current;

			xx = _mm_sub_ps(_mm_add_ps(xx, half), _mm_set1_ps(px));
			f = _mm_sub_ps(one, _mm_mul_ps(_mm_add_ps(_mm_mul_ps(xx, xx), yy), _mm_set1_ps(k)));
			if (!_mm_movemask_ps(_mm_cmpgt_ps(f, zero))) {
				continue;
			}
			f = _mm_max_ps(f, zero);
			f = _mm_mul_ps(f, f);
			blue = _mm_cvttps_epi32(_mm_mul_ps(_mm_set1_ps(cb), f));
			green = _mm_cvttps_epi32(_mm_mul_ps(_mm_set1_ps(cg), f));
			red = _mm_cvttps_epi32(_mm_mul_ps(_mm_set1_ps(cr), f));
			bg = _mm_unpacklo_epi16(_mm_packs_epi32(blue, blue), _mm_packs_epi32(green, green));
			ra = _mm_unpacklo_epi16(_mm_packs_epi32(red, red), empty);
			add = _mm_packus_epi16(_mm_unpacklo_epi32(bg, ra), _mm_unpackhi_epi32(bg, ra));
			current = _mm_loadu_si128((const __m128i*) (o + i));
			_mm_storeu_si128((__m128i*) (o + i), keep ? _mm_max_epu8(add, current) : _mm_adds_epu8(add, current));
		}
		for (; i < b.x1; i++) {
			float dx = (float) i + 0.5f - px;
			float f = 1 - (dx * dx + dy * dy) * k;

			if (f > 0) {
				__m128i add = _mm_cvttps_epi32(_mm_mul_ps(light, _mm_set1_ps(f * f)));

				add = _mm_packs_epi32(add, add);
				add = _mm_packus_epi16(add, add);
				add = keep ? _mm_max_epu8(add, _mm_cvtsi32_si128((int) o[i]))
						   : _mm_adds_epu8(add, _mm_cvtsi32_si128((int) o[i]));
				o[i] = (u32) _mm_cvtsi128_si32(add);
			}
		}
	}
}

void fx_glow(Gfx* g, float x, float y, float r, u32 color, float power)
{
	light_up(g, x, y, r, color, power, 0);
}

/* ---- Sparks ---- */

static Spark* spark(int kind, float x, float y, float vx, float vy, float span, float size, u32 color)
{
	Spark* s = fx.spark + fx.next;

	fx.sparks_changed = 1;
	fx.sparks_alive = 1;
	fx.next = (fx.next + 1) % SPARKS;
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

static int by_lamp(float x, float y)
{
	/* The sun has set for the show. */
	return sc.moon && fabs(x - sc.lamp_x) < LAMP_ROOM && fabs(y - sc.lamp_y) < LAMP_ROOM;
}

/* Rises to `high` in `rise` seconds and bursts there. */
static void rocket(float x, float high, float rise, int style)
{
	float side = x < sc.lamp_x ? -1.0f : 1.0f;
	Spark* s;

	/* No burst covers the moon. */
	if (by_lamp(x, high)) {
		x = sc.lamp_x + side * LAMP_ROOM;
		if (x < 680 || x > 1160) {
			x = sc.lamp_x - side * LAMP_ROOM;
		}
	}
	s = spark(SPARK_ROCKET, x, 470, roll(-12, 12), (high - 470 - 30 * rise * rise) / rise, rise, 2.2f, HEX(0xffe0a0));

	sound_play(SOUND_ROCKET, 0.22f, sound_pan(x));
	s->tx = (float) style;
	fx.rockets++;
}

static void burst(float x, float y, int style)
{
	u32 a = fx.color[fx.rockets % 3];
	u32 b = fx.color[(fx.rockets + 1) % 3];
	int i;

	sound_play(SOUND_BURST, style == 0 ? 0.6f : roll(0.25f, 0.42f), sound_pan(x));
	fx.flash = 1;
	fx.flash_at.x = x;
	fx.flash_at.y = y;
	fx.flash_color = a;
	switch (style) {
	case 0: /* the charge of the arms */
		for (i = 0; i < fx.shape_points; i++) {
			Spark* s =
				spark(SPARK_SHAPE, x, y, 0, 0, roll(2.5f, 3.3f), roll(1.8f, 2.6f), i % 9 ? fx.color[2] : HEX(0xffffff));

			s->tx = x + fx.shape[i].x;
			s->ty = y + fx.shape[i].y;
			s->vx = x;
			s->vy = y;
		}
		break;
	case 1: /* a ball in two colors */
		for (i = 0; i < 160; i++) {
			float t = roll(0, 2 * PI);
			float v = 150 * (float) sqrt(roll(0.02f, 1));

			spark(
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
		break;
	case 2: /* a ring around a small ball */
		for (i = 0; i < 100; i++) {
			float t = (float) i * 2 * PI / 64;
			float v = i < 64 ? 138.0f : roll(10, 62);
			float tilt = i < 64 ? 0.55f : 1.0f;

			spark(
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
		break;
	default: /* a golden willow */
		for (i = 0; i < 130; i++) {
			float t = roll(0, 2 * PI);
			float v = 112 * (float) sqrt(roll(0.1f, 1));

			spark(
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
		break;
	}
}

void fx_fireworks(const Arms* arms, float seconds)
{
	static u8 mask[90 * 90];
	Image blank = {0, 0, 0};
	Gfx g;
	static const u32 fires[TINCTURES] =
		{HEX(0xffb52a), HEX(0xf2f4ff), HEX(0xff3b2a), HEX(0x3f86ff), HEX(0x3fe070), HEX(0xb9c6ff), HEX(0xc35cff)};
	int i;
	int inside = 0;

	fx.show = seconds;
	fx.show_age = 0;
	fx.rocket_in = 0.25f;
	fx.rockets = 0;
	for (i = 0; i < 3; i++) {
		int t = i == 2 ? arms->charge_tincture : arms->tincture[i];

		/* Fire shows the colors brighter than cloth does, and black as silver. */
		fx.color[i] = fires[t];
	}
	/* Sample the charge, then thin the points to the number of sparks. */
	image_new(&blank, 90, 90);
	memset(mask, 0, sizeof(mask));
	gfx_begin(&g, &blank, 1);
	charge_path(&g, arms->charge, 45, 45, 42);
	gfx_mask(&g, mask, 90, 90);
	gfx_end(&g);
	image_free(&blank);
	for (i = 0; i < 90 * 90; i++) {
		inside += mask[i] > 128;
	}
	fx.shape_points = 0;
	for (i = 0; i < 90 * 90 && inside; i++) {
		if (mask[i] > 128 && roll(0, 1) * (float) inside < 258 && fx.shape_points < 260) {
			fx.shape[fx.shape_points].x = ((float) (i % 90) - 45) * 1.75f;
			fx.shape[fx.shape_points].y = ((float) (i / 90) - 45) * 1.75f;
			fx.shape_points++;
		}
	}
}

void fx_gold(float x, float y, int count, float speed)
{
	int i;

	for (i = 0; i < count; i++) {
		float t = roll(0, 2 * PI);
		float v = speed * (float) sqrt(roll(0.02f, 1));

		spark(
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

void fx_stream(float x0, float y0, float x1, float y1, u32 color)
{
	int i;

	for (i = 0; i < 26; i++) {
		Spark* s = spark(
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

void fx_ember(float x, float y)
{
	spark(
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

/* How far a spark of a shape has flown at an age, 0 to 1. */
static float flown(float age)
{
	float t = 1 - clampf(age / 0.75f, 0, 1);

	return 1 - t * t * t;
}

static void move_sparks(float step)
{
	int i;

	if (!fx.sparks_alive) {
		return;
	}
	fx.sparks_changed = 1;
	for (i = 0; i < SPARKS; i++) {
		Spark* s = fx.spark + i;
		float drag;

		if (s->age >= s->span) {
			continue;
		}
		s->age += step;
		if (s->age < 0) {
			continue;
		}
		switch (s->kind) {
		case SPARK_BALL:
			drag = 1 - 1.5f * step;
			s->vx *= drag;
			s->vy = s->vy * drag + 26 * step;
			s->x += s->vx * step;
			s->y += s->vy * step;
			break;
		case SPARK_SHAPE: {
			float t = flown(s->age);
			float fall = s->age > 1.5f ? (s->age - 1.5f) * (s->age - 1.5f) * 11 : 0;

			s->x = s->vx + (s->tx - s->vx) * t;
			s->y = s->vy + (s->ty - s->vy) * t + fall;
			break;
		}
		case SPARK_ROCKET:
			s->x += s->vx * step;
			s->y += s->vy * step;
			s->vy += 60 * step;
			spark(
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
				burst(s->x, s->y, (int) s->tx);
			}
			break;
		case SPARK_GOLD:
			drag = 1 - 2.4f * step;
			s->vx *= drag;
			s->vy = s->vy * drag + 70 * step;
			s->x += s->vx * step;
			s->y += s->vy * step;
			break;
		case SPARK_STREAM: {
			float t = smooth(clampf(s->age / s->span, 0, 1));
			float bend = (s->tx - s->vx) * 0.16f - 26;

			s->x = s->vx + (s->tx - s->vx) * t;
			s->y = s->vy + (s->ty - s->vy) * t + bend * 4 * t * (1 - t);
			break;
		}
		case SPARK_EMBER:
			s->x += (s->vx + 9 * (float) sin(s->age * 6 + s->size * 9)) * step;
			s->y += s->vy * step;
			break;
		default:
			s->vy += 210 * step;
			s->x += s->vx * step;
			s->y += s->vy * step;
			break;
		}
	}
}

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
		light_up(g, x, y, s->size * (1.1f - 0.12f * (float) i), s->color, power * (0.95f - 0.15f * (float) i), 1);
	}
	fx_glow(g, s->x, s->y, s->size * 4, s->color, (0.10f + 0.12f * young) * power);
	light_up(
		g,
		s->x,
		s->y,
		s->size * 1.35f,
		color_mix(s->color, HEX(0xffffff), 0.28f + 0.6f * young),
		1.25f * power,
		1
	);
}

static void sparks_ready(void)
{
	static const u8 layer[] = {
		SPARK_SKY_LAYER,
		SPARK_SKY_LAYER,
		SPARK_SKY_LAYER,
		SPARK_CHARTER_LAYER,
		SPARK_CHARTER_LAYER,
		SPARK_RAIN_LAYER,
		SPARK_EMBER_LAYER
	};
	int i;

	if (!fx.sparks_changed) {
		return;
	}
	fx.sparks_changed = 0;
	memset(fx.visible_count, 0, sizeof(fx.visible_count));
	fx.charter_sparks = 0;
	fx.sparks_alive = 0;
	for (i = 0; i < SPARKS; i++) {
		const Spark* s = fx.spark + i;

		if (s->age < s->span) {
			fx.sparks_alive = 1;
			fx.charter_sparks |= over_charter(s->kind);
			if (s->age >= 0) {
				int group = layer[s->kind];

				fx.visible[group][fx.visible_count[group]++] = (u16) i;
			}
		}
	}
}

static void draw_sparks(Gfx* g, int layer)
{
	int j;

	for (j = 0; j < fx.visible_count[layer]; j++) {
		int i = fx.visible[layer][j];
		const Spark* s = fx.spark + i;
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
		fx_glow(g, s->x, s->y, s->size * 3.4f, s->color, 0.34f * power);
		fx_glow(g, s->x, s->y, s->size * 1.25f, color_mix(s->color, HEX(0xffffff), 0.5f), power);
	}
}

void fx_over(Gfx* g)
{
	sparks_ready();
	draw_sparks(g, SPARK_CHARTER_LAYER);
	draw_sparks(g, SPARK_EMBER_LAYER);
}

int fx_over_alive(void)
{
	sparks_ready();
	return fx.charter_sparks;
}

/* ---- The river ---- */

/* Tables for the drawing, which runs in several threads at once. */
static u16 cell[4096];       /* column of the pool for each pixel */
static int cell_end[POOL_W]; /* first pixel past each visible column */

static int pixel_at_cell(int width, int value)
{
	int left = 0;
	int right = width;

	while (left < right) {
		int middle = left + (right - left) / 2;

		if (cell[middle < 4096 ? middle : 4095] < value) {
			left = middle + 1;
		}
		else {
			right = middle;
		}
	}
	return left;
}

/* Between wake ticks, reuse the slopes until a touch or resize. The wave
 * and reflected scene still move every frame. Signed shorts cover the full
 * window and the light range even before the final clamps. */
typedef struct {
	short offset;
	short light;
} Ripple;

static Ripple ripple[POOL_H][POOL_W];

#ifdef _MSC_VER
/* Match the Windows renderer's unrounded slopes and factored bend. */
static __forceinline __m128i ripple_pair(__m128 right, __m128 left, __m128 below, __m128 above, __m128d bend)
{
	__m128d dx = _mm_sub_pd(_mm_cvtps_pd(right), _mm_cvtps_pd(left));
	__m128d dy = _mm_sub_pd(_mm_cvtps_pd(below), _mm_cvtps_pd(above));
	__m128d offset = _mm_mul_pd(_mm_add_pd(_mm_mul_pd(dx, _mm_set1_pd(2.4f)), dy), bend);
	__m128d light = _mm_mul_pd(_mm_sub_pd(dy, _mm_mul_pd(dx, _mm_set1_pd(0.5))), _mm_set1_pd(105));

	return _mm_unpacklo_epi32(_mm_cvttpd_epi32(offset), _mm_cvttpd_epi32(light));
}
#endif

#define ROWS_PER_JOB 13
#define WATER_JOBS ((POOL_H - 2 + ROWS_PER_JOB - 1) / ROWS_PER_JOB)
static int displacement[WATER_JOBS];

static void water_rows(void* data, int job)
{
	int width = *(const int*) data;
	int start = 1 + job * ROWS_PER_JOB;
	__m128i low_offset = _mm_setzero_si128();
	__m128i high_offset = _mm_setzero_si128();
	Ripple low_cell[4], high_cell[4];
	int reach = 0;
	int i;
	int y;
#ifdef _MSC_VER
	__m128d bend = _mm_cvtps_pd(_mm_set1_ps(2.2f * sc.zoom));
#else
	__m128 bend = _mm_set1_ps(2.2f * sc.zoom);
#endif

	for (y = start; y < start + ROWS_PER_JOB && y < POOL_H - 1; y++) {
		const float* row = fx.pool[fx.front][y];
		int first = POOL_W - 1;
		int last = 1;
		int x;

		if (!fx.stirred[y]) {
			continue;
		}
		/* Four cells at a time across the 400 interior columns. */
		for (x = 1; x < POOL_W - 1; x += 4) {
			__m128 left = _mm_loadu_ps(row + x - 1);
			__m128 right = _mm_loadu_ps(row + x + 1);
			__m128 above = _mm_loadu_ps(fx.pool[fx.front][y - 1] + x);
			__m128 below = _mm_loadu_ps(fx.pool[fx.front][y + 1] + x);
#ifdef _MSC_VER
			__m128i low = ripple_pair(right, left, below, above, bend);
			__m128i high = ripple_pair(
				_mm_movehl_ps(right, right),
				_mm_movehl_ps(left, left),
				_mm_movehl_ps(below, below),
				_mm_movehl_ps(above, above),
				bend
			);
#else
			__m128 dx = _mm_sub_ps(right, left);
			__m128 dy = _mm_sub_ps(below, above);
			__m128i offset =
				_mm_cvttps_epi32(_mm_add_ps(_mm_mul_ps(_mm_mul_ps(dx, bend), _mm_set1_ps(2.4f)), _mm_mul_ps(dy, bend)));
			__m128i light =
				_mm_cvttps_epi32(_mm_mul_ps(_mm_sub_ps(dy, _mm_mul_ps(dx, _mm_set1_ps(0.5f))), _mm_set1_ps(105)));
			__m128i low = _mm_unpacklo_epi32(offset, light);
			__m128i high = _mm_unpackhi_epi32(offset, light);
#endif
			__m128i values = _mm_packs_epi32(low, high);

			_mm_storeu_si128((__m128i*) (ripple[y] + x), values);
			low_offset = _mm_min_epi16(low_offset, values);
			high_offset = _mm_max_epi16(high_offset, values);
			if (_mm_movemask_epi8(_mm_cmpeq_epi32(values, _mm_setzero_si128())) != 0xffff) {
				if (x < first) {
					first = x;
				}
				last = x + 4;
			}
		}
		fx.water_left[y] = pixel_at_cell(width, first);
		fx.water_right[y] = pixel_at_cell(width, last > first ? last : first);
	}
	_mm_storeu_si128((__m128i*) low_cell, low_offset);
	_mm_storeu_si128((__m128i*) high_cell, high_offset);
	for (i = 0; i < 4; i++) {
		if (-low_cell[i].offset > reach) {
			reach = -low_cell[i].offset;
		}
		if (high_cell[i].offset > reach) {
			reach = high_cell[i].offset;
		}
	}
	displacement[job] = reach;
}

static void prepare_ripples(int width)
{
	gfx_each(water_rows, &width, WATER_JOBS);
	fx.ripples_dirty = 0;
}

int fx_water_margin(void)
{
	int reach = 0;
	int i;

	for (i = 0; i < WATER_JOBS; i++) {
		if (displacement[i] > reach) {
			reach = displacement[i];
		}
	}
	/* water_wave peaks below 6.3 units. Allow rounding and the adjacent sample. */
	return reach + (int) (7 * sc.zoom) + 2;
}

static void place_rays(void);
static void place_stars(void);
static void place_clouds(void);
static void place_aurora(int width);
static void place_flakes(float seconds);
static void place_drops(float seconds);

/* A trough darkens the reflection. A crest adds the sky color. */
enum {
	TROUGH = 110,
	CREST = 150
};
typedef struct {
	u32 keep, rb, green;
} ReflectionLight;

static ReflectionLight reflection_light[TROUGH + CREST + 1];
static u32 water_deep, water_shine;

static void prepare_water_colors(void)
{
	u32 deep = color_mul(HEX(0x2f5560), color_mix(sc.now.light, HEX(0xffffff), 0.1f));
	u32 shine = color_mix(sc.now.sky[3], HEX(0xffffff), 0.35f);
	int i;

	/* By day the depth takes some blue from above. */
	deep = color_mix(deep, sc.now.sky[1], 0.34f * (1 - sc.now.night) * (1 - 0.6f * sc.rain));
	deep = color_mix(deep, HEX(0x0c1624), sc.dim * 0.7f);
	shine = color_mix(shine, HEX(0x1c2638), sc.dim * 0.8f);
	water_deep = deep;
	/* Reuse the packed products until the highlights change. */
	if (water_shine == shine && reflection_light[TROUGH].keep) {
		return;
	}
	water_shine = shine;
	for (i = -TROUGH; i <= CREST; i++) {
		ReflectionLight* p = reflection_light + (i + TROUGH);
		u32 k = (u32) (i > 0 ? i : -i);

		p->keep = 256 - k;
		p->rb = i > 0 ? (shine & 0x00ff00ffu) * k : 0;
		p->green = i > 0 ? (shine >> 8 & 0xffu) * k : 0;
	}
}

void fx_ready(int width)
{
	static float zoom;
	static int last_width;
	int i;

	sparks_ready();
	place_rays();
	place_stars();
	place_clouds();
	place_aurora(width);
	place_flakes(sc.seconds);
	place_drops(sc.seconds);
	prepare_water_colors();
	if (zoom == sc.zoom && width == last_width) {
		if (fx.ripples_dirty) {
			prepare_ripples(width);
		}
		return;
	}
	zoom = sc.zoom;
	last_width = width;
	memset(cell_end, 0, sizeof(cell_end));
	for (i = 0; i < width && i < 4096; i++) {
		int c = (int) ((float) i / zoom / 3) + 1;

		cell[i] = (u16) (c > POOL_W - 2 ? POOL_W - 2 : c);
		cell_end[cell[i]] = i + 1;
	}
	prepare_ripples(width);
}

float water_wave(float d, float seconds)
{
	float depth = d / (SCENE_H - WATER_Y);

	return ((float) sin(d * (0.62f - 0.34f * depth) + seconds * 1.5f) +
			0.7f * (float) sin(d * (0.27f - 0.12f * depth) - seconds * 1.05f)) *
		   (0.5f + 3.2f * depth);
}

void fx_touch(float x, float y, float force)
{
	int cx = (int) (x / 3) + 1;
	int cy = (int) (y - WATER_Y) + 1;
	int i;
	int j;

	if (cx < 3 || cx > POOL_W - 4 || cy < 3 || cy > POOL_H - 4) {
		return;
	}
	for (j = -2; j <= 2; j++) {
		for (i = -1; i <= 1; i++) {
			fx.pool[fx.front][cy + j][cx + i] -= force * (1 - (float) (i * i) * 0.4f - (float) (j * j) * 0.16f);
		}
		fx.stirred[cy + j] = 1;
	}
	fx.ripples_dirty = 1;
}

void fx_splash(float x, float y)
{
	int i;

	fx_touch(x, y, 3.4f);
	sound_play(SOUND_SPLASH, 0.3f, sound_pan(x));
	for (i = 0; i < 12; i++) {
		spark(
			SPARK_DROP,
			x + roll(-3, 3),
			y,
			roll(-26, 26),
			roll(-84, -34),
			roll(0.4f, 0.75f),
			roll(0.8f, 1.5f),
			HEX(0xbfdbe4)
		);
	}
}

static void move_water(void)
{
	/* The wave equation on a grid: each cell follows the mean of its neighbors. */
	float (*now)[POOL_W] = fx.pool[fx.front];
	float (*old)[POOL_W] = fx.pool[!fx.front];
	const __m128 zero = _mm_setzero_ps();
	const __m128 half = _mm_set1_ps(0.5f);
	const __m128 drag = _mm_set1_ps(0.978f);
	const __m128 quiet = _mm_set1_ps(0.0008f);
	const __m128 negative = _mm_set1_ps(-0.0008f);
	unsigned char next[POOL_H];
	int x;
	int y;

	memset(next, 0, sizeof(next));
	for (y = 1; y < POOL_H - 1; y++) {
		int stirred = 0;

		if (!fx.stirred[y] && !fx.stirred[y - 1] && !fx.stirred[y + 1]) {
			continue;
		}
		for (x = 1; x + 4 <= POOL_W - 1; x += 4) {
			__m128 left = _mm_loadu_ps(now[y] + x - 1);
			__m128 right = _mm_loadu_ps(now[y] + x + 1);
			__m128 above = _mm_loadu_ps(now[y - 1] + x);
			__m128 below = _mm_loadu_ps(now[y + 1] + x);
			__m128 sum = _mm_add_ps(_mm_add_ps(_mm_add_ps(left, right), above), below);
			__m128 v = _mm_mul_ps(_mm_sub_ps(_mm_mul_ps(sum, half), _mm_loadu_ps(old[y] + x)), drag);

			v = _mm_andnot_ps(_mm_and_ps(_mm_cmplt_ps(v, quiet), _mm_cmpgt_ps(v, negative)), v);
			stirred |= _mm_movemask_ps(_mm_cmpneq_ps(v, zero));
			_mm_storeu_ps(old[y] + x, v);
		}
		for (; x < POOL_W - 1; x++) {
			float v = (now[y][x - 1] + now[y][x + 1] + now[y - 1][x] + now[y + 1][x]) * 0.5f - old[y][x];

			v *= 0.978f;
			if (v < 0.0008f && v > -0.0008f) {
				v = 0;
			}
			old[y][x] = v;
			stirred |= v != 0;
		}
		next[y] = (u8) (stirred != 0);
	}
	memcpy(fx.stirred, next, sizeof(next));
	fx.front = !fx.front;
	fx.ripples_dirty = 1;
}

static u32 mean(u32 a, u32 b)
{
	return ((a ^ b) >> 1 & 0x7f7f7f7fu) + (a & b);
}

/* Like color_mix, round the signed channel change toward zero after adding
 * half a unit. Separate increases and decreases to keep products in 16 bits. */
static __m128i mist_pair(__m128i pixel, __m128i color, __m128i weight)
{
	const __m128i half = _mm_set1_epi16(128);
	__m128i up = _mm_mullo_epi16(_mm_subs_epu16(color, pixel), weight);
	__m128i down = _mm_mullo_epi16(_mm_subs_epu16(pixel, color), weight);

	up = _mm_srli_epi16(_mm_add_epi16(up, half), 8);
	down = _mm_srli_epi16(_mm_subs_epu16(down, half), 8);
	return _mm_sub_epi16(_mm_add_epi16(pixel, up), down);
}

#ifdef _MSC_VER
/* Keep the rounded slope and the extra precision VC6 uses until the clamp. */
static __forceinline __m128d mist_level(__m128d i, float a, float slope, int step)
{
	__m128d delta = _mm_mul_pd(i, _mm_cvtps_pd(_mm_set1_ps(slope)));
	__m128d sample = _mm_add_pd(_mm_cvtps_pd(_mm_set1_ps(a)), _mm_div_pd(delta, _mm_cvtepi32_pd(_mm_set1_epi32(step))));

	return _mm_mul_pd(_mm_sub_pd(sample, _mm_set1_pd(0.24f)), _mm_set1_pd(1.7f));
}
#endif

static void mist_span(u32* o, int first, int end, int step, float a, float b, float k, u32 c)
{
	const __m128i zero = _mm_setzero_si128();
	const __m128i color = _mm_unpacklo_epi8(_mm_set1_epi32((int) c), zero);
	int i;

	for (i = first; i + 4 <= end; i += 4) {
		__m128i index = _mm_set_epi32(i + 3, i + 2, i + 1, i);
#ifdef _MSC_VER
		__m128 low = _mm_cvtpd_ps(mist_level(_mm_cvtepi32_pd(index), a, b - a, step));
		__m128 high = _mm_cvtpd_ps(mist_level(_mm_cvtepi32_pd(_mm_srli_si128(index, 8)), a, b - a, step));
		__m128 level = _mm_movelh_ps(low, high);
#else
		__m128 delta = _mm_mul_ps(_mm_cvtepi32_ps(index), _mm_set1_ps(b - a));
		__m128 sample = _mm_add_ps(_mm_set1_ps(a), _mm_div_ps(delta, _mm_set1_ps((float) step)));
		__m128 level = _mm_mul_ps(_mm_sub_ps(sample, _mm_set1_ps(0.24f)), _mm_set1_ps(1.7f));
#endif
		__m128 amount = _mm_mul_ps(_mm_set1_ps(k), _mm_min_ps(_mm_set1_ps(1), _mm_max_ps(level, _mm_setzero_ps())));
#ifdef _MSC_VER
		/* Round half up without first rounding the addition to float. */
		__m128i units = _mm_cvttps_epi32(_mm_mul_ps(_mm_min_ps(amount, _mm_set1_ps(1)), _mm_set1_ps(512)));
		__m128i weight = _mm_srli_epi32(_mm_add_epi32(units, _mm_set1_epi32(1)), 1);
#else
		__m128i weight = _mm_cvttps_epi32(
			_mm_add_ps(_mm_mul_ps(_mm_min_ps(amount, _mm_set1_ps(1)), _mm_set1_ps(256)), _mm_set1_ps(0.5f))
		);
#endif
		__m128i pixels = _mm_loadu_si128((const __m128i*) (o + i));
		__m128i lo, hi;

		weight = _mm_or_si128(weight, _mm_slli_epi32(weight, 16));
		lo = mist_pair(_mm_unpacklo_epi8(pixels, zero), color, _mm_unpacklo_epi32(weight, weight));
		hi = mist_pair(_mm_unpackhi_epi8(pixels, zero), color, _mm_unpackhi_epi32(weight, weight));
		_mm_storeu_si128((__m128i*) (o + i), _mm_packus_epi16(lo, hi));
	}
	for (; i < end; i++) {
		float opacity = k * clampf(((a + (b - a) * (float) i / (float) step) - 0.24f) * 1.7f, 0, 1);

		if (opacity > 0) {
			o[i] = color_mix(o[i], c, opacity);
		}
	}
}

/* Drifting fog between two heights. */
static void fog(Gfx* g, float from, float to, float power)
{
	int y;
	int y0 = (int) (from * sc.zoom);
	int y1 = (int) (to * sc.zoom);
	int step = (int) (12 * sc.zoom);
	u32 c = color_mix(sc.now.haze, HEX(0xffffff), 0.35f);

	if (power < 0.02f) {
		return;
	}
	for (y = y0 > g->clip.y0 ? y0 : g->clip.y0; y < y1 && y < g->clip.y1; y++) {
		u32* o = g->im->px + y * g->im->w;
		float uy = (float) y / sc.zoom;
		float k = 1 - (float) fabs(uy - 562) / 62;
		int x = g->clip.x0 / step * step;
		float a;

		if (k <= 0) {
			continue;
		}
		k = smooth(k) * power;
		a = noise2((float) x / sc.zoom / 88 + sc.seconds * 0.06f, uy / 15 - sc.seconds * 0.02f, 71);
		for (; x < g->clip.x1; x += step) {
			float b = noise2((float) (x + step) / sc.zoom / 88 + sc.seconds * 0.06f, uy / 15 - sc.seconds * 0.02f, 71);
			int first = x < g->clip.x0 ? g->clip.x0 - x : 0;
			int end = x + step > g->clip.x1 ? g->clip.x1 - x : step;

			if (a > 0.24f || b > 0.24f) {
				mist_span(o + x, first, end, step, a, b, k, c);
			}
			a = b;
		}
	}
}

static float fog_power(void)
{
	float h = sc.now.hour;
	float dawn = h > 4.5f && h < 9.5f ? 1 - (float) fabs(h - 6.8f) / 2.6f : 0;

	return clampf(dawn, 0, 1) * (sc.season == AUTUMN ? 0.85f : sc.season == SUMMER ? 0.34f : 0.56f) + sc.rain * 0.24f;
}

void fx_mist(Gfx* g)
{
	fog(g, 500, WATER_Y, fog_power());
}

static void glints(Gfx* g, float seconds)
{
	u32 state = 99;
	u32 c = color_mix(sc.moon ? HEX(0xfdf6dc) : HEX(0xfff1c0), sc.now.sky[3], 0.2f);
	int i;

	/* A path of light under the sun or the moon, and scattered sparks. */
	for (i = 0; i < 64; i++) {
		float y = rnd_float(&state, 4, 150);
		float spread = 9 + y * 0.42f;
		float x = i < 46 ? sc.lamp_x + rnd_float(&state, -1, 1) * spread : rnd_float(&state, 640, SCENE_W);
		float w = rnd_float(&state, 3, 7 + y * 0.12f);
		float phase = rnd_float(&state, 0, 6.28f);
		float a = (float) sin(seconds * rnd_float(&state, 0.9f, 2.1f) + phase);

		if (a > 0 && seen(g, x - w, WATER_Y + y - 2, 2 * w, 4)) {
			gfx_ellipse(g, x, WATER_Y + y, w, 0.5f + y * 0.006f);
			gfx_fill(g, color_alpha(c, a * (i < 46 ? 0.62f : 0.3f) * (1 - sc.rain * 0.8f)));
		}
	}
}

static __m128i water_tint(__m128i color, __m128i keep, __m128i add)
{
	return _mm_srli_epi16(_mm_add_epi16(_mm_mullo_epi16(color, keep), add), 8);
}

/* The source columns in calm water advance one pixel at a time. */
static void calm_water(u32* out, const u32* const* rows, int count, u32 deep, int tint, u32 shine, int crest)
{
	const __m128i zero = _mm_setzero_si128();
	const __m128i inverse = _mm_cmpeq_epi8(zero, zero);
	const __m128i opaque = _mm_set1_epi32((int) 0xff000000u);
	const __m128i keep = _mm_set1_epi16((short) (256 - tint));
	const __m128i highlight = _mm_set1_epi16((short) (256 - crest));
	const __m128i tint_add =
		_mm_mullo_epi16(_mm_unpacklo_epi8(_mm_set1_epi32((int) deep), zero), _mm_set1_epi16((short) tint));
	const __m128i shine_add =
		_mm_mullo_epi16(_mm_unpacklo_epi8(_mm_set1_epi32((int) shine), zero), _mm_set1_epi16((short) crest));
	int x;

	for (x = 0; x < count; x += 4) {
		__m128i a = _mm_loadu_si128((const __m128i*) (rows[0] + x));
		__m128i b = _mm_loadu_si128((const __m128i*) (rows[1] + x));
		__m128i c = _mm_loadu_si128((const __m128i*) (rows[2] + x));
		__m128i d = _mm_loadu_si128((const __m128i*) (rows[3] + x));
		/* Inverting before and after both SSE2 averages rounds down at each step like mean(). */
		__m128i ab = _mm_avg_epu8(_mm_xor_si128(a, inverse), _mm_xor_si128(b, inverse));
		__m128i cd = _mm_avg_epu8(_mm_xor_si128(c, inverse), _mm_xor_si128(d, inverse));
		__m128i color = _mm_xor_si128(_mm_avg_epu8(ab, cd), inverse);
		__m128i low = water_tint(_mm_unpacklo_epi8(color, zero), keep, tint_add);
		__m128i high = water_tint(_mm_unpackhi_epi8(color, zero), keep, tint_add);

		if (crest) {
			low = water_tint(low, highlight, shine_add);
			high = water_tint(high, highlight, shine_add);
		}
		_mm_storeu_si128((__m128i*) (out + x), _mm_or_si128(opaque, _mm_packus_epi16(low, high)));
	}
}

static int calm_span(
	u32* out,
	const u32* const* source,
	int first,
	int last,
	int shift,
	u32 deep,
	int tint,
	u32 shine,
	int crest
)
{
	int count = last > first ? (last - first) & ~3 : 0;

	if (count) {
		const u32* rows[4];
		int sx = first + shift;

		rows[0] = source[0] + sx;
		rows[1] = source[1] + sx + 1;
		rows[2] = source[2] + sx - 1;
		rows[3] = source[3] + sx;
		calm_water(out + first, rows, count, deep, tint, shine, crest);
	}
	return first + count;
}

static void shade_water(u32* o, int x, int limit, int light)
{
	int level = light > CREST ? CREST : light < -TROUGH ? -TROUGH : light;
	const ReflectionLight* p = reflection_light + (level + TROUGH);
	u32 keep = p->keep;
	u32 rb_add = p->rb;
	u32 gg_add = p->green;

	for (; x < limit; x++) {
		u32 c = o[x];
		u32 rb = ((c & 0x00ff00ffu) * keep + rb_add) >> 8 & 0x00ff00ffu;
		u32 gg = ((c >> 8 & 0xffu) * keep + gg_add) >> 8 & 0xffu;

		o[x] = 0xff000000u | rb | gg << 8;
	}
}

void fx_water_from(Gfx* g, u32* const* rows)
{
	const Image* im = g->im;
	int top = (int) (WATER_Y * sc.zoom);
	int w = im->w;
	u32 deep = water_deep;
	u32 shine = water_shine;
	int y;
	int x;

	for (y = top > g->clip.y0 ? top : g->clip.y0; y < g->clip.y1; y++) {
		float d = (float) (y - top) / sc.zoom;
		float depth = d / (SCENE_H - WATER_Y);
		int from =
			top - 1 - (int) ((d * 1.14f + (float) sin(d * 0.4f - sc.seconds * 1.4f) * (0.4f + 1.4f * depth)) * sc.zoom);
		int shift = below(water_wave(d, sc.seconds) * sc.zoom + 0.5f);
		/* Four rows give one, further apart toward the viewer: the reflection gets soft. */
		int reach = (int) ((0.8f + 4.2f * depth) * sc.zoom);
		int apart = (reach * 2 + 1) / 3;
		int tint = (int) ((0.24f + 0.34f * depth) * 256);
		float crest = (float) sin(d * (1.15f - 0.72f * depth) - sc.seconds * 0.9f) +
					  0.5f * (float) sin(d * 0.31f + sc.seconds * 0.5f);
		int band = (int) (clampf(crest - 0.9f, 0, 1) * 90 * (1 - depth * 0.3f));
		int cy = (int) d + 1;
		int live;
		const Ripple* row;
		u32* o = im->px + y * w;
		int a0;
		int a1;
		int a2;
		int a3;
		u32 trb;
		u32 tgg;
		u32 keep = 256 - (u32) tint;
		int lowest = top - 1;
		int first = 1 - shift > g->clip.x0 ? 1 - shift : g->clip.x0;
		int last = w - 1 - shift < g->clip.x1 ? w - 1 - shift : g->clip.x1;
		int left_end;
		int right_start = g->clip.x1;
		int right_end = right_start;
		int skip_start;
		int skip_end;
		int middle_end;
		const u32* source[4];

		cy = cy > POOL_H - 2 ? POOL_H - 2 : cy;
		live = fx.stirred[cy];
		row = ripple[cy];
		trb = (deep & 0x00ff00ffu) * (u32) tint;
		tgg = (deep >> 8 & 0xffu) * (u32) tint;
		from -= reach;
		a0 = from < 0 ? 0 : from > lowest ? lowest : from;
		a1 = from + apart < 0 ? 0 : from + apart > lowest ? lowest : from + apart;
		a2 = from + 2 * apart < 0 ? 0 : from + 2 * apart > lowest ? lowest : from + 2 * apart;
		a3 = from + 3 * apart < 0 ? 0 : from + 3 * apart > lowest ? lowest : from + 3 * apart;
		source[0] = rows ? rows[a0] : im->px + a0 * w;
		source[1] = rows ? rows[a1] : im->px + a1 * w;
		source[2] = rows ? rows[a2] : im->px + a2 * w;
		source[3] = rows ? rows[a3] : im->px + a3 * w;
		if (live) {
			int left = fx.water_left[cy] < last ? fx.water_left[cy] : last;

			left_end = calm_span(o, source, first, left, shift, deep, tint, shine, band);
			right_start = fx.water_right[cy] > first ? fx.water_right[cy] : first;
			right_end = calm_span(o, source, right_start, last, shift, deep, tint, shine, band);
		}
		else {
			left_end = calm_span(o, source, first, last, shift, deep, tint, shine, band);
		}
		/* Most ripples change the light without shifting a whole pixel.
		 * Prepare their unlit reflections four at a time. */
		middle_end =
			calm_span(o, source, left_end, right_start < last ? right_start : last, shift, deep, tint, shine, 0);
		if (right_end == right_start) {
			right_start = g->clip.x1;
		}
		skip_start = left_end > first ? first : right_start;
		skip_end = left_end > first ? left_end : right_end;
		x = g->clip.x0;
		while (x < g->clip.x1) {
			int limit;
			int offset = shift;
			int light = band;

			if (x == skip_start) {
				x = skip_end;
				skip_start = right_start;
				skip_end = right_end;
				continue;
			}
			/* Within the prepared span, walk adjacent cells directly until
			 * a displaced reflection or a partial cell needs a new sample. */
			if (live && x >= left_end && x < middle_end && x < 4096) {
				int column = cell[x];

				for (; column < POOL_W - 1 && !row[column].offset; column++) {
					int end = cell_end[column];
					int level = band + row[column].light;

					if (end > middle_end || end <= x) {
						break;
					}
					if (level) {
						shade_water(o, x, end, level);
					}
					x = end;
					if (x == middle_end) {
						break;
					}
				}
				if (x == middle_end) {
					continue;
				}
			}
			limit = x < skip_start ? skip_start : g->clip.x1;
			if (live) {
				int column = cell[x < 4096 ? x : 4095];

				if (cell_end[column] < limit && cell_end[column] > x) {
					limit = cell_end[column];
				}
				offset += row[column].offset;
				light += row[column].light;
			}
			/* A displaced cell or an incomplete vector needs individual samples. */
			if (offset != shift || x < left_end || limit > middle_end) {
				int i;

				for (i = x; i < limit; i++) {
					int sx = i + offset;
					u32 c;
					u32 rb;
					u32 gg;

					sx = sx < 1 ? 1 : sx >= w - 1 ? w - 2 : sx;
					c = mean(mean(source[0][sx], source[1][sx + 1]), mean(source[2][sx - 1], source[3][sx]));
					rb = ((c & 0x00ff00ffu) * keep + trb) >> 8 & 0x00ff00ffu;
					gg = ((c >> 8 & 0xffu) * keep + tgg) >> 8 & 0xffu;

					o[i] = 0xff000000u | rb | gg << 8;
				}
			}
			if (light) {
				shade_water(o, x, limit, light);
			}
			x = limit;
		}
	}
	glints(g, sc.seconds);
	fog(g, WATER_Y, 624, fog_power());
}

void fx_water(Gfx* g)
{
	fx_water_from(g, 0);
}

/* ---- Sky ---- */

#define RAYS 11
#define RAY_LENGTH 250
static Point tips[RAYS][2];
static u32 ray_inner, ray_outer;

static void place_rays(void)
{
	/* Long soft beams turn slowly around the sun. */
	int i;
	float r = RAY_LENGTH;
	u32 c = color_mix(HEX(0xfff0c0), HEX(0xffb070), clampf(sc.now.night * 2, 0, 1));
	float power = (0.1f + 0.12f * clampf(sc.now.night * 3, 0, 1)) * (1 - sc.rain) * (1 - fx.curtain);

	ray_inner = 0;
	if (sc.moon || sc.now.night > 0.75f || power < 0.01f) {
		return;
	}
	ray_inner = color_alpha(c, power * 2.4f);
	ray_outer = color_alpha(c, 0);
	for (i = 0; i < RAYS; i++) {
		/* The old gfx_move call rounded both x87 values to float before drawing. */
		volatile float a = sc.seconds * 0.028f + (float) i * 2 * PI / RAYS;
		volatile float w = 0.07f + 0.05f * (float) sin(sc.seconds * 0.31f + (float) i * 2.1f);

		tips[i][0].x = sc.lamp_x + r * (float) cos(a - w);
		tips[i][0].y = sc.lamp_y + r * (float) sin(a - w);
		tips[i][1].x = sc.lamp_x + r * (float) cos(a + w);
		tips[i][1].y = sc.lamp_y + r * (float) sin(a + w);
	}
}

static void rays(Gfx* g)
{
	int i;
	float r = RAY_LENGTH;

	if (!ray_inner || !seen(g, sc.lamp_x - r, sc.lamp_y - r, 2 * r, 2 * r)) {
		return;
	}
	for (i = 0; i < RAYS; i++) {
		gfx_move(g, sc.lamp_x, sc.lamp_y);
		gfx_line(g, tips[i][0].x, tips[i][0].y);
		gfx_line(g, tips[i][1].x, tips[i][1].y);
	}
	gfx_fill_radial(g, sc.lamp_x, sc.lamp_y, r, ray_inner, ray_outer);
}

/* Each vertical fold crosses several drawing bands. Sample the moving
 * curtains once per column before those bands start drawing. */
#define FOLD_WIDTH 4096
#define FOLD_JOB 128

typedef struct {
	float low, tall, light;
	int y0, y1;
} Fold;

static Fold folds[2][FOLD_WIDTH];
static float aurora_power;
static u8 curtain[256];
static float fold_height[256]; /* maximum visible fraction for each light level */

static void prepare_curtain(void)
{
	int i;
	int top = 255;

	for (i = 0; i < 256; i++) {
		float t = (float) i / 255;

		/* Sharp below, fading far above. */
		curtain[i] = (u8) (255 * (t < 0.06f ? t / 0.06f : (float) exp(-(t - 0.06f) * 3.1f)) * (1 - t));
	}
	/* The RGB factors are at most one. Round the light up and keep
	 * the last entry that can add one color unit. Above full light
	 * only zero entries can be skipped. */
	for (i = 255; i >= 0; i--) {
		while (top > 0 && (i + 1) * curtain[top] < 256) {
			top--;
		}
		fold_height[i] = (float) (top + 1) / 255;
	}
}

/* VC6 used a rounded reciprocal for both axes in the original inner loop. */
#ifdef _MSC_VER
static float aurora_unit;
#define SKY_UNIT(pixel) ((pixel) * aurora_unit)
#else
#define SKY_UNIT(pixel) ((pixel) / sc.zoom)
#endif

static void sample_fold(Fold* f, float ux, int band)
{
	float z = sc.zoom;
	float t = sc.seconds * 0.11f + (float) band * 40;
	float light = noise1(ux / 70 - t * 0.7f, 85 + band);

	f->light =
		light * light * (0.45f + 0.75f * noise1(ux / 6 + t * 2.2f, 87 + band)) * aurora_power * (band ? 0.75f : 1.0f);
	if (f->light < 0.02f) {
		f->y0 = f->y1 = 0;
	}
	else {
		float low = 286 - (float) band * 52 + 26 * (float) sin(ux * 0.011f + t * 0.8f) +
					34 * (noise1(ux / 90 + t * 0.5f, 81 + band) - 0.5f);
		float tall = 150 + 70 * noise1(ux / 40 - t, 83 + band);
		int level = (int) (f->light * 256);

		f->low = low;
		f->tall = tall;
		f->y0 = (int) ((low - tall * fold_height[level < 255 ? level : 255]) * z);
		f->y1 = (int) (low * z);
	}
}

static void sample_folds(void* data, int job)
{
	int width = *(const int*) data;
	int band = job & 1;
	int first = job / 2 * FOLD_JOB;
	int x;

	for (x = first; x < first + FOLD_JOB && x < width; x++) {
		sample_fold(&folds[band][x], SKY_UNIT(x), band);
	}
}

static void place_aurora(int width)
{
	aurora_power = sc.season == WINTER ? clampf((sc.now.night - 0.75f) * 4, 0, 1) * (1 - sc.rain) : 0;
	if (aurora_power >= 0.02f) {
		if (fold_height[255] == 0) {
			prepare_curtain();
		}
#ifdef _MSC_VER
		aurora_unit = 1 / sc.zoom;
#endif
		width = width > FOLD_WIDTH ? FOLD_WIDTH : width;
		gfx_each(sample_folds, &width, 2 * ((width + FOLD_JOB - 1) / FOLD_JOB));
	}
}

#ifdef _MSC_VER
/* Match the color ramps of the Windows renderer with double precision. Work
 * down two pixels at a time, truncating only at the table and RGB lookups. */
static __forceinline void light_fold(const Fold* f, u32* pixel, int stride, int y, int end)
{
	__m128d row = _mm_cvtepi32_pd(_mm_set_epi32(0, 0, y + 1, y));
	__m128d low = _mm_cvtps_pd(_mm_set1_ps(f->low));
	__m128d tall = _mm_cvtps_pd(_mm_set1_ps(f->tall));
	__m128d light = _mm_cvtps_pd(_mm_set1_ps(f->light));
	__m128d unit = _mm_cvtps_pd(_mm_set1_ps(aurora_unit));

	for (; y + 1 < end; y += 2) {
		__m128d up = _mm_div_pd(_mm_sub_pd(low, _mm_mul_pd(row, unit)), tall);
		__m128i index = _mm_cvttpd_epi32(_mm_mul_pd(up, _mm_set1_pd(255)));
		__m128d a;
		__m128i r, g, b, add, current;
		int i, j;

		row = _mm_add_pd(row, _mm_set1_pd(2));
		index = _mm_min_epi16(_mm_max_epi16(index, _mm_setzero_si128()), _mm_set1_epi16(255));
		i = _mm_cvtsi128_si32(index);
		j = _mm_cvtsi128_si32(_mm_srli_si128(index, 4));
		a = _mm_mul_pd(light, _mm_cvtepi32_pd(_mm_set_epi32(0, 0, curtain[j], curtain[i])));
		r = _mm_cvttpd_epi32(_mm_mul_pd(a, _mm_add_pd(_mm_set1_pd(0.1f), _mm_mul_pd(_mm_set1_pd(0.62f), up))));
		g = _mm_cvttpd_epi32(_mm_mul_pd(a, _mm_sub_pd(_mm_set1_pd(0.92f), _mm_mul_pd(_mm_set1_pd(0.6f), up))));
		b = _mm_cvttpd_epi32(_mm_mul_pd(a, _mm_add_pd(_mm_set1_pd(0.42f), _mm_mul_pd(_mm_set1_pd(0.36f), up))));
		add = _mm_unpacklo_epi32(_mm_or_si128(b, _mm_slli_epi32(g, 16)), r);
		current = _mm_set_epi32(0, 0, (int) pixel[stride], (int) pixel[0]);
		add = _mm_adds_epu8(current, _mm_packus_epi16(add, add));
		pixel[0] = (u32) _mm_cvtsi128_si32(add);
		pixel[stride] = (u32) _mm_cvtsi128_si32(_mm_srli_si128(add, 4));
		if (y + 3 < end) {
			pixel += stride * 2;
		}
	}
}
#endif

static void aurora(Gfx* g)
{
	const Box* cover = g->covered;
	int band;

	if (aurora_power < 0.02f || g->clip.y0 > (int) (330 * sc.zoom)) {
		return;
	}
	if (cover && (g->clip.y0 < cover->y0 || g->clip.y1 > cover->y1)) {
		cover = 0;
	}
	for (band = 0; band < 2; band++) {
		int x;

		for (x = g->clip.x0; x < g->clip.x1; x++) {
			Fold extra;
			const Fold* f;
			int y, end;

			if (cover && x >= cover->x0 && x < cover->x1) {
				x = cover->x1 - 1;
				continue;
			}
			if (x < FOLD_WIDTH) {
				f = &folds[band][x];
			}
			else {
				sample_fold(&extra, SKY_UNIT(x), band);
				f = &extra;
			}
			end = f->y1 < g->clip.y1 ? f->y1 : g->clip.y1;
			y = f->y0 < g->clip.y0 ? g->clip.y0 : f->y0;
#ifdef _MSC_VER
			if (y + 1 < end) {
				light_fold(f, g->im->px + y * g->im->w + x, g->im->w, y, end);
				y = end - ((end - y) & 1);
			}
#endif
			for (; y < end; y++) {
				float up = (f->low - SKY_UNIT(y)) / f->tall;
				int index = (int) (up * 255);
				float a = (float) curtain[index < 0 ? 0 : index > 255 ? 255 : index] * f->light;
				u32* o = g->im->px + y * g->im->w + x;

				*o = brighter(
					*o,
					(u32) (int) (a * (0.1f + 0.62f * up)),
					(u32) (int) (a * (0.92f - 0.6f * up)),
					(u32) (int) (a * (0.42f + 0.36f * up))
				);
			}
		}
	}
}

static void rainbow(Gfx* g)
{
	static const u32 colors[7] =
		{HEX(0xe04040), HEX(0xf08a30), HEX(0xf6d84a), HEX(0x58b858), HEX(0x3f9ad0), HEX(0x4a60c0), HEX(0x8a50b0)};
	float power = clampf(fx.rainbow, 0, 1) * clampf((26 - fx.rainbow) / 4, 0, 1) * (1 - clampf(sc.now.night * 2, 0, 1));
	float cx = 900;
	float cy = 590;
	int x;
	int y;

	if (fx.rainbow <= 0 || power < 0.02f) {
		return;
	}
	for (y = g->clip.y0; y < g->clip.y1 && y < (int) (566 * sc.zoom); y++) {
		u32* o = g->im->px + y * g->im->w;
		float dy = (float) y / sc.zoom - cy;

		for (x = g->clip.x0; x < g->clip.x1; x++) {
			float dx = ((float) x / sc.zoom - cx) * 0.94f;
			float d = dx * dx + dy * dy;
			float t;

			if (d < 380 * 380 || d > 416 * 416) {
				continue;
			}
			t = (416 - (float) sqrt(d)) / 36 * 6;
			o[x] = color_mix(
				o[x],
				color_mix(colors[(int) t], colors[(int) t + 1 > 6 ? 6 : (int) t + 1], t - (float) (int) t),
				0.42f * power * (float) sin(t / 6 * PI)
			);
		}
	}
}

static void shooting_star(Gfx* g)
{
	float t = fx.star;
	float x;
	float y;
	float a;

	if (t <= 0 || t > 1 || sc.now.night < 0.8f) {
		return;
	}
	x = fx.star_at.x + t * 170;
	y = fx.star_at.y + t * 62;
	a = (float) sin(t * PI);
	gfx_move(g, x - 60 * a, y - 22 * a);
	gfx_line(g, x, y);
	gfx_pen(g, 0.2f, 0.8f, 1.8f, color_alpha(HEX(0xfff6dc), 0.8f * a));
	fx_glow(g, x, y, 7, HEX(0xfff0c8), 0.9f * a);
}

#define STARS 22
static struct {
	float x, y, radius, power;
} stars[STARS];
static int star_count;

static void place_stars(void)
{
	u32 state = 1400;
	int i;

	star_count = 0;
	if (sc.now.night < 0.6f) {
		return;
	}
	for (i = 0; i < STARS; i++) {
		float x = rnd_float(&state, 636, SCENE_W);
		float y = rnd_float(&state, 8, 300);
		float a = (float) sin(sc.seconds * rnd_float(&state, 0.6f, 1.9f) + (float) i * 2.4f);

		if (a > 0.1f && !(x > 716 && x < 1128 && y > 44 && y < 156)) {
			stars[star_count].x = x;
			stars[star_count].y = y;
			stars[star_count].radius = 4.6f * a + 1;
			stars[star_count].power = 0.8f * a * (sc.now.night - 0.6f) * 2.5f * (1 - sc.rain);
			star_count++;
		}
	}
}

static void twinkle(Gfx* g)
{
	int i;
	for (i = 0; i < star_count; i++) {
		fx_glow(g, stars[i].x, stars[i].y, stars[i].radius, HEX(0xdfe8ff), stars[i].power);
	}
}

typedef struct {
	short x, y; /* its middle */
	float size;
	float speed;
} Drift;

typedef struct {
	const Image* image;
	float x, y, sx, sy, alpha;
	Box bounds;
} Cloud;

static Cloud sky_clouds[ART_STORM - ART_CLOUD + 4];
static int cloud_count;

static void place_cloud(const Image* image, float x, float y, float sx, float sy, float alpha)
{
	Cloud* c = sky_clouds + cloud_count++;
	float w = (float) image->w * sy / 2;
	float h = (float) image->h * sy / 2;

	c->image = image;
	c->x = x;
	c->y = y;
	c->sx = sx;
	c->sy = sy;
	c->alpha = alpha;
	/* Mirroring changes only the sign of sx. Allow for picture rounding at both edges. */
	c->bounds = box_make(
		(int) (x * sc.zoom - w) - 2,
		(int) (y * sc.zoom - h) - 2,
		(int) (x * sc.zoom + w) + 3,
		(int) (y * sc.zoom + h) + 3
	);
}

static void place_clouds(void)
{
	static const Drift fair[ART_STORM - ART_CLOUD] = {
		{690, 268, 0.72f, 1.9f},
		{1010, 316, 0.80f, 1.3f},
		{1130, 214, 0.62f, 2.8f},
		{840, 338, 0.52f, 0.9f},
		{590, 226, 0.66f, 3.3f}
	};
	static const Drift storm[4] =
		{{760, 262, 1.0f, -1}, {1070, 268, 1.05f, 1}, {920, 232, 0.86f, 1}, {640, 284, 0.9f, -1}};
	float alpha = 1 - 0.68f * smooth(fx.curtain);
	int i;

	cloud_count = 0;
	for (i = 0; i < ART_STORM - ART_CLOUD; i++) {
		const Image* im = sc.picture + ART_CLOUD + i;
		float half = (float) im->w / sc.zoom / 2;
		float w = half * fair[i].size;
		/* They cross the sky and come back from the left. */
		float x = 560 - w +
				  (float) fmod((float) fair[i].x - 560 + w + sc.seconds * fair[i].speed, SCENE_W - 560 + 2 * w + 20);

		place_cloud(im, x, fair[i].y, fair[i].size, fair[i].size, alpha);
	}
	for (i = 0; i < 4 && sc.rain > 0.01f; i++) {
		const Image* im = sc.picture + ART_STORM + (i & 1);
		float away = (1 - smooth(sc.rain)) * 90 * storm[i].speed;

		place_cloud(
			im,
			(float) storm[i].x + away + 7 * (float) sin(sc.seconds * 0.2f + (float) i),
			(float) storm[i].y - 18 * (1 - sc.rain),
			i > 1 ? -storm[i].size : storm[i].size,
			storm[i].size,
			clampf(sc.rain * 1.3f, 0, 1)
		);
	}
}

static void clouds(Gfx* g)
{
	Matrix keep = g->m;
	int i;

	for (i = 0; i < cloud_count; i++) {
		const Cloud* c = sky_clouds + i;
		const Image* im = c->image;
		Box b = box_cut(c->bounds, g->clip);

		if (box_empty(&b)) {
			continue;
		}
		g->alpha = c->alpha;
		gfx_translate(g, c->x, c->y);
		gfx_scale(g, c->sx, c->sy);
		gfx_picture(g, im, (float) -im->w / sc.zoom / 2, (float) -im->h / sc.zoom / 2);
		g->m = keep;
	}
	g->alpha = 1;
}

static void lightning(Gfx* g)
{
	u32 state = (u32) (int) (fx.bolt_x * 31);
	float x = fx.bolt_x;
	float y = 262;
	int i;

	if (fx.bolt <= 0) {
		return;
	}
	gfx_move(g, x, y);
	for (i = 0; i < 9; i++) {
		x += rnd_float(&state, -15, 13);
		y += rnd_float(&state, 12, 24);
		gfx_line(g, x, y);
	}
	gfx_pen(g, 3, 2, 0.6f, color_alpha(HEX(0xf4f2ff), clampf(fx.bolt * 2.4f, 0, 1)));
	fx_glow(g, fx.bolt_x, 270, 170, HEX(0xb8c0ff), 0.6f * fx.bolt);
}

/* The gilded sun or the moon. */
static void lamp_of_heaven(Gfx* g)
{
	int which = sc.moon ? ART_MOON : ART_SUN;
	const ArtFrame* f = art_frame(which);
	Matrix keep = g->m;
	float s = sc.moon ? 1 : 0.94f + 0.02f * (float) sin(sc.seconds * 0.9f);

	gfx_translate(g, sc.lamp_x, sc.lamp_y);
	gfx_scale(g, s, s);
	/* Rain veils it. The sun sets for the fireworks. */
	g->alpha = (1 - 0.5f * sc.rain) * (sc.moon ? 1 : 1 - smooth(fx.curtain));
	if (g->alpha > 0.004f) {
		gfx_picture(g, sc.picture + which, f->x, f->y);
	}
	g->alpha = 1;
	g->m = keep;
}

void fx_sky(Gfx* g)
{
	aurora(g);
	twinkle(g);
	rays(g);
	rainbow(g);
	lamp_of_heaven(g);
	shooting_star(g);
	heavens_sky(g);
	if (sc.title) {
		float ink = scene_ink();
		int x = (int) (sc.title_at.x * sc.zoom);
		int y = (int) (sc.title_at.y * sc.zoom);

		if (ink < 1) {
			image_blend(g->im, sc.title, x, y, &g->clip, 1);
		}
		if (ink > 0) {
			image_blend(g->im, sc.title + 1, x, y, &g->clip, ink);
		}
	}
	clouds(g);
	lightning(g);
	if (fx.flash > 0.02f) {
		fx_glow(g, fx.flash_at.x, fx.flash_at.y, 190, fx.flash_color, 0.34f * fx.flash);
	}
	draw_sparks(g, SPARK_SKY_LAYER);
}

/* ---- Weather ---- */

typedef struct {
	float x, y;
	float size, phase, tone;
} Flake;

typedef struct {
	float x, y;
	float start_x, start_y;
	float thick, power;
} Drop;

static Flake flakes[FLAKES];
static Drop drops[DROPS];
static int flake_count;
static int drop_count;

/* These paths repeat over whole scene units. Keep the quotient in int range. */
static double weather_wrap(double value, double span)
{
	double turns = value / span;

	if (turns > -2147483648.0 && turns < 2147483648.0) {
		return value - (int) turns * span;
	}
	return fmod(value, span);
}

static void place_flakes(float seconds)
{
	static struct {
		float x, y, fall;
	} path[FLAKES];
	static int season = -1;
	int i;

	if (season != sc.season) {
		u32 state = 4242;

		season = sc.season;
		flake_count = sc.season == WINTER ? FLAKES : sc.season == AUTUMN ? 26 : sc.season == SPRING ? 20 : 0;
		for (i = 0; i < flake_count; i++) {
			float x0 = rnd_float(&state, 0, SCENE_W + 60);
			float y0 = rnd_float(&state, 0, SCENE_H);
			float size = rnd_float(&state, 0.7f, 2.1f);
			float phase = rnd_float(&state, 0, 6.28f);
			float tone = rnd_float(&state, 0, 1);
			float fall = sc.season == WINTER ? 14 + size * 13 : 20 + size * 9;

			if (i % 12 == 5 && sc.season == WINTER) {
				size *= 1.9f; /* a few close to the eye */
			}
			path[i].x = x0;
			path[i].y = y0;
			path[i].fall = fall;
			flakes[i].size = size;
			flakes[i].phase = phase;
			flakes[i].tone = tone;
		}
	}
	for (i = 0; i < flake_count; i++) {
		Flake* f = flakes + i;

		f->y = (float) weather_wrap(path[i].y + seconds * path[i].fall, SCENE_H + 20) - 10;
		/* Near flakes shift most with the mouse. */
		f->x = (float) weather_wrap(
				   path[i].x - seconds * 5 + 12 * (float) sin(seconds * 0.5f + f->phase) +
					   sc.off[LAYER_FRONT] * f->size + SCENE_W * 40,
				   SCENE_W + 20
			   ) -
			   10;
	}
}

static void falling(Gfx* g, float seconds)
{
	int i;

	for (i = 0; i < flake_count; i++) {
		const Flake* f = flakes + i;
		float x = f->x;
		float y = f->y;
		float size = f->size;

		if (!seen(g, x - 5, y - 5, 10, 10)) {
			continue;
		}
		if (sc.season == WINTER) {
			gfx_ellipse(g, x, y, size, size);
			gfx_fill(
				g,
				color_alpha(color_mix(HEX(0xffffff), sc.now.light, 0.25f), size > 2.2f ? 0.4f : 0.45f + size * 0.2f)
			);
		}
		else {
			float turn = seconds * (1 + size) + f->phase;
			float wide = (float) fabs(cos(turn)) * 2.6f + 0.6f;
			Matrix keep = g->m;
			u32 c = sc.season == AUTUMN ? color_mix(HEX(0xc9622a), HEX(0xe0a63a), f->tone) : HEX(0xf6cfd6);

			gfx_translate(g, x, y);
			gfx_rotate(g, 0.7f * (float) sin(turn * 0.7f));
			gfx_ellipse(g, 0, 0, wide * (0.7f + size * 0.2f), 1.6f + size * 0.3f);
			gfx_fill(g, color_alpha(color_mul(c, sc.now.light), 0.9f));
			g->m = keep;
		}
	}
}

static void place_drops(float seconds)
{
	static struct {
		double y; /* Keep the full starting height returned on the x87 stack. */
		float x, len, lean, speed, period;
	} path[DROPS];
	static int ready;
	int i;

	drop_count = 0;
	if (!(sc.rain >= 0.03f)) {
		return;
	}
	if (!ready) {
		u32 state = 77;

		for (i = 0; i < DROPS; i++) {
			/* Far drops are many, short, slow and faint. Few fall close by. */
			int near_ = i % 13 == 0;
			int middle = !near_ && i % 4 == 0;
			float len = near_    ? rnd_float(&state, 19, 27)
						: middle ? rnd_float(&state, 10, 16)
								 : rnd_float(&state, 4, 8);
			float speed = near_ ? 760.0f : middle ? 560.0f : 400.0f;
			float lean = 0.2f + rnd_float(&state, -0.05f, 0.05f);
			float x0 = rnd_float(&state, 600, SCENE_W + 160);
			double y0 = rnd_float(&state, 0, 640);
			float power = (near_ ? 0.42f : middle ? 0.40f : 0.26f) * rnd_float(&state, 0.7f, 1.2f);
			float thick = near_ ? 1.3f : middle ? 0.9f : 0.6f;

			path[i].x = x0;
			path[i].y = y0;
			path[i].len = len;
			path[i].lean = lean;
			path[i].speed = speed;
			path[i].period = near_ ? 640.0f : 520.0f;
			drops[i].thick = thick;
			drops[i].power = power;
		}
		ready = 1;
	}
	/* Include the last whole index without rounding a partial drop up. */
	drop_count = sc.rain >= 1 ? DROPS : (int) (DROPS * (double) sc.rain) + 1;
	for (i = 0; i < drop_count; i++) {
		float y = (float) weather_wrap(path[i].y + seconds * path[i].speed, path[i].period) + 200;

		drops[i].x = path[i].x - (y - 200) * path[i].lean;
		drops[i].y = y;
	}
	/* Anchor the streaks to the rounded positions, even on x87. */
	for (i = 0; i < drop_count; i++) {
		drops[i].start_x = drops[i].x + path[i].len * path[i].lean;
		drops[i].start_y = drops[i].y - path[i].len;
	}
}

static void rain(Gfx* g)
{
	int i;

	for (i = 0; i < drop_count; i++) {
		const Drop* d = drops + i;

		if (!seen(g, d->x - 8, d->y - 30, 16, 34)) {
			continue;
		}
		gfx_move(g, d->start_x, d->start_y);
		gfx_line(g, d->x, d->y);
		gfx_pen(
			g,
			0.2f,
			d->thick * 0.7f,
			d->thick,
			color_alpha(color_mix(HEX(0xe6eef4), sc.now.light, 0.35f), d->power)
		);
	}
}

static void fireflies(Gfx* g, float seconds)
{
	int i;

	if (sc.season != SUMMER || sc.now.night < 0.7f || sc.rain > 0.3f) {
		return;
	}
	for (i = 0; i < 20; i++) {
		float t = seconds * 0.23f + (float) i * 7.3f;
		float x = (i < 11 ? 1080.0f : 900.0f) + 110 * (float) sin(t * 0.7f + (float) i) + 18 * (float) sin(t * 2.3f);
		float y = (i < 11 ? 668.0f : 512.0f) + 22 * (float) sin(t * 1.1f + (float) i * 2) + 7 * (float) sin(t * 3.7f);
		float a = clampf(1.6f * (float) sin(seconds * 1.7f + (float) i * 1.9f), 0, 1);

		fx_glow(g, x, y, 9, HEX(0xc6f04a), 0.3f * a);
		fx_glow(g, x, y, 2, HEX(0xf4ffb0), a);
	}
}

void fx_weather(Gfx* g)
{
	draw_sparks(g, SPARK_RAIN_LAYER);
	falling(g, sc.seconds);
	rain(g);
	fireflies(g, sc.seconds);
}

float fx_flash(void)
{
	return fx.flash > fx.bolt * 0.8f ? fx.flash : fx.bolt * 0.8f;
}

void fx_shower(void)
{
	fx.shower = sc.rain > 0.5f ? 0.01f : 17;
	fx.bolt_in = 1.6f;
}

/* ---- Time ---- */

static float toward(float v, float to, float step)
{
	return v < to ? (v + step > to ? to : v + step) : (v - step < to ? to : v - step);
}

/* Sample wakes at the reference 60 Hz and advance the wave grid at 50 Hz.
 * Catch up at most a tenth of a second after a pause. */
static void stir_water(float step)
{
	float active = clampf(step, 0, 0.1f);

	fx.wake_time += step - active;
	fx.wake_due += (double) active * WAKE_HZ;
	/* Float steps can undershoot a tick boundary by a fraction of a microsecond. */
	while (fx.wake_due >= 1 - 0.00001) {
		int i;

		fx.wake_due -= 1;
		fx.wake_time += 1.0 / WAKE_HZ;
		life_wake((float) fx.wake_time);
		fx.wave_phase += WAVE_HZ;
		if (fx.wave_phase >= WAKE_HZ) {
			fx.wave_phase -= WAKE_HZ;
			move_water();
		}
		for (i = 0; i < (int) (sc.rain * 7); i++) {
			float x = rnd_float(&fx.rain_seed, 600, SCENE_W);
			float y = rnd_float(&fx.rain_seed, WATER_Y + 4, SCENE_H - 4);

			fx_touch(x, y, 0.75f);
		}
	}
}

void fx_step(float step)
{
	int i;

	move_sparks(step);
	fx.flash = toward(fx.flash, 0, step * 2.2f);
	fx.bolt = toward(fx.bolt, 0, step * 3.4f);
	for (i = 0; i < 3; i++) {
		static const float white[3] = {0.80f, 0.86f, 1.15f};
		float c = (float) (fx.flash_color >> (16 - 8 * i) & 255) / 255;

		/* Lightning flickers, fire does not. */
		sc.flash[i] = c * c * fx.flash * fx.flash * 0.75f +
					  white[i] * fx.bolt * fx.bolt * (0.65f + 0.35f * (float) sin(fx.bolt * 40));
	}
	/* Fireworks. */
	fx.curtain = toward(fx.curtain, fx.show > SHOW_END ? 1.0f : 0.0f, step * 1.7f);
	fx.big_age += step;
	sc.dim = toward(sc.dim, fx.show > SHOW_END ? 0.78f * (1 - sc.now.night * 0.85f) : 0, step * 1.5f);
	if (fx.show > SHOW_END) {
		int last = fx.show > FINALE && fx.show - step <= FINALE;

		fx.show -= step;
		fx.show_age += step;
		fx.rocket_in -= step;
		if (last) {
			/* All together at the end: the charge in the free sky at the left, the rest beside it. */
			for (i = 0; i < 5; i++) {
				static const short at[5][3] =
					{{800, 240, 0}, {1085, 250, 1}, {985, 200, 2}, {930, 236, 3}, {1140, 214, 3}};

				if (!i || !by_lamp(at[i][0], at[i][1])) {
					rocket(at[i][0], at[i][1], i ? 1.15f : 1.0f, at[i][2]);
				}
			}
		}
		else if (fx.rocket_in < 0 && fx.show > FINALE + 0.4f) {
			int big = fx.rockets % 7 == 2;
			float x = big ? (fx.rockets & 8 ? 1080.0f : 800.0f) + roll(-8, 8) : roll(690, 1150);
			float high = big ? 236 : roll(196, 330);

			/* The charge has the sky around it for itself. */
			if (big) {
				fx.big_x = x;
				fx.big_age = 0;
			}
			else if (fx.big_age < 3.6f && fabs(x - fx.big_x) < 150) {
				x = fx.big_x < 940 ? roll(960, 1150) : roll(690, 910);
			}

			rocket(x, high, big ? 1.05f : roll(0.75f, 1), big ? 0 : 1 + fx.rockets % 3);
			fx.rocket_in = big ? 1.4f : roll(0.16f, 0.42f);
		}
	}
	/* A shower comes, and a rainbow follows it by day. */
	if (fx.shower > 0) {
		fx.shower -= step;
		if (fx.shower <= 0 && sc.now.night < 0.4f) {
			fx.rainbow = 26;
		}
		fx.bolt_in -= step;
		if (fx.bolt_in < 0 && sc.rain > 0.6f) {
			fx.bolt = 1;
			fx.bolt_x = roll(690, 1160);
			fx.bolt_in = roll(2.4f, 6);
			/* Sound is slower than light. */
			fx.thunder = roll(0.25f, 1.1f);
		}
	}
	else if (fx.rainbow > 0) {
		fx.rainbow -= step;
	}
	if (fx.thunder > 0) {
		fx.thunder -= step;
		if (fx.thunder <= 0) {
			sound_play(SOUND_THUNDER, 0.75f, sound_pan(fx.bolt_x));
		}
	}
	sc.rain = toward(sc.rain, fx.shower > 0 ? 1.0f : 0.0f, step * 0.55f);
	stir_water(step);
	/* A star falls now and then. */
	fx.star = fx.star > 0 ? fx.star + step * 1.25f : 0;
	if (fx.star > 1) {
		fx.star = 0;
	}
	fx.star_in -= step;
	if (fx.star_in < 0) {
		fx.star_in = roll(6, 17);
		fx.star = 0.01f;
		fx.star_at.x = roll(640, 1040);
		fx.star_at.y = roll(166, 236);
	}
}
