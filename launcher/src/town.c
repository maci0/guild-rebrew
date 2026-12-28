#include "town.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

Town sc;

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
	float z = sc.zoom;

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

float scene_night(float hour, int season)
{
	Hour h;

	light_at(&h, solar(hour, season));
	return h.night;
}

u32 lit(u32 base, float far_, float shade)
{
	u32 c = color_mul(base, sc.now.light);

	if (shade > 0) {
		c = color_mix(c, HEX(0x180f1c), shade);
	}
	else if (shade < 0) {
		c = color_mix(c, color_mul(HEX(0xfff6dc), sc.now.light), -shade);
	}
	return color_mix(c, sc.now.haze, far_);
}

u32 ink(float far_)
{
	return color_mix(color_mix(INK, HEX(0x0a0c1c), sc.now.night * 0.7f), sc.now.haze, far_ * 0.9f);
}

/* ---- Sky ---- */

static void sun(Gfx* g, float x, float y, float r)
{
	u32 gold = color_mix(HEX(0xf6c445), HEX(0xf08a3c), clampf(sc.now.night * 1.6f, 0, 1));
	u32 deep = color_mix(HEX(0xd98a1e), HEX(0xb94a22), clampf(sc.now.night * 1.6f, 0, 1));
	int i;

	gfx_ellipse(g, x, y, r * 4.6f, r * 4.6f);
	gfx_fill_radial(g, x, y, r * 4.6f, color_alpha(HEX(0xfff0b8), 0.55f), color_alpha(HEX(0xfff0b8), 0));
	/* Straight and flaming rays by turns, as in old almanacs. */
	for (i = 0; i < 16; i++) {
		Matrix keep = g->m;

		gfx_translate(g, x, y);
		gfx_rotate(g, (float) i * PI / 8);
		if (i & 1) {
			gfx_move(g, -r * 0.17f, -r * 1.02f);
			gfx_cubic(g, -r * 0.34f, -r * 1.3f, r * 0.12f, -r * 1.36f, -r * 0.04f, -r * 1.72f);
			gfx_cubic(g, r * 0.26f, -r * 1.42f, -r * 0.06f, -r * 1.3f, r * 0.17f, -r * 1.02f);
		}
		else {
			gfx_move(g, -r * 0.17f, -r * 1.02f);
			gfx_line(g, 0, -r * 1.66f);
			gfx_line(g, r * 0.17f, -r * 1.02f);
		}
		gfx_fill(g, i & 1 ? deep : gold);
		g->m = keep;
	}
	gfx_ellipse(g, x, y, r, r);
	gfx_fill(g, deep);
	gfx_ellipse(g, x, y, r * 0.92f, r * 0.92f);
	gfx_fill_linear(g, x - r, y - r, color_mix(gold, HEX(0xffffff), 0.35f), x + r, y + r, gold);
	/* Its calm face. */
	for (i = -1; i <= 1; i += 2) {
		float s = (float) i;

		gfx_move(g, x + s * r * 0.16f, y - r * 0.2f);
		gfx_quad(g, x + s * r * 0.36f, y - r * 0.38f, x + s * r * 0.56f, y - r * 0.18f);
		gfx_pen(g, r * 0.03f, r * 0.075f, r * 0.03f, deep);
		gfx_move(g, x + s * r * 0.2f, y - r * 0.02f);
		gfx_quad(g, x + s * r * 0.35f, y + r * 0.1f, x + s * r * 0.5f, y - r * 0.02f);
		gfx_pen(g, r * 0.03f, r * 0.07f, r * 0.03f, deep);
		gfx_ellipse(g, x + s * r * 0.52f, y + r * 0.26f, r * 0.13f, r * 0.1f);
		gfx_fill(g, color_alpha(HEX(0xe2702c), 0.4f));
	}
	gfx_move(g, x + r * 0.02f, y - r * 0.1f);
	gfx_quad(g, x - r * 0.02f, y + r * 0.16f, x - r * 0.1f, y + r * 0.24f);
	gfx_quad(g, x, y + r * 0.32f, x + r * 0.1f, y + r * 0.25f);
	gfx_pen(g, r * 0.03f, r * 0.06f, r * 0.03f, deep);
	gfx_move(g, x - r * 0.24f, y + r * 0.44f);
	gfx_quad(g, x, y + r * 0.62f, x + r * 0.24f, y + r * 0.44f);
	gfx_pen(g, r * 0.02f, r * 0.09f, r * 0.02f, deep);
}

static void moon(Gfx* g, float x, float y, float r)
{
	u32 silver = HEX(0xf3ecd2);
	u32 dim = HEX(0xb9b59c);
	int i;

	for (i = 3; i >= 0; i--) {
		float k = r * (1.45f + (float) i * 0.75f);

		gfx_ellipse(g, x, y, k, k);
		gfx_fill(g, color_alpha(HEX(0xcfd8f2), 0.045f));
	}
	/* The dark part shows faintly, the crescent looks to the left. */
	gfx_ellipse(g, x, y, r, r);
	gfx_fill(g, color_alpha(HEX(0x8f9ac6), 0.22f));
	gfx_move(g, x + r * 0.26f, y - r * 0.966f);
	gfx_arc(g, x, y, r, -PI / 2 + 0.263f, -PI / 2 + 0.263f - (2 * PI - 0.9f) / 1.55f);
	gfx_line(g, x + r * 0.26f, y + r * 0.94f);
	/* The inner edge is a profile. */
	gfx_cubic(g, x - r * 0.12f, y + r * 0.74f, x - r * 0.24f, y + r * 0.58f, x - r * 0.2f, y + r * 0.42f);
	gfx_quad(g, x - r * 0.04f, y + r * 0.4f, x - r * 0.12f, y + r * 0.3f);
	gfx_quad(g, x - r * 0.04f, y + r * 0.24f, x - r * 0.16f, y + r * 0.18f);
	gfx_quad(g, x + r * 0.06f, y + r * 0.12f, x + r * 0.04f, y + r * 0.04f);
	gfx_quad(g, x - r * 0.12f, y - r * 0.12f, x - r * 0.2f, y - r * 0.2f);
	gfx_cubic(g, x - r * 0.22f, y - r * 0.5f, x - r * 0.02f, y - r * 0.8f, x + r * 0.26f, y - r * 0.966f);
	gfx_fill_linear(g, x - r, y, HEX(0xfffbe8), x, y, silver);
	gfx_move(g, x - r * 0.4f, y - r * 0.12f);
	gfx_quad(g, x - r * 0.3f, y - r * 0.02f, x - r * 0.18f, y - r * 0.1f);
	gfx_pen(g, r * 0.02f, r * 0.05f, r * 0.02f, dim);
	gfx_move(g, x - r * 0.42f, y - r * 0.26f);
	gfx_quad(g, x - r * 0.32f, y - r * 0.36f, x - r * 0.2f, y - r * 0.28f);
	gfx_pen(g, r * 0.02f, r * 0.04f, r * 0.02f, dim);
}

/* A cloud as a woodcut would have it: flat below, scalloped above, with a second line inside. */
static void cloud(Gfx* g, float x, float y, float w, float h, u32 seed, u32 c, u32 low)
{
	int layer;

	for (layer = 0; layer < 2; layer++) {
		u32 state = seed;
		int bumps = 5 + (int) (rnd(&state) % 3);
		float left = x + (float) layer * w * 0.09f;
		float wide = w * (1 - 0.2f * (float) layer);
		float base = y + (float) layer * h * 0.16f;
		int i;

		gfx_move(g, left, base);
		for (i = 0; i < bumps; i++) {
			float a = left + wide * (float) i / (float) bumps;
			float b = left + wide * (float) (i + 1) / (float) bumps;
			float mid = ((float) i + 0.5f) / (float) bumps;
			float top = h * (float) sin(mid * PI) * rnd_float(&state, 0.8f, 1.15f) * (layer ? 0.66f : 1);
			float next = h * (float) sin(PI * (float) (i + 1) / (float) bumps) * (layer ? 0.4f : 0.62f);

			if (i == bumps - 1) {
				next = 0;
			}
			gfx_cubic(g, a - wide * 0.03f, base - top * 1.16f, b + wide * 0.03f, base - top * 1.16f, b, base - next);
		}
		gfx_quad(g, left + wide * 0.98f, base + h * 0.12f, left + wide * 0.84f, base + h * 0.12f);
		gfx_line(g, left + wide * 0.12f, base + h * 0.12f);
		gfx_quad(g, left, base + h * 0.12f, left, base);
		gfx_fill(g, layer ? c : low);
	}
}

/* A pale band of stars leans across clear nights. */
static void milky_way(Image* im, float strength)
{
	int x;
	int y;
	int low = (int) (430 * sc.zoom);

	for (y = 0; y < low && y < im->h; y++) {
		u32* o = im->px + y * im->w;
		float uy = (float) y / sc.zoom;

		for (x = (int) (560 * sc.zoom); x < im->w; x++) {
			float ux = (float) x / sc.zoom;
			float d = (ux - 1130 + uy * 0.86f) / 92;
			float a;

			if (d < -1.6f || d > 1.6f) {
				continue;
			}
			a = (float) exp(-d * d * 2.2f) *
				(0.45f + 0.8f * noise2(ux / 34, uy / 30, 61) * noise2(ux / 11, uy / 12, 62));
			a *= strength * clampf(1.2f - uy / 400, 0, 1);
			/* A dark rift runs along the middle. */
			a *= 1 - 0.55f * (float) exp(-(d - 0.12f) * (d - 0.12f) * 40) * noise2(ux / 20, uy / 16, 63);
			o[x] = color_mix(o[x], HEX(0xb9c4ee), a * 0.34f);
		}
	}
}

