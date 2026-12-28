#include "effects.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define SPARKS 1500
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
	u32 dice;
	float pool[2][POOL_H][POOL_W];
	int front;
	unsigned char stirred[POOL_H];
	/* Fireworks. */
	float show;
	float show_age;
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

void fx_glow(Gfx* g, float x, float y, float r, u32 color, float power)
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
	int i;
	int j;

	if (pr < 0.5f || power <= 0.004f || box_empty(&b)) {
		return;
	}
	k = 1 / (pr * pr);
	for (j = b.y0; j < b.y1; j++) {
		u32* o = g->im->px + j * g->im->w;
		float dy = (float) j + 0.5f - py;

		for (i = b.x0; i < b.x1; i++) {
			float dx = (float) i + 0.5f - px;
			float f = 1 - (dx * dx + dy * dy) * k;

			if (f > 0) {
				f *= f;
				o[i] = brighter(o[i], (u32) (int) (cr * f), (u32) (int) (cg * f), (u32) (int) (cb * f));
			}
		}
	}
}

/* ---- Sparks ---- */

static Spark* spark(int kind, float x, float y, float vx, float vy, float span, float size, u32 color)
{
	Spark* s = fx.spark + fx.next;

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

static void burst(float x, float y, int style)
{
	u32 a = fx.color[fx.rockets % 3];
	u32 b = fx.color[(fx.rockets + 1) % 3];
	int i;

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
		for (i = 0; i < 110; i++) {
			float t = roll(0, 2 * PI);
			float v = 108 * (float) sqrt(roll(0.02f, 1));

			spark(
				SPARK_BALL,
				x,
				y,
				v * (float) cos(t),
				v * (float) sin(t),
				roll(1.2f, 2),
				roll(1.6f, 2.7f),
				i & 1 ? a : b
			);
		}
		break;
	case 2: /* a ring around a small ball */
		for (i = 0; i < 100; i++) {
			float t = (float) i * 2 * PI / 64;
			float v = i < 64 ? 104.0f : roll(10, 48);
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
		for (i = 0; i < 90; i++) {
			float t = roll(0, 2 * PI);
			float v = 84 * (float) sqrt(roll(0.1f, 1));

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
	int i;
	int inside = 0;

	fx.show = seconds;
	fx.show_age = 0;
	fx.rocket_in = 0.25f;
	fx.rockets = 0;
	for (i = 0; i < 3; i++) {
		int t = i == 2 ? arms->charge_tincture : arms->tincture[i];
		u32 c = t == SABLE ? HEX(0xcfd6ff) : t == OR ? HEX(0xffc640) : tincture_color(t);

		/* Fire shows a color brighter than cloth does. */
		fx.color[i] = color_mix(c, HEX(0xffffff), 0.16f);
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

static void move_sparks(float step)
{
	int i;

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
			float t = 1 - clampf(s->age / 0.75f, 0, 1);
			float fall = s->age > 1.5f ? (s->age - 1.5f) * (s->age - 1.5f) * 11 : 0;

			t = 1 - t * t * t;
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

static void draw_sparks(Gfx* g, int first, int last)
{
	int i;

	for (i = 0; i < SPARKS; i++) {
		const Spark* s = fx.spark + i;
		float left;
		float power;

		if (s->age >= s->span || s->age < 0 || s->kind < first || s->kind > last) {
			continue;
		}
		left = 1 - s->age / s->span;
		power = left > 0.4f ? 1 : left / 0.4f;
		if (s->kind == SPARK_BALL || s->kind == SPARK_SHAPE) {
			/* They crackle as they die. */
			power *= 0.72f + 0.28f * (float) sin(s->age * 31 + (float) i);
		}
		fx_glow(g, s->x, s->y, s->size * 3.4f, s->color, 0.34f * power);
		fx_glow(g, s->x, s->y, s->size * 1.25f, color_mix(s->color, HEX(0xffffff), 0.5f), power);
	}
}

void fx_over(Gfx* g)
{
	draw_sparks(g, SPARK_GOLD, SPARK_STREAM);
	draw_sparks(g, SPARK_EMBER, SPARK_EMBER);
}

int fx_over_alive(void)
{
	int i;

	for (i = 0; i < SPARKS; i++) {
		if (fx.spark[i].age < fx.spark[i].span && over_charter(fx.spark[i].kind)) {
			return 1;
		}
	}
	return 0;
}

/* ---- The river ---- */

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
}

void fx_splash(float x, float y)
{
	int i;

	fx_touch(x, y, 3.4f);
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
	unsigned char next[POOL_H];
	int x;
	int y;

	memset(next, 0, sizeof(next));
	for (y = 1; y < POOL_H - 1; y++) {
		float most = 0;

		if (!fx.stirred[y] && !fx.stirred[y - 1] && !fx.stirred[y + 1]) {
			continue;
		}
		for (x = 1; x < POOL_W - 1; x++) {
			float v = (now[y][x - 1] + now[y][x + 1] + now[y - 1][x] + now[y + 1][x]) * 0.5f - old[y][x];

			v *= 0.978f;
			if (v < 0.0008f && v > -0.0008f) {
				v = 0;
			}
			old[y][x] = v;
			if (v > most) {
				most = v;
			}
			else if (-v > most) {
				most = -v;
			}
		}
		next[y] = most > 0;
	}
	memcpy(fx.stirred, next, sizeof(next));
	fx.front = !fx.front;
}

static u32 mean(u32 a, u32 b)
{
	return ((a ^ b) >> 1 & 0x7f7f7f7fu) + (a & b);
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
			int i;

			for (i = 0; i < step; i++) {
				if (x + i >= g->clip.x0 && x + i < g->clip.x1) {
					o[x + i] = color_mix(
						o[x + i],
						c,
						k * clampf(((a + (b - a) * (float) i / (float) step) - 0.24f) * 1.7f, 0, 1)
					);
				}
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

void fx_water(Gfx* g)
{
	static u16 cell[4096];
	static int cells;
	const Image* im = g->im;
	int top = (int) (WATER_Y * sc.zoom);
	int w = im->w;
	u32 deep = color_mul(HEX(0x2f5560), color_mix(sc.now.light, HEX(0xffffff), 0.1f));
	u32 shine = color_mix(sc.now.sky[3], HEX(0xffffff), 0.35f);
	float bend = 2.2f * sc.zoom;
	int y;
	int x;

	deep = color_mix(deep, HEX(0x0c1624), sc.dim * 0.7f);
	shine = color_mix(shine, HEX(0x1c2638), sc.dim * 0.8f);
	if (cells != w) {
		cells = w;
		for (x = 0; x < w && x < 4096; x++) {
			int c = (int) ((float) x / sc.zoom / 3) + 1;

			cell[x] = (u16) (c > POOL_W - 2 ? POOL_W - 2 : c);
		}
	}
	for (y = top > g->clip.y0 ? top : g->clip.y0; y < g->clip.y1; y++) {
		float d = (float) (y - top) / sc.zoom;
		float depth = d / (SCENE_H - WATER_Y);
		int from =
			top - 1 - (int) ((d * 1.14f + (float) sin(d * 0.4f - sc.seconds * 1.4f) * (0.4f + 1.4f * depth)) * sc.zoom);
		int shift = (int) floor(water_wave(d, sc.seconds) * sc.zoom + 0.5f);
		/* Four rows give one, further apart toward the viewer: the reflection gets soft. */
		int reach = (int) ((0.8f + 4.2f * depth) * sc.zoom);
		int apart = (reach * 2 + 1) / 3;
		int tint = (int) ((0.24f + 0.34f * depth) * 256);
		float crest = (float) sin(d * (1.15f - 0.72f * depth) - sc.seconds * 0.9f) +
					  0.5f * (float) sin(d * 0.31f + sc.seconds * 0.5f);
		int band = (int) (clampf(crest - 0.9f, 0, 1) * 90 * (1 - depth * 0.3f));
		int cy = (int) d + 1;
		int live;
		const float* row;
		u32* o = im->px + y * w;
		int a0;
		int a1;
		int a2;
		int a3;
		u32 trb;
		u32 tgg;
		u32 keep = 256 - (u32) tint;
		int lowest = top - 1;

		cy = cy > POOL_H - 2 ? POOL_H - 2 : cy;
		live = fx.stirred[cy];
		row = fx.pool[fx.front][cy];
		trb = (deep & 0x00ff00ffu) * (u32) tint;
		tgg = (deep >> 8 & 0xffu) * (u32) tint;
		from -= reach;
		a0 = (from < 0 ? 0 : from > lowest ? lowest : from) * w;
		a1 = (from + apart < 0 ? 0 : from + apart > lowest ? lowest : from + apart) * w;
		a2 = (from + 2 * apart < 0 ? 0 : from + 2 * apart > lowest ? lowest : from + 2 * apart) * w;
		a3 = (from + 3 * apart < 0 ? 0 : from + 3 * apart > lowest ? lowest : from + 3 * apart) * w;
		for (x = g->clip.x0; x < g->clip.x1; x++) {
			int sx = x + shift;
			int light = band;
			u32 c;
			u32 rb;
			u32 gg;

			if (live) {
				const float* p = row + cell[x < 4096 ? x : 4095];
				float dx = p[1] - p[-1];
				float dy = p[POOL_W] - p[-POOL_W];

				if (dx != 0 || dy != 0) {
					sx += (int) (dx * bend * 2.4f + dy * bend);
					light += (int) ((dy - dx * 0.5f) * 105);
				}
			}
			sx = sx < 1 ? 1 : sx >= w - 1 ? w - 2 : sx;
			c = mean(mean(im->px[a0 + sx], im->px[a1 + sx + 1]), mean(im->px[a2 + sx - 1], im->px[a3 + sx]));
			rb = ((c & 0x00ff00ffu) * keep + trb) >> 8 & 0x00ff00ffu;
			gg = ((c >> 8 & 0xffu) * keep + tgg) >> 8 & 0xffu;
			if (light > 0) {
				u32 k = light > 150 ? 150 : (u32) light;

				rb = (rb * (256 - k) + (shine & 0x00ff00ffu) * k) >> 8 & 0x00ff00ffu;
				gg = (gg * (256 - k) + (shine >> 8 & 0xffu) * k) >> 8 & 0xffu;
			}
			else if (light < 0) {
				u32 k = light < -110 ? 146 : (u32) (256 + light);

				rb = rb * k >> 8 & 0x00ff00ffu;
				gg = gg * k >> 8 & 0xffu;
			}
			o[x] = 0xff000000u | rb | gg << 8;
		}
	}
	glints(g, sc.seconds);
	fog(g, WATER_Y, 624, fog_power());
}

/* ---- Sky ---- */

static void rays(Gfx* g)
{
	/* Long soft beams turn slowly around the sun. */
	int i;
	float r = 250;
	u32 c = color_mix(HEX(0xfff0c0), HEX(0xffb070), clampf(sc.now.night * 2, 0, 1));
	float power = (0.1f + 0.12f * clampf(sc.now.night * 3, 0, 1)) * (1 - sc.rain) * (1 - sc.dim);

	if (sc.moon || sc.now.night > 0.75f || power < 0.01f || !seen(g, sc.lamp_x - r, sc.lamp_y - r, 2 * r, 2 * r)) {
		return;
	}
	for (i = 0; i < 11; i++) {
		float a = sc.seconds * 0.028f + (float) i * 2 * PI / 11;
		float w = 0.07f + 0.05f * (float) sin(sc.seconds * 0.31f + (float) i * 2.1f);

		gfx_move(g, sc.lamp_x, sc.lamp_y);
		gfx_line(g, sc.lamp_x + r * (float) cos(a - w), sc.lamp_y + r * (float) sin(a - w));
		gfx_line(g, sc.lamp_x + r * (float) cos(a + w), sc.lamp_y + r * (float) sin(a + w));
	}
	gfx_fill_radial(g, sc.lamp_x, sc.lamp_y, r, color_alpha(c, power * 2.4f), color_alpha(c, 0));
}

static void aurora(Gfx* g)
{
	/* Curtains of northern light stand over winter nights. */
	static u8 shape[256];
	static unsigned char ready;
	float power = sc.season == WINTER ? clampf((sc.now.night - 0.75f) * 4, 0, 1) * (1 - sc.rain) : 0;
	int band;
	int i;

	if (power < 0.02f || g->clip.y0 > (int) (330 * sc.zoom)) {
		return;
	}
	if (!ready) {
		for (i = 0; i < 256; i++) {
			float t = (float) i / 255;

			/* Sharp below, fading far above. */
			shape[i] = (u8) (255 * (t < 0.06f ? t / 0.06f : (float) exp(-(t - 0.06f) * 3.1f)) * (1 - t));
		}
		ready = 1;
	}
	for (band = 0; band < 2; band++) {
		float z = sc.zoom;
		int x;

		for (x = g->clip.x0; x < g->clip.x1; x++) {
			float ux = (float) x / z;
			float t = sc.seconds * 0.11f + (float) band * 40;
			float low = 286 - (float) band * 52 + 26 * (float) sin(ux * 0.011f + t * 0.8f) +
						34 * (noise1(ux / 90 + t * 0.5f, 81 + band) - 0.5f);
			float tall = 150 + 70 * noise1(ux / 40 - t, 83 + band);
			float light = noise1(ux / 70 - t * 0.7f, 85 + band);
			int y0;
			int y1;
			int y;

			/* Fine folds run along the curtain. */
			light =
				light * light * (0.45f + 0.75f * noise1(ux / 6 + t * 2.2f, 87 + band)) * power * (band ? 0.75f : 1.0f);
			if (light < 0.02f) {
				continue;
			}
			y0 = (int) ((low - tall) * z);
			y1 = (int) (low * z);
			y0 = y0 < g->clip.y0 ? g->clip.y0 : y0;
			for (y = y0; y < y1 && y < g->clip.y1; y++) {
				float up = (low - (float) y / z) / tall;
				float a = (float) shape[(int) (up * 255)] * light;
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

static void twinkle(Gfx* g)
{
	u32 state = 1400;
	int i;

	if (sc.now.night < 0.6f) {
		return;
	}
	for (i = 0; i < 22; i++) {
		float x = rnd_float(&state, 636, SCENE_W);
		float y = rnd_float(&state, 8, 300);
		float a = (float) sin(sc.seconds * rnd_float(&state, 0.6f, 1.9f) + (float) i * 2.4f);

		if (a > 0.1f && !(x > 716 && x < 1128 && y > 44 && y < 156)) {
			fx_glow(g, x, y, 4.6f * a + 1, HEX(0xdfe8ff), 0.8f * a * (sc.now.night - 0.6f) * 2.5f * (1 - sc.rain));
		}
	}
}

static void clouds(Gfx* g)
{
	int i;

	for (i = 0; i < CLOUDS; i++) {
		const Cloud* c = sc.cloud + i;
		float x = c->x;

		if (c->speed > 0) {
			/* They cross the sky and come back from the left. */
			x = 560 - c->w + (float) fmod(c->x - 560 + c->w + sc.seconds * c->speed, SCENE_W - 560 + c->w + 20);
		}
		image_blend(g->im, &c->im, (int) (x * sc.zoom), (int) (c->y * sc.zoom), &g->clip, 1);
	}
	for (i = 0; i < STORMS && sc.rain > 0.01f; i++) {
		const Cloud* c = sc.storm + i;
		float x =
			c->x + 40 * (1 - smooth(sc.rain)) * (i & 1 ? 1.0f : -1.0f) + 6 * (float) sin(sc.seconds * 0.2f + (float) i);

		image_blend(
			g->im,
			&c->im,
			(int) (x * sc.zoom),
			(int) ((c->y - 16 * (1 - sc.rain)) * sc.zoom),
			&g->clip,
			sc.rain * 0.94f
		);
	}
}

static void lightning(Gfx* g)
{
	u32 state = (u32) (int) (fx.bolt_x * 31);
	float x = fx.bolt_x;
	float y = 236;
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

/* Night falls over the picture during the fireworks and in the rain. */
static void darken(Gfx* g, float dark)
{
	int k = (int) (dark * 256);
	int x;
	int y;
	u32 keep;

	if (k < 3) {
		return;
	}
	keep = (u32) (256 - k);
	for (y = g->clip.y0; y < g->clip.y1; y++) {
		u32* o = g->im->px + y * g->im->w;

		for (x = g->clip.x0; x < g->clip.x1; x++) {
			u32 c = o[x];

			o[x] = 0xff000000u | (((c & 0x00ff00ffu) * keep + 0x000a001eu * (u32) k) >> 8 & 0x00ff00ffu) |
				   (((c >> 8 & 0xffu) * keep + 0x10u * (u32) k) >> 8 & 0xffu) << 8;
		}
	}
}

void fx_sky(Gfx* g)
{
	rays(g);
	aurora(g);
	twinkle(g);
	shooting_star(g);
	if (sc.title) {
		image_blend(g->im, sc.title, (int) (sc.title_at.x * sc.zoom), (int) (sc.title_at.y * sc.zoom), &g->clip, 1);
	}
	clouds(g);
	rainbow(g);
	darken(g, sc.dim > 0 || sc.rain > 0 ? clampf(sc.dim * 0.8f + sc.rain * 0.16f * (1 - sc.now.night), 0, 0.85f) : 0);
	lightning(g);
	if (fx.flash > 0.02f) {
		fx_glow(g, fx.flash_at.x, fx.flash_at.y, 190, fx.flash_color, 0.34f * fx.flash);
	}
	draw_sparks(g, SPARK_BALL, SPARK_ROCKET);
}

/* ---- Weather ---- */

static void falling(Gfx* g, float seconds)
{
	u32 state = 4242;
	int i;
	int n = sc.season == WINTER ? 190 : sc.season == AUTUMN ? 26 : sc.season == SPRING ? 20 : 0;

	for (i = 0; i < n; i++) {
		float x0 = rnd_float(&state, 0, SCENE_W + 60);
		float y0 = rnd_float(&state, 0, SCENE_H);
		float size = rnd_float(&state, 0.7f, 2.1f);
		float phase = rnd_float(&state, 0, 6.28f);
		float tone = rnd_float(&state, 0, 1);
		float fall = sc.season == WINTER ? 14 + size * 13 : 20 + size * 9;
		float y;
		float x;

		if (i % 12 == 5 && sc.season == WINTER) {
			size *= 1.9f; /* a few close to the eye */
		}
		y = (float) fmod(y0 + seconds * fall, SCENE_H + 20) - 10;
		/* Near flakes shift most with the mouse. */
		x = (float) fmod(
				x0 - seconds * 5 + 12 * (float) sin(seconds * 0.5f + phase) + sc.off[LAYER_FRONT] * size + SCENE_W * 40,
				SCENE_W + 20
			) -
			10;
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
			float turn = seconds * (1 + size) + phase;
			float wide = (float) fabs(cos(turn)) * 2.6f + 0.6f;
			Matrix keep = g->m;
			u32 c = sc.season == AUTUMN ? color_mix(HEX(0xc9622a), HEX(0xe0a63a), tone) : HEX(0xf6cfd6);

			gfx_translate(g, x, y);
			gfx_rotate(g, 0.7f * (float) sin(turn * 0.7f));
			gfx_ellipse(g, 0, 0, wide * (0.7f + size * 0.2f), 1.6f + size * 0.3f);
			gfx_fill(g, color_alpha(color_mul(c, sc.now.light), 0.9f));
			g->m = keep;
		}
	}
}

static void rain(Gfx* g, float seconds)
{
	u32 state = 77;
	int i;

	if (sc.rain < 0.03f) {
		return;
	}
	for (i = 0; i < 230; i++) {
		float speed = rnd_float(&state, 420, 640);
		float x0 = rnd_float(&state, 600, SCENE_W + 160);
		float y = (float) fmod(rnd_float(&state, 0, 500) + seconds * speed, 520) + 220;
		float x = x0 - (y - 220) * 0.2f;
		float len = speed * 0.032f;

		if ((float) i > 230 * sc.rain || !seen(g, x - 6, y - 24, 12, 28)) {
			continue;
		}
		gfx_move(g, x + len * 0.2f, y - len);
		gfx_line(g, x, y);
		gfx_pen(g, 0.2f, 0.7f, 1, color_alpha(color_mix(HEX(0xe6eef4), sc.now.light, 0.35f), 0.5f));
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
	draw_sparks(g, SPARK_DROP, SPARK_DROP);
	falling(g, sc.seconds);
	rain(g, sc.seconds);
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

void fx_step(float step)
{
	int i;

	move_sparks(step);
	if (step > 0) {
		move_water();
	}
	fx.flash = toward(fx.flash, 0, step * 2.2f);
	fx.bolt = toward(fx.bolt, 0, step * 3.4f);
	/* Fireworks. */
	sc.dim = toward(sc.dim, fx.show > 0 ? 0.78f * (1 - sc.now.night * 0.85f) : 0, step * 1.5f);
	if (fx.show > 0) {
		fx.show -= step;
		fx.show_age += step;
		fx.rocket_in -= step;
		if (fx.rocket_in < 0 && fx.show > 1) {
			int big = fx.rockets % 7 == 2;
			float x = big ? 900 + roll(-20, 40) : roll(690, 1150);
			float rise = big ? 1.05f : roll(0.75f, 1);
			float high = big ? 262 : roll(196, 330);
			Spark* s = spark(
				SPARK_ROCKET,
				x,
				470,
				roll(-12, 12),
				(high - 470 - 30 * rise * rise) / rise,
				rise,
				2.2f,
				HEX(0xffe0a0)
			);

			s->tx = big ? 0.0f : 1.0f + (float) (fx.rockets % 3);
			fx.rockets++;
			fx.rocket_in = big ? 0.8f : roll(0.16f, 0.42f);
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
		}
	}
	else if (fx.rainbow > 0) {
		fx.rainbow -= step;
	}
	sc.rain = toward(sc.rain, fx.shower > 0 ? 1.0f : 0.0f, step * 0.55f);
	for (i = 0; i < (int) (sc.rain * 7); i++) {
		fx_touch(roll(600, SCENE_W), roll(WATER_Y + 4, SCENE_H - 4), 0.75f);
	}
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
