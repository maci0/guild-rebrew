#include "seal.h"

#include "seal_shadow.h"
#include "text.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define PI 3.14159265f
#define ROOM (SEAL_R + 8) /* from the center to the border of the picture */
#define NO_WAX (-1000.0f)

typedef struct {
	double edge;
	float radius;
} PourSample;

static struct {
	float zoom;
	int size;
	float* from; /* heights in units */
	float* to;
	float* mix;
	PourSample* pour;
	Image lit;
	Span* solid; /* the opaque middle of each row */
	/* What `lit` shows, to light it again only after a change. */
	Point light;
	float melt;
	float glow;
	int fresh;
} seal;

void seal_free(void)
{
	free(seal.from);
	free(seal.to);
	free(seal.mix);
	free(seal.pour);
	free(seal.solid);
	image_free(&seal.lit);
	seal_shadow_free();
	memset(&seal, 0, sizeof(seal));
}

/* ---- The shape ---- */

/* The wax ran out unevenly before it set. */
static float edge(float a)
{
	float run = (float) sin(2 * a + 0.4f) * (float) sin(7 * a + 1.1f);

	return SEAL_R * (0.947f + 0.016f * (float) sin(3 * a + 1) + 0.013f * (float) sin(5 * a + 2.3f) +
					 0.012f * (float) sin(8 * a + 0.7f) + 0.006f * (float) sin(17 * a) + 0.022f * run * run);
}

int seal_hit(float dx, float dy)
{
	return dx * dx + dy * dy < SEAL_R * SEAL_R;
}

static float bump(float t)
{
	return t <= -1 || t >= 1 ? 0 : (float) sqrt(1 - t * t);
}

/* The legend runs around between two rings. */
static void draw_legend(Gfx* g, const char* legend)
{
	const char* p = legend;
	float radius = SEAL_R * 0.632f;
	float gap;
	int letters = 0;

	while (utf8_next(&p)) {
		letters++;
	}
	gap = (2 * PI * radius - text_width(g, FACE_TITLE, 13, legend)) / (float) (letters ? letters : 1);
	text_ring(g, FACE_TITLE, 13, ROOM, ROOM, radius, 0, gap, legend);
}

/* Draws what stands out into `high` and what is engraved into `line`. */
static void draw_relief(const Arms* arms, const char* legend, u8* high, u8* line)
{
	Image blank = {0, 0, 0};
	int size = seal.size;
	Gfx g;
	int i;

	image_new(&blank, size, size);
	gfx_begin(&g, &blank, seal.zoom);
	arms_relief(&g, arms, ROOM - 27, ROOM - 31, 54, high, line, size, size);
	draw_legend(&g, legend);
	gfx_mask(&g, high, size, size);
	gfx_ellipse(&g, ROOM, ROOM, SEAL_R * 0.785f, SEAL_R * 0.785f);
	gfx_hole(&g, ROOM, ROOM, SEAL_R * 0.765f, SEAL_R * 0.765f);
	gfx_mask(&g, high, size, size);
	/* A circle of beads. */
	for (i = 0; i < 56; i++) {
		float a = (float) i * PI / 28;

		gfx_ellipse(&g, ROOM + SEAL_R * 0.57f * (float) cos(a), ROOM + SEAL_R * 0.57f * (float) sin(a), 1.25f, 1.25f);
	}
	gfx_mask(&g, high, size, size);
	gfx_end(&g);
	image_free(&blank);
}

/* The height of the bare wax at dx, dy units from the center. */
static float wax_height(float dx, float dy)
{
	float r = (float) sqrt(dx * dx + dy * dy);
	float a = (float) atan2(dy, dx);
	float e = edge(a);
	float in = SEAL_R * (0.815f + 0.006f * (float) sin(4 * a + 2));
	float mid = (in + e) / 2;
	float half = (e - in) / 2;
	float h;

	if (r > e + 1) {
		return NO_WAX;
	}
	/* The matrix pushed the wax down in the middle and up into a rim. */
	h = 7.6f * bump((r - mid) / (half + 0.8f)) * (1 + 0.1f * noise1(a * 5 + 40, 3) - 0.05f);
	if (r < in + 3) {
		float t = smooth(clampf((in + 3 - r) / 5, 0, 1));
		float ground = 2.6f + 0.35f * noise2(dx / 9 + 50, dy / 9 + 50, 7) - r * r * 0.00016f;

		h = h * (1 - t) + ground * t;
	}
	return h;
}