static void paint_clouds(void)
{
	static const struct {
		short x, y, w, h, seed;
		float speed;
	} kinds[CLOUDS] = {
		{676, 306, 132, 22, 5, 1.6f},
		{1046, 262, 176, 30, 9, 2.6f},
		{1118, 352, 120, 18, 3, 1.1f},
		{566, 214, 140, 22, 12, 2.9f},
		{860, 236, 96, 15, 21, 2.2f},
		{180, 26, 170, 16, 8, 0},
		{-50, 300, 130, 24, 6, 0}
	};
	u32 c = color_mix(color_mul(HEX(0xfffaf0), sc.now.light), sc.now.sky[2], 0.32f + 0.3f * sc.now.night);
	u32 low = color_mix(c, sc.now.sky[1], 0.45f);
	u32 dark = color_mix(color_mul(HEX(0x7a8696), sc.now.light), sc.now.sky[1], 0.15f);
	Gfx g;
	int i;

	for (i = 0; i < CLOUDS + STORMS; i++) {
		Cloud* k = i < CLOUDS ? sc.cloud + i : sc.storm + i - CLOUDS;
		float w = i < CLOUDS ? (float) kinds[i].w : 250 + (float) (i * 37 % 60);
		float h = i < CLOUDS ? (float) kinds[i].h : 46 + (float) (i * 7 % 12);

		if (!image_fit(&k->im, (int) ((w * 1.1f + 12) * sc.zoom), (int) ((h * 1.5f + 12) * sc.zoom))) {
			continue;
		}
		k->x = i < CLOUDS ? (float) kinds[i].x : 560 + (float) (i - CLOUDS) * 168;
		k->y = (i < CLOUDS ? (float) kinds[i].y : 218 + (float) (i * 31 % 24)) - h * 1.3f - 6;
		k->w = w * 1.1f + 12;
		k->speed = i < CLOUDS ? kinds[i].speed : 0;
		image_clear(&k->im, 0);
		gfx_begin(&g, &k->im, sc.zoom);
		if (i < CLOUDS) {
			cloud(&g, 6, h * 1.3f + 6, w, h, (u32) kinds[i].seed, c, low);
		}
		else {
			cloud(&g, 6, h * 1.3f + 6, w, h, (u32) i * 5 + 1, dark, color_mix(dark, HEX(0x1c2030), 0.35f));
		}
		gfx_end(&g);
	}
}

static void sky(Gfx* g)
{
	static const float stops[4] = {0, 190, 380, 540};
	Box all = box_make(0, 0, g->im->w, g->im->h);
	u32 state = 77;
	int i;

	gfx_sky(g, stops, sc.now.sky, 4, &all);
	if (sc.now.night > 0.3f) {
		float a = (sc.now.night - 0.3f) / 0.7f;

		milky_way(g->im, a);

		for (i = 0; i < 260; i++) {
			float x = rnd_float(&state, -MARGIN, SCENE_W + MARGIN);
			float y = rnd_float(&state, 0, 1);
			float r = rnd_float(&state, 0.45f, 1.05f);
			float bright = rnd_float(&state, 0.35f, 0.95f);

			y = y * y * 440;
			gfx_ellipse(g, x, y, r, r);
			gfx_fill(g, color_alpha(HEX(0xfff3d6), a * bright * (1 - y / 520)));
		}
	}
	if (sc.moon) {
		moon(g, sc.lamp_x, sc.lamp_y, 34);
	}
	else {
		sun(g, sc.lamp_x, sc.lamp_y, 27);
	}
}

/* ---- Land ---- */

static void hill(Gfx* g, float base, float height, float period, int seed, u32 color, u32 edge)
{
	float x;

	gfx_move(g, -10, WATER_Y + 4);
	for (x = -10; x <= SCENE_W + 10; x += 8) {
		gfx_line(
			g,
			x,
			base - height * (noise1(x / period, seed) * 0.75f + noise1(x / period * 2.7f, seed + 9) * 0.25f)
		);
	}
	gfx_line(g, SCENE_W + 10, WATER_Y + 4);
	gfx_fill_linear(g, 0, base - height, edge, 0, base + 30, color);
}

/* The near ridge. It rises under the castle and the windmill. */
static float ridge(float x)
{
	float a = (x - 1142) / 62;
	float b = (x - 668) / 54;

	return 500 - 92 * (noise1(x / 210, 23) * 0.75f + noise1(x / 210 * 2.7f, 32) * 0.25f) - 62 * (float) exp(-a * a) -
		   44 * (float) exp(-b * b);
}

static float ground(float x)
{
	/* The town climbs to the church. */
	float d = (x - 948) / 240;
	float e = (x - 260) / 300;

	return WATER_Y - 30 - 62 * (float) exp(-d * d) - 34 * (float) exp(-e * e);
}

static void tree(Gfx* g, float x, float y, float s, float far_, u32 seed)
{
	static const u32 leaves[4] = {HEX(0x7fa04b), HEX(0x4f7d3e), HEX(0xc7772a), HEX(0x5a4a40)};
	u32 state = seed;
	int i;

	gfx_move(g, x - s * 0.05f, y);
	gfx_line(g, x - s * 0.03f, y - s * 0.6f);
	gfx_line(g, x + s * 0.03f, y - s * 0.6f);
	gfx_line(g, x + s * 0.05f, y);
	gfx_fill(g, lit(HEX(0x4a3526), far_, 0.2f));
	if (sc.season == WINTER) {
		for (i = 0; i < 9; i++) {
			float t = -PI / 2 + ((float) i - 4) * 0.27f + rnd_float(&state, -0.08f, 0.08f);
			float r = s * rnd_float(&state, 0.36f, 0.56f);

			gfx_move(g, x, y - s * rnd_float(&state, 0.35f, 0.55f));
			gfx_quad(
				g,
				x + r * 0.5f * (float) cos(t),
				y - s * 0.6f + r * 0.3f * (float) sin(t),
				x + r * (float) cos(t),
				y - s * 0.55f + r * (float) sin(t)
			);
			gfx_pen(g, s * 0.045f, s * 0.03f, s * 0.01f, lit(HEX(0x4a3526), far_, 0.1f));
		}
		return;
	}
	for (i = 0; i < 9; i++) {
		float t = rnd_float(&state, 0, 2 * PI);
		float r = s * rnd_float(&state, 0.05f, 0.24f);
		u32 c = leaves[sc.season];

		if (sc.season == AUTUMN) {
			c = color_mix(c, HEX(0xd9a531), rnd_float(&state, 0, 0.8f));
		}
		gfx_ellipse(g, x + r * (float) cos(t), y - s * 0.72f + r * (float) sin(t), s * 0.2f, s * 0.19f);
		gfx_fill(g, lit(c, far_, 0.18f - 0.035f * (float) i));
	}
}

/* ---- Buildings ---- */

static const u32 plaster[] =
	{HEX(0xeadcba), HEX(0xdfc08a), HEX(0xdba98a), HEX(0xf0e6d0), HEX(0xc9c7a0), HEX(0xe3cfa6), HEX(0xcf9f7c)};
static const u32 tiles[] = {HEX(0xab4a30), HEX(0x983f2b), HEX(0xb85a3b), HEX(0x8b4331), HEX(0xa3523a)};

static void window_(Gfx* g, float x, float y, float w, float h, float far_, u32* state)
{
	int glows = rnd(state) % 100 < 58;
	u32 frame = lit(TIMBER, far_, 0.15f);

	gfx_rect(g, x - 0.8f, y - 0.8f, w + 1.6f, h + 1.6f);
	gfx_fill(g, frame);
	gfx_rect(g, x, y, w, h);
	if (glows) {
		u32 warm = color_mix(HEX(0xffc95c), HEX(0xff9d3a), rnd_float(state, 0, 0.8f));
		u32 c = lit(HEX(0x4d5c6b), far_, 0.1f);

		if (sc.now.night > 0.3f) {
			c = color_mix(lit(HEX(0x3a4656), far_, 0), color_mix(warm, sc.now.haze, far_ * 0.6f), sc.now.night);
		}
		gfx_fill(g, c);
		if (sc.lamps < (int) (sizeof(sc.lamp) / sizeof(sc.lamp[0]))) {
			Lamp* l = sc.lamp + sc.lamps++;

			l->x = x;
			l->y = y;
			l->w = w;
			l->h = h;
			l->phase = rnd_float(state, 0, 40);
			l->color = c;
			l->layer = sc.painting;
		}
	}
	else {
		gfx_fill(g, lit(HEX(0x4d5c6b), far_, 0.1f));
	}
	gfx_rect(g, x + w / 2 - 0.35f, y, 0.7f, h);
	gfx_rect(g, x, y + h * 0.45f, w, 0.7f);
	gfx_fill(g, frame);
}

