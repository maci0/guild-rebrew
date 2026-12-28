/* The great things of the sky: the fall from the stars, a comet, a dragon and a black hole. */
#include "heavens.h"

#include "effects.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define HOLE_REACH 176 /* units from the center that the lens bends */
#define HOLE_R 31.0f
#define TURNS 512
#define RINGS 48

typedef struct {
	short sx; /* where the light of this pixel comes from, relative to it */
	short sy;
	u16 turn;
	u8 ring;
	u8 glow; /* of the disc, before its texture */
	u8 dark; /* 255 inside the shadow */
	u8 heat;
} Bend;

static struct {
	Image space;
	Bend* bend;
	u32* under;
	int side;
	float zoom;
	u8 disc[RINGS][TURNS];
	float hole;      /* 0 to 1 */
	float hole_left; /* seconds */
	float dragon;    /* seconds until it comes, below 0 while it flies */
} hv;

/* ---- The fall ---- */

int heavens_open(void)
{
	Gfx g;
	u32 state = 1402;
	float stops[4] = {0, 170, 330, FALL_H};
	u32 colors[4];
	Box all;
	int i;
	int x;
	int y;

	if (!image_new(&hv.space, (int) (SCENE_W * sc.zoom + 0.5f), (int) (FALL_H * sc.zoom + 0.5f)) || !hv.space.px) {
		return 0;
	}
	colors[0] = HEX(0x020309);
	colors[1] = color_mix(HEX(0x070b1e), sc.now.sky[0], 0.12f);
	colors[2] = color_mix(HEX(0x0c1634), sc.now.sky[0], 0.5f);
	colors[3] = sc.now.sky[0];
	all = box_make(0, 0, hv.space.w, hv.space.h);
	gfx_begin(&g, &hv.space, sc.zoom);
	gfx_sky(&g, stops, colors, 4, &all);
	/* Nebulae in violet and teal, with dust in front. */
	for (y = 0; y < hv.space.h; y++) {
		u32* o = hv.space.px + y * hv.space.w;
		float uy = (float) y / sc.zoom;
		float fade = clampf(1.25f - uy / 300, 0, 1);

		if (fade <= 0) {
			break;
		}
		for (x = 0; x < hv.space.w; x++) {
			float ux = (float) x / sc.zoom;
			float n = noise2(ux / 190, uy / 120, 11) * 0.6f + noise2(ux / 60, uy / 44, 12) * 0.28f +
					  noise2(ux / 19, uy / 15, 13) * 0.12f;
			float d = (uy - 120 - (ux - 600) * 0.16f) / 110;
			float a = (float) exp(-d * d) * clampf((n - 0.34f) * 2.6f, 0, 1) * fade;

			o[x] = color_mix(o[x], color_mix(HEX(0x5a3c9e), HEX(0x2f8fae), noise2(ux / 140, uy / 90, 14)), a * 0.62f);
			o[x] = color_mix(o[x], HEX(0xffd9c0), a * a * 0.3f);
		}
	}
	for (i = 0; i < 620; i++) {
		float ux = rnd_float(&state, 0, SCENE_W);
		float uy = rnd_float(&state, 0, 1) * rnd_float(&state, 0.4f, 1) * FALL_H;
		float r = rnd_float(&state, 0, 1);
		float bright = clampf(1.1f - uy / (300 + 160 * sc.now.night), 0, 1);

		r = r * r * r * 3.4f + 0.7f;
		fx_glow(
			&g,
			ux,
			uy,
			r * 2,
			color_mix(HEX(0xbfd2ff), HEX(0xffe2b8), rnd_float(&state, 0, 1)),
			bright * rnd_float(&state, 0.4f, 1)
		);
	}
	gfx_end(&g);
	return 1;
}

void heavens_fall(Image* frame, const Image* stage, float down)
{
	int dy = (int) (down * sc.zoom);
	Gfx g;
	int i;

	image_blend(frame, stage, 0, dy, 0, 1);
	if (hv.space.px) {
		image_blend(frame, &hv.space, 0, dy - hv.space.h, 0, 1);
	}
	/* Clouds rush past the eye. */
	gfx_begin(&g, frame, sc.zoom);
	for (i = 0; i < 7; i++) {
		const Image* im = i % 2 ? &sc.cloud[i % 4].im : &sc.storm[i % STORMS].im;
		float x = (float) (i * 397 % 1240) - 120;
		float y = (down - 330 + (float) (i * 83 % 220)) * 2.1f + 300;
		float a = clampf((down - 14) / 90, 0, 1);

		image_blend(frame, im, (int) (x * sc.zoom), (int) (y * sc.zoom), &g.clip, a * (i % 2 ? 0.9f : 0.5f));
	}
	gfx_end(&g);
}