int seal_shape(float zoom, const Arms* arms, const char* legend)
{
	int size = (int) (2 * ROOM * zoom) + 1;
	unsigned int area = (unsigned int) (size * size);
	u8* high;
	u8* soft;
	u8* line;
	int x;
	int y;

	if (size != seal.size || zoom != seal.zoom) {
		seal_free();
		seal.from = (float*) gfx_alloc(area * sizeof(float));
		seal.to = (float*) gfx_alloc(area * sizeof(float));
		seal.mix = (float*) gfx_alloc(area * sizeof(float));
		seal.solid = (Span*) gfx_alloc(size * sizeof(Span));
		image_new(&seal.lit, size, size);
		seal.size = size;
		seal.zoom = zoom;
	}
	else {
		memcpy(seal.from, seal.mix, area * sizeof(float));
	}
	high = (u8*) gfx_alloc(area);
	soft = (u8*) gfx_alloc(area);
	line = (u8*) gfx_alloc(area);
	draw_relief(arms, legend, high, line);
	memcpy(soft, high, area);
	mask_blur(soft, size, size, (int) (0.7f * zoom + 0.5f));
	mask_blur(line, size, size, (int) (0.3f * zoom + 0.5f));
	for (y = 0; y < size; y++) {
		for (x = 0; x < size; x++) {
			float dx = ((float) x + 0.5f) / zoom - ROOM;
			float dy = ((float) y + 0.5f) / zoom - ROOM;
			float h = wax_height(dx, dy);
			int k = y * size + x;

			if (h == NO_WAX) {
				seal.to[k] = 0;
				continue;
			}
			h += ((float) high[k] * 0.45f + (float) soft[k] * 0.55f) * (2.5f / 255);
			h -= (float) line[k] * (0.45f / 255);
			h += 0.13f * noise2(dx / 2.2f + 70, dy / 2.2f + 70, 12) + 0.3f * noise2(dx / 7 + 90, dy / 7 + 90, 15);
			seal.to[k] = h;
		}
	}
	if (!seal.fresh) {
		memcpy(seal.from, seal.to, area * sizeof(float));
		seal.fresh = 1;
	}
	seal.melt = -1;
	free(seal.pour);
	seal.pour = NULL;
	free(high);
	free(soft);
	free(line);
	return 1;
}

void seal_pour(float t)
{
	int n = seal.size;
	double scale = 0.12f + 0.88f * smooth(t);
	int i;

	/* Only the scale and height change as the wax spreads. */
	if (!seal.pour && n) {
		int x;
		int y;

		seal.pour = (PourSample*) gfx_alloc(n * n * sizeof(PourSample));
		for (y = 0; y < n; y++) {
			for (x = 0; x < n; x++) {
				float dx = ((float) x + 0.5f) / seal.zoom - ROOM;
				float dy = ((float) y + 0.5f) / seal.zoom - ROOM;
				/* Preserve the original x87 rounding of the angle before evaluating the rim. */
				volatile float angle = (float) atan2(dy, dx);

				seal.pour[y * n + x].radius = (float) sqrt(dx * dx + dy * dy);
				seal.pour[y * n + x].edge = edge(angle);
			}
		}
	}
	for (i = 0; i < n * n; i++) {
		float r = seal.pour[i].radius;
		float e = (float) (seal.pour[i].edge * scale);

		seal.mix[i] = r >= e ? 0 : (float) sqrt(1 - r * r / (e * e)) * (11 - 5 * t);
	}
}

/* ---- The light ---- */

static u32 to_byte(float v)
{
	return v <= 0 ? 0 : v >= 255 ? 255 : (u32) (int) v;
}

#define WAX_ROWS 8