void beam(Gfx* g, float x0, float y0, float x1, float y1, float w, u32 color)
{
	gfx_move(g, x0, y0);
	gfx_line(g, x1, y1);
	gfx_stroke(g, w, color);
}

/* One storey of a timber frame. */
static void storey(Gfx* g, float x, float y, float w, float h, float far_, u32 wall, u32* state)
{
	u32 wood = lit(TIMBER, far_, 0);
	int bays = (int) (w / 15 + 0.5f);
	float bay;
	int i;

	if (bays < 2) {
		bays = 2;
	}
	bay = w / (float) bays;
	gfx_rect(g, x, y, w, h);
	gfx_fill_linear(g, x, y, lit(wall, far_, -0.08f), x + w, y, lit(wall, far_, 0.17f));
	/* The storey above throws a shadow. */
	gfx_rect(g, x, y, w, 3);
	gfx_fill(g, color_alpha(ink(far_), 0.28f));
	for (i = 0; i <= bays; i++) {
		beam(g, x + bay * (float) i, y, x + bay * (float) i, y + h, i == 0 || i == bays ? 2 : 1.5f, wood);
	}
	beam(g, x, y + 0.8f, x + w, y + 0.8f, 1.9f, wood);
	beam(g, x, y + h - 0.8f, x + w, y + h - 0.8f, 1.9f, wood);
	for (i = 0; i < bays; i++) {
		float a = x + bay * (float) i;
		int kind = (int) (rnd(state) % 5);

		if (i == 0 || i == bays - 1 || kind == 0) {
			if ((i == 0) != (kind == 4)) {
				beam(g, a, y + h, a + bay, y + h * 0.36f, 1.3f, wood);
			}
			else {
				beam(g, a, y + h * 0.36f, a + bay, y + h, 1.3f, wood);
			}
			if (bays > 2 && (i == 0 || i == bays - 1)) {
				continue;
			}
		}
		if (kind == 1 && bays > 3) {
			beam(g, a, y + 1, a + bay, y + h - 1, 1.3f, wood);
			beam(g, a + bay, y + 1, a, y + h - 1, 1.3f, wood);
		}
		else {
			beam(g, a, y + h * 0.74f, a + bay, y + h * 0.74f, 1.2f, wood);
			window_(g, a + bay * 0.24f, y + h * 0.25f, bay * 0.54f, h * 0.42f, far_, state);
		}
	}
}

static void snow_edge(Gfx* g, float x0, float y0, float x1, float y1, float thick, float far_)
{
	if (sc.season == WINTER) {
		gfx_move(g, x0, y0);
		gfx_line(g, x1, y1);
		gfx_pen(g, thick * 0.5f, thick, thick * 0.7f, lit(SNOW, far_, 0));
	}
}

/* A house that turns its gable to the river. Returns the top of the roof. */
static float gable_house(Gfx* g, float x, float base, float w, int floors, float far_, u32 seed)
{
	u32 state = seed * 7919 + 13;
	u32 wall = plaster[rnd(&state) % 7];
	u32 roof = tiles[rnd(&state) % 5];
	float h = rnd_float(&state, 17, 20);
	float y = base;
	float top;
	float pitch = w * rnd_float(&state, 0.78f, 1);
	float over_ = 4;
	float grow = 0;
	int f;
	float t;

	/* The ground floor is stone. */
	gfx_rect(g, x, y - h, w, h);
	gfx_fill_linear(g, x, y, lit(STONE, far_, 0.02f), x + w, y, lit(STONE, far_, 0.26f));
	gfx_move(g, x + w * 0.36f, y);
	gfx_line(g, x + w * 0.36f, y - h * 0.5f);
	gfx_quad(g, x + w * 0.5f, y - h * 0.86f, x + w * 0.64f, y - h * 0.5f);
	gfx_line(g, x + w * 0.64f, y);
	gfx_fill(g, lit(HEX(0x5b3a26), far_, 0.3f));
	if (w > 40) {
		window_(g, x + w * 0.11f, y - h * 0.68f, w * 0.13f, h * 0.36f, far_, &state);
		window_(g, x + w * 0.76f, y - h * 0.68f, w * 0.13f, h * 0.36f, far_, &state);
	}
	y -= h;
	for (f = 1; f < floors; f++) {
		grow += 1.6f;
		storey(g, x - grow, y - h, w + grow * 2, h, far_, wall, &state);
		y -= h;
	}
	x -= grow;
	w += grow * 2;
	top = y - pitch;
	/* The gable wall and its frame. */
	gfx_move(g, x, y);
	gfx_line(g, x + w / 2, top);
	gfx_line(g, x + w, y);
	gfx_fill_linear(g, x, y, lit(wall, far_, -0.05f), x + w, y, lit(wall, far_, 0.2f));
	{
		u32 wood = lit(TIMBER, far_, 0);

		for (t = 0.34f; t < 0.7f; t += 0.3f) {
			beam(g, x + w * t / 2, y - pitch * t, x + w - w * t / 2, y - pitch * t, 1.5f, wood);
		}
		beam(g, x + w * 0.5f, y, x + w * 0.5f, top + 6, 1.5f, wood);
		beam(g, x + w * 0.27f, y, x + w * 0.27f, y - pitch * 0.5f, 1.3f, wood);
		beam(g, x + w * 0.73f, y, x + w * 0.73f, y - pitch * 0.5f, 1.3f, wood);
		window_(g, x + w * 0.5f - 3.4f, y - pitch * 0.27f, 6.8f, 7, far_, &state);
		if (w > 34) {
			window_(g, x + w * 0.31f, y - pitch * 0.23f, 5, 6, far_, &state);
			window_(g, x + w * 0.69f - 5, y - pitch * 0.23f, 5, 6, far_, &state);
		}
	}
	/* The roof seen from its end: two thick slopes that reach beyond the wall. */
	gfx_move(g, x - over_, y + over_ * pitch / w * 2);
	gfx_line(g, x + w / 2, top);
	gfx_stroke(g, 4.6f, ink(far_));
	gfx_move(g, x + w + over_, y + over_ * pitch / w * 2);
	gfx_line(g, x + w / 2, top);
	gfx_stroke(g, 4.6f, ink(far_));
	gfx_move(g, x - over_, y + over_ * pitch / w * 2);
	gfx_line(g, x + w / 2, top);
	gfx_stroke(g, 3.2f, lit(roof, far_, -0.1f));
	gfx_move(g, x + w + over_, y + over_ * pitch / w * 2);
	gfx_line(g, x + w / 2, top);
	gfx_stroke(g, 3.2f, lit(roof, far_, 0.22f));
	snow_edge(g, x - over_, y + over_ * pitch / w * 2 - 2.6f, x + w / 2, top - 2.4f, 3.4f, far_);
	snow_edge(g, x + w + over_, y + over_ * pitch / w * 2 - 2.6f, x + w / 2, top - 2.4f, 3.4f, far_);
	return top;
}

static void chimney(Gfx* g, float x, float y, float h, float far_, int smokes)
{
	gfx_rect(g, x - 3, y - h, 6, h + 6);
	gfx_fill_linear(g, x - 3, y, lit(HEX(0x9a6a52), far_, 0), x + 3, y, lit(HEX(0x9a6a52), far_, 0.4f));
	gfx_rect(g, x - 4.2f, y - h - 2, 8.4f, 2.4f);
	gfx_fill(g, lit(HEX(0x7c5442), far_, 0.1f));
	if (sc.season == WINTER) {
		gfx_rect(g, x - 4.2f, y - h - 3.6f, 8.4f, 2);
		gfx_fill(g, lit(SNOW, far_, 0));
	}
	if (smokes && sc.smokes < 8) {
		sc.smoke[sc.smokes].x = x;
		sc.smoke[sc.smokes].y = y - h - 3;
		sc.smoke_layer[sc.smokes] = sc.painting;
		sc.smokes++;
	}
}

/* A large tiled roof, with rows of tiles and a ragged edge of snow in winter. */
static void roof_face(Gfx* g, float x, float y, float w, float h, float in, u32 color, float far_, u32* state)
{
	float t;
	int i;

	gfx_move(g, x, y);
	gfx_line(g, x + in, y - h);
	gfx_line(g, x + w - in, y - h);
	gfx_line(g, x + w, y);
	gfx_fill_linear(g, x, y - h, lit(color, far_, -0.1f), x, y, lit(color, far_, 0.2f));
	for (t = 4; t < h; t += 3.6f) {
		float k = in * t / h;

		gfx_rect(g, x + k, y - t, w - 2 * k, 0.8f);
		gfx_fill(g, color_alpha(ink(far_), 0.3f));
	}
	for (i = 0; i < (int) (w * h / 60); i++) {
		float py = rnd_float(state, 3, h - 3);
		float k = in * py / h;
		float px = rnd_float(state, k + 2, w - k - 5);

		gfx_rect(g, x + px, y - (float) floor(py / 3.6f) * 3.6f - 3.2f, 3, 2.6f);
		gfx_fill(g, color_alpha(rnd(state) & 1 ? ink(far_) : lit(HEX(0xe08a5a), far_, 0), 0.22f));
	}
	if (sc.season == WINTER) {
		float px;

		gfx_move(g, x + in - 1, y - h - 1.6f);
		gfx_line(g, x + w - in + 1, y - h - 1.6f);
		for (px = w; px >= 0; px -= 5) {
			float deep = h * (0.52f + 0.3f * noise1(px * 0.11f + x, 4));
			float k = in * (1 - deep / h);

			gfx_line(g, x + clampf(px, k, w - k), y - h + deep);
		}
		gfx_fill_linear(g, x, y - h, lit(SNOW, far_, 0), x, y, lit(HEX(0xd2dce8), far_, 0.05f));
	}
	gfx_move(g, x, y);
	gfx_line(g, x + w, y);
	gfx_stroke(g, 1.6f, color_alpha(ink(far_), 0.8f));
}