void heavens_close(void)
{
	image_free(&hv.space);
}

/* ---- Comet and dragon ---- */

static void comet(Gfx* g)
{
	/* The great comet of 1402 could be seen by day. */
	float power = clampf((sc.now.night - 0.7f) * 3.4f, 0, 1) * (1 - sc.rain) * (1 - hv.hole);
	float x = 1092;
	float y = 322;
	int i;

	if (power < 0.02f || sc.season == WINTER || !seen(g, x - 30, 130, 200, 230)) {
		return;
	}
	for (i = 0; i < 7; i++) {
		float a = -0.98f + (float) i * 0.052f;
		float len = 205 - (float) (i * i) * 2.2f + 9 * (float) sin(sc.seconds * 1.3f + (float) i * 1.9f);
		float bow = 6 + (float) i * 5;
		float tx = x + len * (float) cos(a);
		float ty = y + len * (float) sin(a);
		u32 c = i < 2 ? HEX(0x8fd0ff) : HEX(0xfff0d0);

		gfx_move(g, x - 1.5f, y - 1.5f);
		gfx_quad(g, (x + tx) / 2 + bow * 0.5f, (y + ty) / 2 + bow, tx, ty);
		gfx_quad(g, (x + tx) / 2 + bow * 0.5f + 5, (y + ty) / 2 + bow + 6, x + 1.5f, y + 2);
		gfx_fill_radial(g, x, y, len, color_alpha(c, 0.5f * power), color_alpha(c, 0));
	}
	fx_glow(g, x, y, 24, HEX(0xbfe0ff), 0.5f * power);
	fx_glow(g, x, y, 7, HEX(0xffffff), power);
}

static void dragon(Gfx* g)
{
	/* It flies from the right to the left and passes before the moon. */
	float t = -hv.dragon;
	float x;
	float y;
	float flap;
	float s = 0.92f;
	u32 c;
	Matrix keep = g->m;
	int i;

	if (t <= 0 || sc.now.night < 0.7f || sc.rain > 0.3f) {
		return;
	}
	x = sc.lamp_x + 330 - t * 66;
	y = sc.lamp_y - 4 + 13 * (float) sin(t * 0.9f);
	if (!seen(g, x - 60, y - 50, 130, 100)) {
		return;
	}
	c = color_mix(HEX(0x070a18), sc.now.sky[1], 0.12f);
	flap = (float) sin(t * 5.4f);
	gfx_translate(g, x, y + flap * 1.6f);
	gfx_scale(g, s, s);
	/* Tail, body and neck in one line. */
	gfx_move(g, 46, 2 + 5 * (float) sin(t * 3));
	gfx_cubic(g, 34, 8 + 3 * (float) sin(t * 3 + 1), 22, -3, 10, 1);
	gfx_cubic(g, 0, 4, -10, 5, -16, -2);
	gfx_cubic(g, -20, -7, -25, -10, -31, -7);
	gfx_pen(g, 0.8f, 7.4f, 2.6f, c);
	gfx_move(g, 50, 2 + 5 * (float) sin(t * 3));
	gfx_line(g, 44, -2 + 5 * (float) sin(t * 3));
	gfx_line(g, 44, 6 + 5 * (float) sin(t * 3));
	gfx_fill(g, c);
	/* Head with horns and open jaws. */
	gfx_move(g, -28, -10);
	gfx_line(g, -22, -14.4f);
	gfx_line(g, -28, -11);
	gfx_quad(g, -34, -12, -42, -7.6f);
	gfx_line(g, -35, -6.6f);
	gfx_line(g, -40, -3.4f);
	gfx_quad(g, -32, -2.6f, -27, -5);
	gfx_fill(g, c);
	for (i = 0; i < 2; i++) {
		/* The far wing is a little behind. */
		float f = flap * (i ? 1.0f : 0.86f) - (i ? 0.0f : 0.12f);
		float up = -30 * f;
		float o = i ? 0.0f : 5.0f;

		gfx_move(g, -9 + o, -1);
		gfx_quad(g, -13 + o, up * 0.7f - 4, -4 + o, up - 6);
		gfx_quad(g, 14 + o, up * 0.9f - 3, 27 + o, up * 0.62f + 4);
		gfx_quad(g, 20 + o, up * 0.44f + 2, 17 + o, up * 0.24f + 5);
		gfx_quad(g, 12 + o, up * 0.3f + 1, 8 + o, 3);
		gfx_quad(g, 0 + o, 5, -9 + o, -1);
		gfx_fill(g, i ? c : color_mix(c, sc.now.sky[1], 0.25f));
	}
	g->m = keep;
	/* Now and then it breathes fire. */
	if (t > 6.2f && t < 7.6f) {
		float a = (float) sin((t - 6.2f) / 1.4f * PI);

		for (i = 0; i < 9; i++) {
			float k = (float) i / 8;

			fx_glow(
				g,
				x - 40 * s - k * 40 * a,
				y - 4 + k * 7 + 3 * (float) sin(t * 40 + (float) i * 2),
				4 + k * 12 * a,
				color_mix(HEX(0xfff2b0), HEX(0xff5a1c), k),
				0.75f * a * (1 - k * 0.6f)
			);
		}
	}
}