/* The candle and the eye of the player, seen from the wax. */
typedef struct {
	float lx, ly, lz; /* the way to the light */
	float hx, hy, hz; /* halfway between the light and the eye, where wax shines most */
	float glow;       /* of the wax itself */
} Lamp;

static void set_lamp(Lamp* lamp, Point light, float glow)
{
	float away = (float) sqrt(light.x * light.x + light.y * light.y);
	float reach = away > 1 ? clampf(away / 260, 0.35f, 0.95f) / away : 0;
	float lx = light.x * reach;
	float ly = light.y * reach;
	float lz = 0.92f;
	float s = (float) sqrt(lx * lx + ly * ly + lz * lz);

	lx /= s;
	ly /= s;
	lz /= s;
	s = (float) sqrt(lx * lx + ly * ly + (lz + 1) * (lz + 1));
	lamp->lx = lx;
	lamp->ly = ly;
	lamp->lz = lz;
	lamp->hx = lx / s;
	lamp->hy = ly / s;
	lamp->hz = (lz + 1) / s;
	lamp->glow = glow;
}

/* Read the finished height map, including neighbors across band edges. */
static void light_wax(void* data, int band)
{
	const Lamp* lamp = (const Lamp*) data;
	int top = band * WAX_ROWS;
	int n = seal.size;
	float z = seal.zoom;
	float lx = lamp->lx;
	float ly = lamp->ly;
	float lz = lamp->lz;
	float hx = lamp->hx;
	float hy = lamp->hy;
	float hz = lamp->hz;
	float glow = lamp->glow;
	int x;
	int y;

	for (y = top; y < n && y < top + WAX_ROWS; y++) {
		const float* m = seal.mix + y * n;
		u32* o = seal.lit.px + y * n;

		for (x = 0; x < n; x++) {
			float h = m[x];
			float nx;
			float ny;
			float nz;
			float lambert;
			float spec;
			float cover;
			float sheen;
			float cavity;
			float red;
			float green;
			float blue;

			if (h <= 0.02f || x < 2 || y < 2 || x >= n - 2 || y >= n - 2) {
				o[x] = 0;
				continue;
			}
			nx = (m[x - 1] - m[x + 1]) * z * 0.62f;
			ny = (m[x - n] - m[x + n]) * z * 0.62f;
			nz = 1 / (float) sqrt(nx * nx + ny * ny + 1);
			nx *= nz;
			ny *= nz;
			lambert = nx * lx + ny * ly + nz * lz;
			if (lambert < 0) {
				lambert = 0;
			}
			spec = nx * hx + ny * hy + nz * hz;
			if (spec < 0) {
				spec = 0;
			}
			spec *= spec;
			spec *= spec;
			spec *= spec;
			sheen = spec; /* a broad sheen */
			spec *= spec;
			spec *= spec;
			spec *= spec;
			/* Creases lie in shadow. */
			cavity = (m[x - 2] + m[x + 2] + m[x - 2 * n] + m[x + 2 * n]) * 0.25f - h;
			cavity = 1 - clampf(cavity * 0.7f * z, -0.14f, 0.36f);
			lambert = (0.26f + 0.8f * lambert) * cavity;
			/* Old wax is dull: most of its sheen is broad and takes the color of the wax. */
			red = 22 + 116 * lambert + 22 * lambert * lambert + sheen * 34 + spec * 70 + glow * 30;
			green = 5 + 16 * lambert + 14 * lambert * lambert + sheen * 17 + spec * 50 + glow * 15;
			blue = 8 + 17 * lambert + 11 * lambert * lambert + sheen * 16 + spec * 43 + glow * 6;
			cover = clampf(h * 0.62f * (0.6f + 0.4f * z), 0, 1);
			o[x] = to_byte(255 * cover) << 24 | to_byte(to_byte(red) * cover) << 16 |
				   to_byte(to_byte(green) * cover) << 8 | to_byte(to_byte(blue) * cover);
		}
	}
}

/* Only the shape changes the alpha channel. Measure the opaque middle
 * after a pour or a change of relief, then reuse it as the light moves. */