/* A house that stands along the river, with dormers. */
static float eaves_house(Gfx* g, float x, float base, float w, int floors, float far_, u32 seed, int smokes)
{
	u32 state = seed * 6151 + 5;
	u32 wall = plaster[rnd(&state) % 7];
	u32 roof = tiles[rnd(&state) % 5];
	float h = rnd_float(&state, 17, 20);
	float y = base;
	float rise = rnd_float(&state, 26, 36);
	int dormers = (int) (w / 26);
	int f;
	int i;

	gfx_rect(g, x, y - h, w, h);
	gfx_fill_linear(g, x, y, lit(STONE, far_, 0.04f), x + w, y, lit(STONE, far_, 0.24f));
	for (i = 0; i < (int) (w / 18); i++) {
		float a = x + 6 + (float) i * 18;

		if (i == 1) {
			gfx_move(g, a - 1, y);
			gfx_line(g, a - 1, y - h * 0.56f);
			gfx_quad(g, a + 4.5f, y - h * 0.86f, a + 10, y - h * 0.56f);
			gfx_line(g, a + 10, y);
			gfx_fill(g, lit(HEX(0x5b3a26), far_, 0.3f));
		}
		else {
			window_(g, a, y - h * 0.7f, 7, h * 0.4f, far_, &state);
		}
	}
	y -= h;
	for (f = 1; f < floors; f++) {
		storey(g, x - 1.5f, y - h, w + 3, h, far_, wall, &state);
		y -= h;
	}
	chimney(g, x + w * rnd_float(&state, 0.2f, 0.8f), y - rise * 0.8f, 14, far_, smokes);
	roof_face(g, x - 5, y + 2, w + 10, rise + 2, rnd_float(&state, 4, 10), roof, far_, &state);
	for (i = 0; i < dormers; i++) {
		float dx = x + w * ((float) i + 0.5f) / (float) dormers;
		float dy = y - rise * 0.2f;

		gfx_rect(g, dx - 5, dy - 9, 10, 9);
		gfx_fill(g, lit(wall, far_, 0.08f));
		window_(g, dx - 2.6f, dy - 7, 5.2f, 5.4f, far_, &state);
		gfx_move(g, dx - 7.5f, dy - 7.5f);
		gfx_line(g, dx, dy - 17);
		gfx_line(g, dx + 7.5f, dy - 7.5f);
		gfx_line(g, dx + 5.4f, dy - 7.5f);
		gfx_line(g, dx, dy - 13.6f);
		gfx_line(g, dx - 5.4f, dy - 7.5f);
		gfx_fill(g, sc.season == WINTER ? lit(SNOW, far_, 0) : lit(roof, far_, 0.1f));
	}
	return y - rise;
}

static void blocks(Gfx* g, float x, float y, float w, float h, float far_, u32 seed)
{
	u32 state = seed;
	float row;

	/* Single stones stand out here and there. */
	for (row = 0; row + 4 < h; row += 5) {
		float a = rnd_float(&state, 0, 12);

		while (a + 8 < w) {
			float s = rnd_float(&state, 5, 9);

			if (rnd(&state) % 3 == 0) {
				gfx_rect(g, x + a, y + row, s, 3.8f);
				gfx_fill(g, color_alpha(rnd(&state) & 1 ? ink(far_) : lit(HEX(0xe6dcc4), far_, 0), 0.16f));
			}
			a += s + rnd_float(&state, 3, 12);
		}
	}
}

void merlons(Gfx* g, float x, float y, float w, float size, float far_, u32 color)
{
	int n = (int) (w / (size * 1.8f));
	float step = w / (float) n;
	int i;

	for (i = 0; i < n; i++) {
		gfx_rect(g, x + step * (float) i, y - size, step * 0.56f, size + 1);
		gfx_fill(g, color);
		if (sc.season == WINTER) {
			gfx_rect(g, x + step * (float) i - 0.5f, y - size - 1.6f, step * 0.56f + 1, 2.2f);
			gfx_fill(g, lit(SNOW, far_, 0));
		}
	}
}

static void spire(Gfx* g, float x, float y, float w, float h, u32 color, float far_)
{
	gfx_move(g, x - w / 2 - 2, y);
	gfx_quad(g, x - w * 0.2f, y - h * 0.3f, x, y - h);
	gfx_quad(g, x + w * 0.2f, y - h * 0.3f, x + w / 2 + 2, y);
	gfx_fill(g, lit(color, far_, 0.02f));
	gfx_move(g, x, y);
	gfx_line(g, x, y - h);
	gfx_quad(g, x + w * 0.2f, y - h * 0.3f, x + w / 2 + 2, y);
	gfx_fill(g, lit(color, far_, 0.36f));
	if (sc.season == WINTER) {
		gfx_move(g, x - w / 2 - 2, y);
		gfx_quad(g, x - w * 0.2f, y - h * 0.3f, x, y - h);
		gfx_quad(g, x - w * 0.1f, y - h * 0.3f, x - w * 0.26f, y);
		gfx_fill(g, lit(SNOW, far_, 0));
	}
}

static void square_tower(Gfx* g, float x, float base, float w, float h, float far_, u32 seed)
{
	gfx_rect(g, x, base - h, w, h);
	gfx_fill_linear(g, x, base, lit(STONE, far_, -0.04f), x + w, base, lit(STONE, far_, 0.34f));
	blocks(g, x + 2, base - h + 4, w - 4, h - 6, far_, seed);
}

static void pointed(Gfx* g, float x, float y, float w, float h)
{
	gfx_move(g, x, y);
	gfx_line(g, x, y - h * 0.6f);
	gfx_quad(g, x + w * 0.06f, y - h * 0.88f, x + w / 2, y - h);
	gfx_quad(g, x + w * 0.94f, y - h * 0.88f, x + w, y - h * 0.6f);
	gfx_line(g, x + w, y);
}