void heavens_sky(Gfx* g)
{
	comet(g);
	dragon(g);
}

/* ---- The black hole ---- */

static int bend_light(void)
{
	/* The path of the light depends only on the place, so it is worked out once for each scale. */
	int side = (int) (2 * HOLE_REACH * sc.zoom);
	int x;
	int y;

	if (hv.bend && hv.side == side) {
		return 1;
	}
	free(hv.bend);
	free(hv.under);
	hv.side = side;
	hv.bend = (Bend*) gfx_alloc((unsigned int) (side * side) * sizeof(Bend));
	hv.under = (u32*) gfx_alloc((unsigned int) (side * side) * sizeof(u32));
	if (!hv.bend || !hv.under) {
		free(hv.bend);
		free(hv.under);
		hv.bend = 0;
		hv.under = 0;
		return 0;
	}
	for (y = 0; y < RINGS; y++) {
		for (x = 0; x < TURNS; x++) {
			/* Streaks of gas, wound tighter near the hole. The noise closes after one turn. */
			float a = (float) x * 2 * PI / TURNS;
			float r = (float) y;
			float n =
				noise2(9 + 4 * (float) cos(a + r * 0.05f), r * 0.55f + 30 + 4 * (float) sin(a + r * 0.05f), 21) * 0.6f +
				noise2(30 + 9 * (float) cos(a), r * 1.3f + 60 + 9 * (float) sin(a), 22) * 0.4f;

			hv.disc[y][x] = (u8) (int) (255 * clampf(0.3f + (n - 0.3f) * 1.5f, 0.12f, 1));
		}
	}
	for (y = 0; y < side; y++) {
		for (x = 0; x < side; x++) {
			Bend* b = hv.bend + y * side + x;
			float dx = ((float) x + 0.5f) / sc.zoom - HOLE_REACH;
			float dy = ((float) y + 0.5f) / sc.zoom - HOLE_REACH;
			float d = (float) sqrt(dx * dx + dy * dy) + 0.001f;
			float edge = clampf((HOLE_REACH - d) / 60, 0, 1);
			/* A point lens: light at d started at d - E * E / d. */
			float from = d - 62 * 62 / d * smooth(edge);
			float lean = dy + dx * 0.16f; /* the disc is tilted a little */
			float v = lean / 0.13f;
			float flat = (float) sqrt(dx * dx + v * v);
			float glow = 0;
			float turn = 0;
			float ring = 0;
			float heat = 0;

			if (from < -d * 3) {
				from = -d * 3;
			}
			b->sx = (short) (int) (dx * (from / d - 1) * sc.zoom);
			b->sy = (short) (int) (dy * (from / d - 1) * sc.zoom);
			b->dark = (u8) (int) (255 * clampf((HOLE_R - d) * sc.zoom * 0.7f + 0.5f, 0, 1));
			/* The far side of the disc appears as an arc over the shadow and a fainter one below. */
			if (d > HOLE_R * 1.02f && d < HOLE_R * 2.3f) {
				float k = (d / HOLE_R - 1.02f) / 1.28f;

				glow = (float) exp(-k * 3.6f) * (dy < 0 ? 1.0f : 0.6f) * clampf(k * 14, 0, 1);
				turn = (float) atan2(dy, dx);
				ring = k;
				heat = 1 - k;
			}
			/* The near side crosses in front. */
			if (flat > HOLE_R * 1.35f && flat < HOLE_R * 4.9f && (lean > 0 || d > HOLE_R)) {
				float k = (flat / HOLE_R - 1.35f) / 3.55f;
				float strong = (float) exp(-k * 2.3f) * clampf(k * 16, 0, 1) * clampf((1 - k) * 4, 0, 1);

				if (strong > glow * 0.8f) {
					glow = strong;
					turn = (float) atan2(v, dx);
					ring = k;
					heat = 1 - k;
					if (lean > 0) {
						b->dark = 0;
						b->dark = (u8) (int) (255 * clampf((HOLE_R - d) * sc.zoom * 0.7f + 0.5f, 0, 1) * (1 - strong));
					}
				}
			}
			/* The side that turns toward us is brighter. */
			glow *= 1 - 0.55f * clampf(dx / (HOLE_R * 2.4f), -1, 1);
			b->glow = (u8) (int) (255 * clampf(glow * 0.8f, 0, 1));
			b->turn = (u16) ((int) ((turn + PI) / (2 * PI) * TURNS) & (TURNS - 1));
			b->ring = (u8) (int) (clampf(ring, 0, 0.999f) * RINGS);
			b->heat = (u8) (int) (255 * clampf(heat, 0, 1));
		}
	}
	return 1;
}