static void solid_wax(void)
{
	int y;

	for (y = 0; y < seal.size; y++) {
		const u32* row = seal.lit.px + y * seal.size;
		int left = seal.size / 2;
		int right = left;

		while (left && (row[left - 1] >> 24) == 255) {
			left--;
		}
		while (right < seal.size && (row[right] >> 24) == 255) {
			right++;
		}
		seal.solid[y].left = left;
		seal.solid[y].right = right;
	}
}

void seal_light(Point light, float melt, float glow)
{
	int i;
	int area = seal.size * seal.size;
	Lamp lamp;

	if (!seal.fresh) {
		return;
	}
	light.x = (float) below(light.x / 4) * 4;
	light.y = (float) below(light.y / 4) * 4;
	glow = (float) below(glow * 32) / 32;
	if (melt != seal.melt || seal.pour || light.x != seal.light.x || light.y != seal.light.y || glow != seal.glow) {
		if (melt != seal.melt && !seal.pour) {
			float t = smooth(clampf(melt, 0, 1));

			for (i = 0; i < area; i++) {
				seal.mix[i] = seal.from[i] + (seal.to[i] - seal.from[i]) * t;
			}
		}
		set_lamp(&lamp, light, glow);
		gfx_each(light_wax, &lamp, (seal.size + WAX_ROWS - 1) / WAX_ROWS);
		if (melt != seal.melt || seal.pour) {
			solid_wax();
		}
		seal.melt = melt;
		seal.light = light;
		seal.glow = glow;
	}
}

void seal_draw(Gfx* g, float cx, float cy, float press)
{
	int left;
	int top;
	Wax wax;

	if (!seal.fresh) {
		return;
	}
	left = below((cx - ROOM) * seal.zoom + 0.5f);
	top = below((cy - ROOM + press * 2) * seal.zoom + 0.5f);
	wax.left = left;
	wax.top = top;
	wax.rows = seal.size;
	wax.solid = seal.solid;
	seal_shadow(g, cx + 2 - press, cy + 5 - press * 3, press, seal.zoom, &wax);
	image_blend(g->im, &seal.lit, left, top, &g->clip, 1);
}

/* ---- The ribbons ---- */

static void draw_tail(Gfx* g, float x, float y, float lean, float sway, u32 color, u32 stripe)
{
	float tx = x + lean + sway;
	float ty = y + 52;
	int i;

	for (i = 0; i < 2; i++) {
		float w = i ? 5.0f : 12.0f;

		gfx_move(g, x - w, y);
		gfx_cubic(g, x - w + lean * 0.2f, y + 20, tx - w - lean * 0.2f, y + 30, tx - w, ty);
		if (!i) {
			gfx_line(g, tx, ty - 9);
		}
		else {
			gfx_line(g, tx - w, ty - 5);
			gfx_line(g, tx, ty - 9);
			gfx_line(g, tx + w, ty - 5);
		}
		gfx_line(g, tx + w, i ? ty - 5 : ty);
		gfx_cubic(g, tx + w - lean * 0.2f, y + 30, x + w + lean * 0.2f, y + 20, x + w, y);
		gfx_fill_linear(
			g,
			tx - 12,
			0,
			color_mix(i ? stripe : color, HEX(0xffffff), 0.1f),
			tx + 12,
			0,
			color_mix(i ? stripe : color, HEX(0x1a0d08), 0.42f)
		);
	}
}

void seal_ribbon(Gfx* g, float cx, float cy, const Arms* arms, float seconds)
{
	u32 color = tincture_color(arms->tincture[0]);
	u32 stripe = tincture_color(arms->charge_tincture);
	float sway = 1.6f * (float) sin(seconds * 0.8f);

	/* The left ribbon starts eight units left of center and only bends farther left. */
	if (g->m.c || g->m.a <= 0 || (cx - 8) * g->m.a + g->m.e >= (float) g->clip.x0) {
		draw_tail(
			g,
			cx - 20,
			cy + 52,
			-26,
			sway,
			color_mix(color, HEX(0x1a0d08), 0.15f),
			color_mix(stripe, HEX(0x1a0d08), 0.12f)
		);
	}
	draw_tail(g, cx + 20, cy + 54, 24, sway * 0.8f, color, stripe);
}