static void church(Gfx* g, float x, float base, float far_)
{
	u32 glass = color_mix(lit(HEX(0x46586e), far_, 0.1f), HEX(0xf0a94a), sc.now.night * 0.75f);
	u32 state = 41;
	int t;
	int i;

	/* The nave runs to the right behind the towers. */
	gfx_rect(g, x + 92, base - 74, 112, 74);
	gfx_fill_linear(g, x + 92, base, lit(STONE, far_, 0.05f), x + 204, base, lit(STONE, far_, 0.28f));
	roof_face(g, x + 84, base - 72, 126, 46, 5, SLATE, far_, &state);
	for (i = 0; i < 4; i++) {
		float a = x + 106 + (float) i * 25;

		pointed(g, a, base - 18, 11, 44);
		gfx_fill(g, glass);
		gfx_rect(g, a + 5.1f, base - 60, 0.9f, 42);
		gfx_fill(g, lit(STONE, far_, 0.4f));
		gfx_move(g, a + 15, base);
		gfx_line(g, a + 15, base - 66);
		gfx_line(g, a + 21, base - 58);
		gfx_line(g, a + 23, base);
		gfx_fill(g, lit(STONE, far_, 0.12f));
		spire(g, a + 17.6f, base - 64, 4, 13, STONE, far_);
	}
	/* Ridge turret. */
	gfx_rect(g, x + 142, base - 128, 9, 12);
	gfx_fill(g, lit(SLATE, far_, 0.2f));
	spire(g, x + 146.5f, base - 127, 9, 36, SLATE, far_);
	/* The front between the towers. */
	gfx_rect(g, x + 34, base - 108, 34, 108);
	gfx_fill_linear(g, x + 34, base, lit(STONE, far_, 0.1f), x + 68, base, lit(STONE, far_, 0.2f));
	gfx_move(g, x + 32, base - 106);
	gfx_line(g, x + 51, base - 136);
	gfx_line(g, x + 70, base - 106);
	gfx_fill(g, lit(STONE, far_, 0.06f));
	gfx_ellipse(g, x + 51, base - 84, 12.5f, 12.5f);
	gfx_fill(g, lit(STONE, far_, 0.42f));
	gfx_ellipse(g, x + 51, base - 84, 11, 11);
	gfx_fill(g, glass);
	for (i = 0; i < 8; i++) {
		float a = (float) i * PI / 4;

		gfx_ellipse(g, x + 51 + 6.6f * (float) cos(a), base - 84 + 6.6f * (float) sin(a), 2.8f, 2.8f);
		gfx_hole(g, x + 51 + 6.6f * (float) cos(a), base - 84 + 6.6f * (float) sin(a), 2, 2);
	}
	gfx_ellipse(g, x + 51, base - 84, 2.8f, 2.8f);
	gfx_fill(g, lit(STONE, far_, 0.3f));
	for (t = 0; t < 2; t++) {
		float a = x + (float) t * 66;
		float high = t ? 158.0f : 166.0f;

		square_tower(g, a, base, 36, high, far_, 90 + (u32) t);
		for (i = 1; i < 4; i++) {
			gfx_rect(g, a - 1.5f, base - high * (float) i / 4 - 2, 39, 3);
			gfx_fill(g, lit(STONE, far_, 0.02f));
			gfx_rect(g, a - 1.5f, base - high * (float) i / 4 + 1, 39, 1);
			gfx_fill(g, color_alpha(ink(far_), 0.35f));
		}
		sc.bell[t].x = a + 18;
		sc.bell[t].y = base - high + 12;
		for (i = 0; i < 2; i++) {
			pointed(g, a + 7 + (float) i * 13, base - high + 34, 9, 28);
			gfx_fill(g, lit(HEX(0x2c2a35), far_, 0));
			pointed(g, a + 7 + (float) i * 13, base - high + 116, 9, 26);
			gfx_fill(g, glass);
		}
		gfx_rect(g, a - 2.5f, base - high - 3, 41, 4);
		gfx_fill(g, lit(STONE, far_, -0.08f));
		for (i = 0; i < 2; i++) {
			spire(g, a + 1.5f + (float) i * 33, base - high - 2, 5, 22, STONE, far_);
		}
		spire(g, a + 18, base - high - 2, 33, 88, SLATE, far_);
		/* Cross on top. */
		gfx_rect(g, a + 17.4f, base - high - 100, 1.3f, 14);
		gfx_rect(g, a + 14.6f, base - high - 96, 6.8f, 1.3f);
		gfx_fill(g, ink(far_));
	}
	/* The clock on the left tower. */
	sc.clock.x = x + 18;
	sc.clock.y = base - 166 + 52;
	gfx_ellipse(g, sc.clock.x, sc.clock.y, 11, 11);
	gfx_fill(g, lit(HEX(0xd6a640), far_, 0));
	gfx_ellipse(g, sc.clock.x, sc.clock.y, 9.4f, 9.4f);
	gfx_fill(g, color_mix(lit(HEX(0xf6ecd2), far_, 0), HEX(0xffd98a), sc.now.night * 0.8f));
	for (i = 0; i < 12; i++) {
		float a = (float) i * PI / 6;
		float r = i % 3 ? 7.6f : 7;

		beam(
			g,
			sc.clock.x + r * (float) cos(a),
			sc.clock.y + r * (float) sin(a),
			sc.clock.x + 8.6f * (float) cos(a),
			sc.clock.y + 8.6f * (float) sin(a),
			i % 3 ? 0.5f : 1,
			INK
		);
	}
}

/* A round tower with a pointed hat. */
static void round_tower(Gfx* g, float x, float base, float w, float h, float hat, u32 roof, float far_, u32 seed)
{
	u32 state = seed;

	gfx_rect(g, x - w / 2, base - h, w, h);
	gfx_fill_linear(g, x - w / 2, base, lit(STONE, far_, -0.06f), x + w / 2, base, lit(STONE, far_, 0.42f));
	blocks(g, x - w / 2 + 2, base - h + 14, w - 4, h - 16, far_, seed);
	gfx_rect(g, x - w / 2 - 3, base - h, w + 6, 11);
	gfx_fill_linear(g, x - w / 2, base, lit(STONE, far_, -0.1f), x + w / 2, base, lit(STONE, far_, 0.36f));
	gfx_rect(g, x - w / 2 - 3, base - h + 11, w + 6, 1.2f);
	gfx_fill(g, color_alpha(ink(far_), 0.45f));
	merlons(g, x - w / 2 - 3, base - h, w + 6, 4.6f, far_, lit(STONE, far_, 0.06f));
	spire(g, x, base - h - 1, w - 1, hat, roof, far_);
	window_(g, x - w * 0.1f, base - h * 0.7f, w * 0.2f, 9, far_, &state);
}

/* The house of the council: a stepped gable of brick. */
static void council(Gfx* g, float x, float base, float w, float far_)
{
	u32 brick = HEX(0xb06a4c);
	u32 state = 1400;
	float h = 74;
	float step = w / 11;
	float rise = 11;
	int i;
	int j;

	gfx_rect(g, x, base - h, w, h);
	for (i = 0; i < 6; i++) {
		gfx_rect(g, x + step * (float) i, base - h - rise * (float) (i + 1), w - step * 2 * (float) i, rise + 0.5f);
	}
	gfx_fill_linear(g, x, base, lit(brick, far_, -0.05f), x + w, base, lit(brick, far_, 0.3f));
	for (i = 0; i < 6; i++) {
		float y = base - h - rise * (float) (i + 1);
		u32 cap = sc.season == WINTER ? lit(SNOW, far_, 0) : lit(HEX(0xe2d3b0), far_, 0.05f);

		gfx_rect(g, x + step * (float) i - 1, y - 1.4f, step + 1.6f, sc.season == WINTER ? 3.2f : 2);
		gfx_rect(g, x + w - step * (float) (i + 1) - 0.6f, y - 1.4f, step + 1.6f, sc.season == WINTER ? 3.2f : 2);
		if (i == 5) {
			gfx_rect(g, x + step * 5 - 1, y - 1.4f, step + 2, 2);
		}
		gfx_fill(g, cap);
	}
	for (j = 0; j < 3; j++) {
		for (i = 0; i < 4 - j / 2 * 2; i++) {
			float bay = w / (float) (4 - j / 2 * 2 + (j == 2 ? 2 : 0));
			float a = x + (j == 2 ? bay : 0) + bay * ((float) i + 0.26f);
			float y = base - 27 - (float) j * 26;

			pointed(g, a - 1.5f, y + 1.5f, bay * 0.48f + 3, 21);
			gfx_fill(g, lit(HEX(0xe2d3b0), far_, 0.12f));
			window_(g, a, y - 12, bay * 0.48f, 12, far_, &state);
		}
	}
	/* A gilded weathercock. */
	gfx_rect(g, x + w / 2 - 0.5f, base - h - rise * 6 - 13, 1, 12);
	gfx_fill(g, ink(far_));
	gfx_move(g, x + w / 2 - 6, base - h - rise * 6 - 15);
	gfx_quad(g, x + w / 2 - 5, base - h - rise * 6 - 20, x + w / 2 - 1.5f, base - h - rise * 6 - 17);
	gfx_quad(g, x + w / 2 + 1, base - h - rise * 6 - 16, x + w / 2 + 2.6f, base - h - rise * 6 - 21);
	gfx_line(g, x + w / 2 + 5.4f, base - h - rise * 6 - 19.4f);
	gfx_quad(g, x + w / 2 + 4, base - h - rise * 6 - 12, x + w / 2 - 1, base - h - rise * 6 - 12.4f);
	gfx_quad(g, x + w / 2 - 4, base - h - rise * 6 - 12, x + w / 2 - 6, base - h - rise * 6 - 15);
	gfx_fill(g, lit(HEX(0xe0ab3a), far_, 0));
	pointed(g, x + w * 0.38f, base, w * 0.24f, 22);
	gfx_fill(g, lit(HEX(0xe2d3b0), far_, 0.1f));
	pointed(g, x + w * 0.415f, base, w * 0.17f, 18.6f);
	gfx_fill(g, lit(HEX(0x4a2f20), far_, 0.2f));
}

static void town_wall(Gfx* g, float from, float to, float y, float h, float far_)
{
	float x;

	gfx_rect(g, from, y - h, to - from, h);
	gfx_fill_linear(g, 0, y - h, lit(STONE, far_, 0.06f), 0, y, lit(STONE, far_, 0.36f));
	blocks(g, from + 2, y - h + 3, to - from - 4, h - 5, far_, 321);
	merlons(g, from, y - h, to - from, 5.4f, far_, lit(STONE, far_, 0.08f));
	for (x = from + 18; x < to - 10; x += 34) {
		gfx_rect(g, x, y - h * 0.62f, 1.8f, 8);
		gfx_fill(g, ink(far_));
	}
}