void heavens_lens(Gfx* g)
{
	float cx = sc.lamp_x;
	float cy = sc.lamp_y;
	int left;
	int top;
	int x;
	int y;
	int w = g->im->w;
	int h = (int) (WATER_Y * sc.zoom);
	int pull;
	int spin;
	float power = smooth(clampf(hv.hole, 0, 1));
	Box b;

	if (hv.hole <= 0.001f || !bend_light()) {
		return;
	}
	left = (int) (cx * sc.zoom) - hv.side / 2;
	top = (int) (cy * sc.zoom) - hv.side / 2;
	b = box_cut(box_make(left, top, left + hv.side, top + hv.side), box_cut(g->clip, box_make(0, 0, w, h)));
	if (box_empty(&b)) {
		return;
	}
	for (y = b.y0; y < b.y1; y++) {
		memcpy(
			hv.under + (y - top) * hv.side + b.x0 - left,
			g->im->px + y * w + b.x0,
			(size_t) (b.x1 - b.x0) * sizeof(u32)
		);
	}
	pull = (int) (power * 256);
	spin = (int) (sc.seconds * 95);
	for (y = b.y0; y < b.y1; y++) {
		u32* o = g->im->px + y * w;
		const Bend* m = hv.bend + (y - top) * hv.side - left;

		for (x = b.x0; x < b.x1; x++) {
			const Bend* p = m + x;
			int sx = x + p->sx * pull / 256;
			int sy = y + p->sy * pull / 256;
			u32 c;

			sx = sx < b.x0 ? b.x0 : sx >= b.x1 ? b.x1 - 1 : sx;
			sy = sy < b.y0 ? b.y0 : sy >= b.y1 ? b.y1 - 1 : sy;
			c = hv.under[(sy - top) * hv.side + sx - left];
			if (p->dark) {
				c = color_mix(c, HEX(0x000000), (float) p->dark / 255 * power);
			}
			if (p->glow) {
				u32 a = (u32) (p->glow *
								   hv.disc[p->ring][(p->turn + spin * (RINGS + 12 - p->ring) / RINGS) & (TURNS - 1)] >>
							   8) *
							(u32) pull >>
						8;
				u32 heat = p->heat;
				u32 red = (c >> 16 & 255) + a * 330 / 256;
				u32 green = (c >> 8 & 255) + a * (104 + heat * 170 / 256) / 256;
				u32 blue = (c & 255) + a * (26 + heat * heat / 340) / 256;

				c = 0xff000000u | (red > 255 ? 255 : red) << 16 | (green > 255 ? 255 : green) << 8 |
					(blue > 255 ? 255 : blue);
			}
			o[x] = c;
		}
	}
	fx_glow(g, cx, cy, 150, HEX(0xff8a3a), 0.2f * power);
}

void heavens_hole(void)
{
	if (hv.hole_left <= 0) {
		hv.hole_left = 13;
	}
}

float heavens_pull(void)
{
	return hv.hole;
}

int heavens_step(float step)
{
	int was = hv.hole_left > 0;

	hv.dragon -= step;
	if (hv.dragon < -13) {
		hv.dragon = 34;
	}
	if (hv.hole_left > 0) {
		hv.hole_left -= step;
	}
	if (hv.hole_left > 0) {
		hv.hole = clampf(hv.hole + step * 0.55f, 0, 1);
	}
	else {
		hv.hole = clampf(hv.hole - step * 1.1f, 0, 1);
	}
	return was && hv.hole_left <= 0;
}

void heavens_free(void)
{
	image_free(&hv.space);
	free(hv.bend);
	free(hv.under);
	hv.bend = 0;
	hv.under = 0;
}