/* The treadwheel crane of the harbor. */
static void crane(Gfx* g, float x, float base, float far_)
{
	u32 wood = lit(HEX(0x7a5436), far_, 0.05f);
	u32 dark = lit(HEX(0x5b3c27), far_, 0.2f);
	int i;

	gfx_move(g, x - 24, base);
	gfx_line(g, x - 19, base - 56);
	gfx_line(g, x + 19, base - 56);
	gfx_line(g, x + 24, base);
	gfx_fill_linear(g, x - 24, base, lit(HEX(0x8a6240), far_, 0), x + 24, base, lit(HEX(0x8a6240), far_, 0.36f));
	for (i = -3; i <= 3; i++) {
		beam(g, x + (float) i * 6.4f, base, x + (float) i * 5.2f, base - 56, 0.8f, color_alpha(ink(far_), 0.4f));
	}
	gfx_ellipse(g, x, base - 25, 17, 17);
	gfx_fill(g, dark);
	gfx_ellipse(g, x, base - 25, 14, 14);
	gfx_hole(g, x, base - 25, 11, 11);
	gfx_fill(g, wood);
	for (i = 0; i < 6; i++) {
		float a = (float) i * PI / 6;

		beam(
			g,
			x + 12 * (float) cos(a),
			base - 25 + 12 * (float) sin(a),
			x - 12 * (float) cos(a),
			base - 25 - 12 * (float) sin(a),
			1.4f,
			wood
		);
	}
	/* The turning head and its beak. */
	gfx_move(g, x - 25, base - 55);
	gfx_line(g, x - 13, base - 84);
	gfx_line(g, x + 14, base - 84);
	gfx_line(g, x + 25, base - 55);
	gfx_fill(g, lit(HEX(0x6b4a33), far_, 0.12f));
	if (sc.season == WINTER) {
		gfx_move(g, x - 26, base - 58);
		gfx_line(g, x - 13, base - 86);
		gfx_line(g, x + 14, base - 86);
		gfx_line(g, x + 4, base - 72);
		gfx_line(g, x - 9, base - 70);
		gfx_line(g, x - 17, base - 60);
		gfx_fill(g, lit(SNOW, far_, 0));
	}
	beam(g, x + 2, base - 66, x - 48, base - 116, 4.4f, dark);
	beam(g, x + 2, base - 67, x - 48, base - 117, 2.2f, wood);
	beam(g, x - 12, base - 84, x - 36, base - 104, 1.6f, dark);
	beam(g, x - 47, base - 114, x - 47, base - 48, 0.8f, ink(far_));
	/* A bale on the hook. */
	gfx_round(g, x - 55, base - 49, 16, 13, 3);
	gfx_fill_linear(g, x - 55, base, lit(HEX(0xc9a46a), far_, 0), x - 39, base, lit(HEX(0xc9a46a), far_, 0.35f));
	beam(g, x - 50, base - 49, x - 50, base - 36, 0.8f, ink(far_));
	beam(g, x - 44, base - 49, x - 44, base - 36, 0.8f, ink(far_));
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

/* A row of houses between two points, each on the slope of the hill. */
static void row(Gfx* g, float from, float to, float lift, float far_, u32 seed, float skip0, float skip1, int smokes)
{
	u32 state = seed;
	float x = from;
	int n = 0;

	while (x < to) {
		int kind = (int) (rnd(&state) % 5);
		int floors = 2 + (int) (rnd(&state) % 5) / 2;
		float w = kind < 3 ? rnd_float(&state, 34, 50) : rnd_float(&state, 56, 78);

		if (x + w > skip0 && x < skip1) {
			x = skip1;
			skip0 = 1e6f;
			continue;
		}
		if (kind < 3) {
			gable_house(g, x, ground(x + w / 2) - lift, w, floors, far_, seed + (u32) n * 31);
		}
		else {
			eaves_house(g, x, ground(x + w / 2) - lift, w, floors, far_, seed + (u32) n * 31, smokes && n % 2 == 0);
		}
		x += w + rnd_float(&state, 1, 9);
		n++;
	}
}

/* Between the houses and the wall: vines on the slope, trees, and small houses against the wall. */
static void gardens(Gfx* g)
{
	static const struct {
		short x;
		short w;
		short floors;
		short seed;
	} cottage[] =
		{{872, 38, 2, 71}, {913, 60, 1, 12}, {1000, 34, 2, 33}, {728, 36, 1, 25}, {1112, 40, 2, 18}, {1168, 58, 1, 40}};
	static const short trees[][2] = {
		{690, 30},
		{712, 24},
		{772, 28},
		{858, 26},
		{864, 34},
		{980, 36},
		{994, 24},
		{1098, 34},
		{1158, 30},
		{1196, 26}
	};
	float base = WATER_Y - 20;
	int i;
	int k;

	for (k = 0; k < 5; k++) {
		float y = 492 + (float) k * 9;

		for (i = 0; i < 40; i++) {
			float x = 690 + (float) i * 9 + (float) (k & 1) * 4;
			float top = ground(x) + 14;

			if (y < top || x > 1036) {
				continue;
			}
			gfx_rect(g, x - 0.4f, y - 6, 0.8f, 6.5f);
			gfx_fill(g, lit(TIMBER, 0.12f, 0.1f));
			if (sc.season != WINTER) {
				gfx_ellipse(g, x, y - 5, 3.6f, 2.7f);
				gfx_fill(
					g,
					lit(sc.season == AUTUMN ? (i & 1 ? HEX(0xb5652a) : HEX(0xc99a38)) : HEX(0x5d8138),
						0.1f,
						i & 1 ? 0.1f : 0)
				);
			}
		}
	}
	for (i = 0; i < (int) (sizeof(cottage) / sizeof(cottage[0])); i++) {
		float x = cottage[i].x;
		float w = cottage[i].w;

		if (w > 50) {
			eaves_house(g, x, base - 4, w, cottage[i].floors, 0.04f, (u32) cottage[i].seed, i == 1);
		}
		else {
			gable_house(g, x, base, w, cottage[i].floors, 0.04f, (u32) cottage[i].seed);
		}
	}
	for (i = 0; i < (int) (sizeof(trees) / sizeof(trees[0])); i++) {
		tree(g, trees[i][0], base + 4, trees[i][1] * 1.25f, 0.03f, (u32) i * 77 + 5);
	}
}

/* A castle watches the town from its hill. */
static void castle(Gfx* g, float x, float base, float far_)
{
	u32 state = 77;
	int i;

	gfx_move(g, x - 46, base + 8);
	gfx_quad(g, x - 30, base - 6, x, base - 9);
	gfx_quad(g, x + 34, base - 6, x + 50, base + 10);
	gfx_fill(g, lit(HEX(0x8b8070), far_, 0.12f));
	gfx_rect(g, x - 36, base - 22, 74, 20);
	gfx_fill_linear(g, x - 36, 0, lit(STONE, far_, 0), x + 38, 0, lit(STONE, far_, 0.26f));
	merlons(g, x - 36, base - 22, 74, 3.4f, far_, lit(STONE, far_, 0.06f));
	/* The hall, the keep and two round towers. */
	gfx_rect(g, x - 6, base - 40, 30, 24);
	gfx_fill(g, lit(HEX(0xd9cdb0), far_, 0.1f));
	roof_face(g, x - 8, base - 39, 34, 15, 4, SLATE, far_, &state);
	for (i = 0; i < 3; i++) {
		window_(g, x - 1 + (float) i * 8.6f, base - 34, 3.4f, 6, far_, &state);
	}
	square_tower(g, x - 22, base - 14, 17, 56, far_, 5);
	merlons(g, x - 23, base - 70, 19, 3.6f, far_, lit(STONE, far_, 0.02f));
	window_(g, x - 16, base - 60, 3.4f, 6, far_, &state);
	window_(g, x - 16, base - 44, 3.4f, 6, far_, &state);
	round_tower(g, x + 33, base - 2, 14, 46, 24, HEX(0x8b4331), far_, 8);
	round_tower(g, x - 38, base, 12, 32, 20, HEX(0x8b4331), far_, 9);
}

/* The tower of the windmill. Its sails turn in life.c. */
static void windmill(Gfx* g, float x, float base, float far_)
{
	u32 state = 5;

	gfx_move(g, x - 13, base + 4);
	gfx_line(g, x - 8, base - 34);
	gfx_line(g, x + 8, base - 34);
	gfx_line(g, x + 13, base + 4);
	gfx_fill_linear(g, x - 13, 0, lit(HEX(0xefe5cf), far_, -0.05f), x + 13, 0, lit(HEX(0xefe5cf), far_, 0.32f));
	gfx_rect(g, x - 12.4f, base - 9, 24.8f, 2);
	gfx_fill(g, lit(TIMBER, far_, 0));
	pointed(g, x - 3, base + 4, 6, 11);
	gfx_fill(g, lit(HEX(0x5b3a26), far_, 0.2f));
	window_(g, x - 2, base - 25, 4, 5, far_, &state);
	gfx_move(g, x - 10, base - 33);
	gfx_quad(g, x - 8, base - 48, x + 1, base - 48);
	gfx_quad(g, x + 10, base - 47, x + 10, base - 33);
	gfx_fill_linear(g, x - 10, 0, lit(HEX(0x7a5037), far_, 0), x + 10, 0, lit(HEX(0x7a5037), far_, 0.34f));
	sc.mill.x = x - 2;
	sc.mill.y = base - 39;
}

/* A stall of the market with the sign of its craft. */
static void stall(Gfx* g, float x, float base, float w, u32 cloth, int charge, u32 goods, u32 seed)
{
	u32 state = seed;
	int stripes = (int) (w / 6);
	float s = w / (float) stripes;
	int i;

	beam(g, x + 2, base, x + 2, base - 27, 1.5f, lit(TIMBER, 0, 0));
	beam(g, x + w - 2, base, x + w - 2, base - 27, 1.5f, lit(TIMBER, 0, 0.2f));
	/* The keeper stands in the shade. */
	gfx_move(g, x + w * 0.4f, base - 8);
	gfx_quad(g, x + w * 0.42f, base - 17, x + w * 0.5f, base - 17);
	gfx_quad(g, x + w * 0.6f, base - 17, x + w * 0.62f, base - 8);
	gfx_fill(g, lit(color_mix(cloth, HEX(0x3a2a40), 0.6f), 0, 0.2f));
	gfx_ellipse(g, x + w * 0.51f, base - 19.4f, 2.5f, 2.8f);
	gfx_fill(g, lit(HEX(0xe2b48c), 0, 0.18f));
	gfx_ellipse(g, x + w * 0.51f, base - 21.6f, 3.3f, 1.5f);
	gfx_fill(g, lit(HEX(0x5a2f28), 0, 0.1f));
	/* The counter and the goods on it. */
	gfx_rect(g, x + 1, base - 10, w - 2, 10);
	gfx_fill_linear(g, 0, base - 10, lit(HEX(0x9a7046), 0, 0), 0, base, lit(HEX(0x9a7046), 0, 0.34f));
	for (i = 1; i < 4; i++) {
		gfx_rect(g, x + 1 + (w - 2) * (float) i / 4, base - 9, 0.7f, 9);
	}
	gfx_fill(g, color_alpha(ink(0), 0.4f));
	for (i = 0; i < 9; i++) {
		float a = x + 4 + (w - 8) * (float) i / 8;

		gfx_ellipse(g, a, base - 11.2f - rnd_float(&state, 0, 1), 1.9f, 1.7f);
		gfx_fill(
			g,
			lit(color_mix(goods, HEX(0xf0d070), rnd_float(&state, 0, 0.6f)), 0, rnd_float(&state, -0.1f, 0.15f))
		);
	}
	/* The awning, striped and scalloped. */
	for (i = 0; i < stripes; i++) {
		float a = x + s * (float) i;
		float lean = 3;

		gfx_move(g, a, base - 25);
		gfx_line(g, a + (w / 2 - s * (float) i) * 2 * lean / w, base - 33);
		gfx_line(g, a + s + (w / 2 - s * (float) (i + 1)) * 2 * lean / w, base - 33);
		gfx_line(g, a + s, base - 25);
		gfx_quad(g, a + s / 2, base - 20.6f, a, base - 25);
		gfx_fill_linear(
			g,
			0,
			base - 33,
			lit(i & 1 ? HEX(0xf2e8d2) : cloth, 0, -0.06f),
			0,
			base - 21,
			lit(i & 1 ? HEX(0xf2e8d2) : cloth, 0, 0.24f)
		);
	}
	if (sc.season == WINTER) {
		gfx_move(g, x + 1, base - 31);
		gfx_quad(g, x + w / 2, base - 38, x + w - 1, base - 31);
		gfx_quad(g, x + w / 2, base - 31, x + 1, base - 31);
		gfx_fill(g, lit(SNOW, 0, 0));
	}
	/* The sign hangs from a pole. */
	beam(g, x + w - 1, base, x + w - 1, base - 50, 1.4f, lit(TIMBER, 0, 0.15f));
	beam(g, x + w - 1, base - 48, x + w + 9, base - 48, 1, ink(0));
	gfx_ellipse(g, x + w + 5, base - 40, 6.4f, 6.4f);
	gfx_fill(g, ink(0));
	gfx_ellipse(g, x + w + 5, base - 40, 5.6f, 5.6f);
	gfx_fill(g, lit(cloth, 0, 0.1f));
	charge_path(g, charge, x + w + 5, base - 40, 4.6f);
	gfx_fill(g, lit(HEX(0xf0c04c), 0, -0.1f));
}

static void lantern_post(Gfx* g, float x, float base, int index)
{
	beam(g, x, base, x, base - 33, 1.6f, lit(HEX(0x3c3a40), 0, 0));
	gfx_rect(g, x - 2.6f, base - 1.6f, 5.2f, 1.8f);
	gfx_fill(g, lit(HEX(0x3c3a40), 0, 0));
	gfx_move(g, x - 2.6f, base - 33);
	gfx_line(g, x - 3.6f, base - 40);
	gfx_line(g, x + 3.6f, base - 40);
	gfx_line(g, x + 2.6f, base - 33);
	gfx_fill(g, color_mix(lit(HEX(0xb9c3c0), 0, 0), HEX(0xffd27a), sc.now.night));
	gfx_move(g, x - 4.6f, base - 40);
	gfx_quad(g, x, base - 42, x, base - 45.4f);
	gfx_quad(g, x, base - 42, x + 4.6f, base - 40);
	gfx_fill(g, lit(HEX(0x3c3a40), 0, 0));
	gfx_rect(g, x - 0.4f, base - 40, 0.8f, 7);
	gfx_fill(g, lit(HEX(0x3c3a40), 0, 0));
	sc.lantern[index].x = x;
	sc.lantern[index].y = base - 36.5f;
}

/* Storks bring luck to a house. In winter only the nest is there. */
static void stork_nest(Gfx* g, float x, float y, float far_)
{
	u32 state = 3;
	int i;

	for (i = 0; i < 12; i++) {
		beam(
			g,
			x - 7 + rnd_float(&state, 0, 3),
			y - rnd_float(&state, 0, 4),
			x + 7 - rnd_float(&state, 0, 3),
			y - rnd_float(&state, 0, 4),
			0.8f,
			lit(color_mix(HEX(0x6d5138), HEX(0xa98c5e), rnd_float(&state, 0, 1)), far_, 0)
		);
	}
	if (sc.season == WINTER) {
		gfx_ellipse(g, x, y - 4, 7, 1.7f);
		gfx_fill(g, lit(SNOW, far_, 0));
		return;
	}
	beam(g, x + 1, y - 4, x + 1, y - 11, 0.8f, lit(HEX(0xc9462c), far_, 0));
	gfx_move(g, x - 4, y - 14);
	gfx_quad(g, x + 2, y - 18, x + 7, y - 11);
	gfx_quad(g, x, y - 8, x - 4, y - 14);
	gfx_fill(g, lit(HEX(0xf5f1e6), far_, 0));
	gfx_move(g, x + 2, y - 14);
	gfx_line(g, x + 9, y - 9.6f);
	gfx_line(g, x + 3, y - 11);
	gfx_fill(g, lit(HEX(0x2c2a30), far_, 0));
	gfx_move(g, x - 3, y - 14);
	gfx_quad(g, x - 6, y - 18, x - 3.4f, y - 22);
	gfx_pen(g, 2, 1.4f, 1.5f, lit(HEX(0xf5f1e6), far_, 0));
	gfx_ellipse(g, x - 3.6f, y - 22.4f, 1.6f, 1.4f);
	gfx_fill(g, lit(HEX(0xf5f1e6), far_, 0));
	beam(g, x - 4.6f, y - 22.4f, x - 11, y - 20.6f, 1, lit(HEX(0xd8502e), far_, 0));
}

static void ivy(Gfx* g, float x, float base, float w, float h, u32 seed)
{
	static const u32 leaf[4] = {HEX(0x6a9440), HEX(0x4c7a34), HEX(0xb0522a), HEX(0x6c6a58)};
	u32 state = seed;
	int i;

	for (i = 0; i < (int) (w * h / 9); i++) {
		float t = rnd_float(&state, 0, 1);
		float a = x + w * rnd_float(&state, 0, 1) * (1 - t * 0.6f);

		gfx_ellipse(g, a, base - h * t * (0.75f + 0.25f * noise1(a * 0.4f, 7)), 1.7f, 1.5f);
		gfx_fill(
			g,
			lit(color_mix(leaf[sc.season], HEX(0xc9b45a), rnd_float(&state, 0, 0.25f)), 0, rnd_float(&state, 0, 0.3f))
		);
	}
}

static void paint_hills(Gfx* g)
{
	static const u32 near_[4] = {HEX(0x8fae5c), HEX(0x7c9c4c), HEX(0xb08a44), HEX(0xe6ecf1)};
	static const u32 deep[4] = {HEX(0x7b9c52), HEX(0x668a45), HEX(0x9a7638), HEX(0xcfd9e3)};
	float x;
	int i;

	hill(g, 470, 120, 330, 5, lit(near_[sc.season], 0.72f, 0), lit(near_[sc.season], 0.6f, 0));
	gfx_move(g, -MARGIN, WATER_Y + 4);
	for (x = -MARGIN; x <= SCENE_W + MARGIN; x += 6) {
		gfx_line(g, x, ridge(x));
	}
	gfx_line(g, SCENE_W + MARGIN, WATER_Y + 4);
	gfx_fill_linear(g, 0, 380, lit(near_[sc.season], 0.42f, 0), 0, 530, lit(deep[sc.season], 0.52f, 0));
	/* Fields in strips, as the villages shared them. */
	for (i = 0; i < 26; i++) {
		x = (float) i * 47 + (float) (i * 7919 % 23);
		if (x > 1080 && x < 1196 && i % 2) {
			continue;
		}
		tree(g, x, ridge(x) + 5, 17, 0.45f, (u32) i + 3);
	}
	windmill(g, 668, ridge(668) + 1, 0.4f);
	castle(g, 1142, ridge(1142) + 4, 0.42f);
}

static void paint_back(Gfx* g)
{
	static const u32 near_[4] = {HEX(0x8fae5c), HEX(0x7c9c4c), HEX(0xb08a44), HEX(0xe6ecf1)};
	static const u32 deep[4] = {HEX(0x7b9c52), HEX(0x668a45), HEX(0x9a7638), HEX(0xcfd9e3)};
	float x;

	gfx_move(g, -MARGIN, WATER_Y + 4);
	for (x = -MARGIN; x <= SCENE_W + MARGIN; x += 10) {
		gfx_line(g, x, ground(x) - 26);
	}
	gfx_line(g, SCENE_W + MARGIN, WATER_Y + 4);
	gfx_fill_linear(g, 0, 440, lit(near_[sc.season], 0.2f, 0), 0, WATER_Y, lit(deep[sc.season], 0.1f, 0.1f));
	row(g, -30, 1230, 46, 0.42f, 11, 890, 1010, 0);
	church(g, 884, ground(940) - 24, 0.2f);
	round_tower(g, 716, ground(716) - 14, 30, 128, 54, HEX(0x8b4331), 0.24f, 6);
	row(g, -20, 1240, 14, 0.2f, 57, 700, 734, 1);
	stork_nest(g, 764, 404, 0.2f);
}

static void paint_front(Gfx* g)
{
	int i;
	u32 state = 8;

	council(g, 800, ground(836) + 4, 72, 0.08f);
	row(g, -26, 1240, -10, 0.07f, 204, 798, 874, 1);
	gardens(g);
	town_wall(g, -MARGIN, SCENE_W + MARGIN, WATER_Y - 6, 27, 0.02f);
	ivy(g, 918, WATER_Y - 7, 34, 24, 11);
	ivy(g, 1094, WATER_Y - 7, 22, 26, 12);
	/* The gate tower carries the flag. */
	square_tower(g, 1040, WATER_Y - 6, 46, 116, 0, 15);
	gfx_rect(g, 1036, WATER_Y - 126, 54, 12);
	gfx_fill_linear(g, 1036, 0, lit(STONE, 0, -0.1f), 1090, 0, lit(STONE, 0, 0.32f));
	gfx_rect(g, 1036, WATER_Y - 114, 54, 1.3f);
	gfx_fill(g, color_alpha(ink(0), 0.5f));
	merlons(g, 1036, WATER_Y - 126, 54, 6, 0, lit(STONE, 0, 0.04f));
	spire(g, 1063, WATER_Y - 127, 40, 62, HEX(0x98402c), 0);
	window_(g, 1045, WATER_Y - 98, 6, 11, 0, &state);
	window_(g, 1075, WATER_Y - 98, 6, 11, 0, &state);
	ivy(g, 1040, WATER_Y - 7, 9, 52, 13);
	pointed(g, 1050, WATER_Y - 6, 26, 40);
	gfx_fill(g, lit(STONE, 0, 0.3f));
	pointed(g, 1053, WATER_Y - 6, 20, 35);
	gfx_fill(g, lit(HEX(0x1d1512), 0, 0.2f));
	for (i = 0; i < 4; i++) {
		gfx_rect(g, 1055.4f + (float) i * 4.6f, WATER_Y - 38, 1.2f, 18);
	}
	gfx_rect(g, 1053, WATER_Y - 30, 20, 1.2f);
	gfx_fill(g, lit(HEX(0x6e655c), 0, 0));
	gfx_rect(g, 1062.3f, WATER_Y - 218, 1.6f, 34);
	gfx_fill(g, ink(0));
	sc.flag.x = 1064;
	sc.flag.y = WATER_Y - 217;
	round_tower(g, 655, WATER_Y - 6, 36, 58, 42, HEX(0x98402c), 0, 9);
	ivy(g, 638, WATER_Y - 7, 14, 40, 14);
	/* The quay. */
	gfx_rect(g, -MARGIN, WATER_Y - 7, SCENE_W + 2 * MARGIN, 9);
	gfx_fill_linear(g, 0, WATER_Y - 7, lit(STONE, 0, 0.12f), 0, WATER_Y + 2, lit(STONE, 0, 0.5f));
	for (i = 0; i < 70; i++) {
		gfx_rect(g, (float) i * 18 - 8 + (float) (i * 5 % 7), WATER_Y - 4 + (float) (i % 2) * 3, 0.8f, 3);
	}
	gfx_fill(g, color_alpha(ink(0), 0.4f));
	gfx_rect(g, -MARGIN, WATER_Y - 8.4f, SCENE_W + 2 * MARGIN, 2);
	gfx_fill(g, sc.season == WINTER ? lit(SNOW, 0, 0) : lit(HEX(0xd8ccb2), 0, 0));
	stall(g, 688, WATER_Y - 7, 42, HEX(0xb23a2c), CHARGE_HAMMER, HEX(0x8d8f94), 4);
	stall(g, 888, WATER_Y - 7, 42, HEX(0x2f6a96), CHARGE_GOBLET, HEX(0xc05a2c), 5);
	stall(g, 944, WATER_Y - 7, 42, HEX(0x3f7f46), CHARGE_FLASK, HEX(0x9a4fa0), 6);
	lantern_post(g, 678, WATER_Y - 7, 0);
	lantern_post(g, 752, WATER_Y - 7, 1);
	lantern_post(g, 880, WATER_Y - 7, 2);
	lantern_post(g, 1022, WATER_Y - 7, 3);
	lantern_post(g, 1098, WATER_Y - 7, 4);
	crane(g, 1163, WATER_Y - 7, 0);
	barrel(g, 1112, WATER_Y - 7, 11);
	barrel(g, 1122, WATER_Y - 7, 11);
	barrel(g, 1117, WATER_Y - 17.6f, 10);
	barrel(g, 1004, WATER_Y - 7, 10);
	gfx_round(g, 1010, WATER_Y - 15, 9, 8, 2);
	gfx_fill(g, lit(HEX(0xc9a46a), 0, 0.1f));
	/* Bollards at the edge. */
	for (i = 0; i < 4; i++) {
		static const short at[4] = {742, 884, 1032, 1106};

		gfx_round(g, at[i], WATER_Y - 6, 4, 7, 1);
		gfx_ellipse(g, (float) at[i] + 2, WATER_Y - 6, 2.8f, 1.3f);
		gfx_fill(g, lit(HEX(0x3d3a3c), 0, 0.1f));
	}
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

	sc.moon = h < 5.4f || h > 19.2f;
	if (sc.moon) {
		t = (h > 12 ? h - 19.2f : h + 24 - 19.2f) / 10.2f;
		sc.lamp_y = 262 - 40 * (float) sin(t * PI);
	}
	else {
		t = (h - 5.4f) / 13.8f;
		sc.lamp_y = 424 - 214 * (float) sin(clampf(t * 1.04f - 0.02f, 0, 1) * PI);
	}
	sc.lamp_x = light_x(t);
}

/* Drops lamps that a nearer house covers. */
static void keep_visible_lamps(void)
{
	int i;
	int n = 0;

	for (i = 0; i < sc.lamps; i++) {
		const Lamp* l = sc.lamp + i;
		const Image* still = sc.layer + l->layer;
		int x = (int) ((l->x + MARGIN + l->w * 0.25f) * sc.zoom);
		int y = (int) ((l->y + l->h * 0.24f) * sc.zoom);
		u32 c;
		int k;
		int off = 0;

		if (x < 0 || y < 0 || x >= still->w || y >= still->h) {
			continue;
		}
		c = still->px[y * still->w + x];
		for (k = 0; k < 24; k += 8) {
			int d = (int) (c >> k & 255) - (int) (l->color >> k & 255);

			off += d < 0 ? -d : d;
		}
		if (off < 40) {
			sc.lamp[n++] = *l;
		}
	}
	sc.lamps = n;
}

/* Paints everything that stands still in this light. */
void town_paint(float hour)
{
	int w = (int) ((SCENE_W + 2 * MARGIN) * sc.zoom) + 1;
	int i;

	sc.lamps = 0;
	sc.smokes = 0;
	light_at(&sc.now, solar(hour, sc.season));
	place_light(hour, sc.season);
	for (i = 0; i < LAYERS; i++) {
		Gfx g;

		if (!image_fit(sc.layer + i, w, (int) ((i ? WATER_Y + 3 : SCENE_H) * sc.zoom) + 1)) {
			return;
		}
		sc.painting = i;
		gfx_begin(&g, sc.layer + i, sc.zoom);
		gfx_translate(&g, MARGIN, 0);
		if (i) {
			image_clear(sc.layer + i, 0);
		}
		if (i == LAYER_SKY) {
			sky(&g);
		}
		else if (i == LAYER_HILLS) {
			paint_hills(&g);
		}
		else if (i == LAYER_BACK) {
			paint_back(&g);
		}
		else {
			paint_front(&g);
		}
		gfx_end(&g);
	}
	paint_clouds();
	keep_visible_lamps();
}
