#include "seal.h"

#include "text.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define PI 3.14159265f
#define ROOM (SEAL_R + 8)
#define SHADOW_CACHE 3

typedef struct {
	int left, right;
} Span;

typedef struct {
	Box clip;
	float x;
	float y;
	Image layer[2];
	Span (*bounds)[2];
} SealShadow;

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
	Span* solid;
	/* What `lit` shows, to light it again only after a change. */
	Point light;
	float melt;
	float glow;
	int fresh;
	SealShadow shadow[SHADOW_CACHE];
	int shadow_next;
} se;

void seal_free(void)
{
	int i;

	free(se.from);
	free(se.to);
	free(se.mix);
	free(se.pour);
	free(se.solid);
	image_free(&se.lit);
	for (i = 0; i < SHADOW_CACHE; i++) {
		image_free(&se.shadow[i].layer[0]);
		image_free(&se.shadow[i].layer[1]);
		free(se.shadow[i].bounds);
	}
	memset(&se, 0, sizeof(se));
}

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

int seal_shape(float zoom, const Arms* arms, const char* legend)
{
	int size = (int) (2 * ROOM * zoom) + 1;
	unsigned int area = (unsigned int) (size * size);
	Image blank = {0, 0, 0};
	Gfx g;
	u8* high;
	u8* soft;
	u8* line;
	int x;
	int y;
	int i;

	if (size != se.size || zoom != se.zoom) {
		seal_free();
		se.from = (float*) gfx_alloc(area * sizeof(float));
		se.to = (float*) gfx_alloc(area * sizeof(float));
		se.mix = (float*) gfx_alloc(area * sizeof(float));
		se.solid = (Span*) gfx_alloc(size * sizeof(Span));
		if (!se.from || !se.to || !se.mix || !image_new(&se.lit, size, size)) {
			seal_free();
			return 0;
		}
		se.size = size;
		se.zoom = zoom;
	}
	else {
		memcpy(se.from, se.mix, area * sizeof(float));
	}
	high = (u8*) gfx_alloc(area);
	soft = (u8*) gfx_alloc(area);
	line = (u8*) gfx_alloc(area);
	if (!high || !soft || !line || !image_new(&blank, size, size)) {
		free(high);
		free(soft);
		free(line);
		return 0;
	}
	memset(high, 0, area);
	memset(line, 0, area);
	gfx_begin(&g, &blank, zoom);
	arms_relief(&g, arms, ROOM - 27, ROOM - 31, 54, high, line, size, size);
	/* The legend between two rings, and a circle of beads. */
	{
		const char* p = legend;
		float ring = SEAL_R * 0.632f;
		int letters = 0;

		while (utf8_next(&p)) {
			letters++;
		}
		ring = (2 * PI * ring - text_width(&g, FACE_TITLE, 13, legend)) / (float) (letters ? letters : 1);
		text_ring(&g, FACE_TITLE, 13, ROOM, ROOM, SEAL_R * 0.632f, 0, ring, legend);
	}
	gfx_mask(&g, high, size, size);
	gfx_ellipse(&g, ROOM, ROOM, SEAL_R * 0.785f, SEAL_R * 0.785f);
	gfx_hole(&g, ROOM, ROOM, SEAL_R * 0.765f, SEAL_R * 0.765f);
	gfx_mask(&g, high, size, size);
	for (i = 0; i < 56; i++) {
		float a = (float) i * PI / 28;

		gfx_ellipse(&g, ROOM + SEAL_R * 0.57f * (float) cos(a), ROOM + SEAL_R * 0.57f * (float) sin(a), 1.25f, 1.25f);
	}
	gfx_mask(&g, high, size, size);
	gfx_end(&g);
	image_free(&blank);
	memcpy(soft, high, area);
	mask_blur(soft, size, size, (int) (0.7f * zoom + 0.5f));
	mask_blur(line, size, size, (int) (0.3f * zoom + 0.5f));
	for (y = 0; y < size; y++) {
		for (x = 0; x < size; x++) {
			float dx = ((float) x + 0.5f) / zoom - ROOM;
			float dy = ((float) y + 0.5f) / zoom - ROOM;
			float r = (float) sqrt(dx * dx + dy * dy);
			float a = (float) atan2(dy, dx);
			float e = edge(a);
			float in = SEAL_R * (0.815f + 0.006f * (float) sin(4 * a + 2));
			float mid = (in + e) / 2;
			float half = (e - in) / 2;
			float h;
			int k = y * size + x;

			if (r > e + 1) {
				se.to[k] = 0;
				continue;
			}
			/* The matrix pushed the wax down in the middle and up into a rim. */
			h = 7.6f * bump((r - mid) / (half + 0.8f)) * (1 + 0.1f * noise1(a * 5 + 40, 3) - 0.05f);
			if (r < in + 3) {
				float t = smooth(clampf((in + 3 - r) / 5, 0, 1));
				float ground = 2.6f + 0.35f * noise2(dx / 9 + 50, dy / 9 + 50, 7) - r * r * 0.00016f;

				h = h * (1 - t) + ground * t;
			}
			h += ((float) high[k] * 0.45f + (float) soft[k] * 0.55f) * (2.5f / 255);
			h -= (float) line[k] * (0.45f / 255);
			h += 0.13f * noise2(dx / 2.2f + 70, dy / 2.2f + 70, 12) + 0.3f * noise2(dx / 7 + 90, dy / 7 + 90, 15);
			se.to[k] = h;
		}
	}
	if (!se.fresh) {
		memcpy(se.from, se.to, area * sizeof(float));
		se.fresh = 1;
	}
	se.melt = -1;
	free(se.pour);
	se.pour = NULL;
	free(high);
	free(soft);
	free(line);
	return 1;
}

void seal_pour(float t)
{
	int n = se.size;
	double scale = 0.12f + 0.88f * smooth(t);
	int i;

	/* Only the scale and height change as the wax spreads. */
	if (!se.pour && n) {
		int x;
		int y;

		se.pour = (PourSample*) gfx_alloc(n * n * sizeof(PourSample));
		for (y = 0; y < n; y++) {
			for (x = 0; x < n; x++) {
				float dx = ((float) x + 0.5f) / se.zoom - ROOM;
				float dy = ((float) y + 0.5f) / se.zoom - ROOM;
				/* Preserve the original x87 rounding of the angle before evaluating the rim. */
				volatile float angle = (float) atan2(dy, dx);

				se.pour[y * n + x].radius = (float) sqrt(dx * dx + dy * dy);
				se.pour[y * n + x].edge = edge(angle);
			}
		}
	}
	for (i = 0; i < n * n; i++) {
		float r = se.pour[i].radius;
		float e = (float) (se.pour[i].edge * scale);

		se.mix[i] = r >= e ? 0 : (float) sqrt(1 - r * r / (e * e)) * (11 - 5 * t);
	}
}

static u32 to_byte(float v)
{
	return v <= 0 ? 0 : v >= 255 ? 255 : (u32) (int) v;
}

#define WAX_ROWS 8

typedef struct {
	Point light;
	float glow;
} Lamp;

/* Read the finished height map, including neighbors across band edges. */
static void light_wax(void* data, int band)
{
	const Lamp* lamp = (const Lamp*) data;
	Point light = lamp->light;
	float glow = lamp->glow;
	int top = band * WAX_ROWS;
	int n = se.size;
	float z = se.zoom;
	float len = (float) sqrt(light.x * light.x + light.y * light.y);
	float reach = len > 1 ? clampf(len / 260, 0.35f, 0.95f) / len : 0;
	float lx = light.x * reach;
	float ly = light.y * reach;
	float lz = 0.92f;
	float s = (float) sqrt(lx * lx + ly * ly + lz * lz);
	float hx;
	float hy;
	float hz;
	int x;
	int y;

	lx /= s;
	ly /= s;
	lz /= s;
	hx = lx;
	hy = ly;
	hz = lz + 1;
	s = (float) sqrt(hx * hx + hy * hy + hz * hz);
	hx /= s;
	hy /= s;
	hz /= s;
	for (y = top; y < n && y < top + WAX_ROWS; y++) {
		const float* m = se.mix + y * n;
		u32* o = se.lit.px + y * n;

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

static void shadow_layer(Gfx* g, float x, float y, float radius)
{
	gfx_ellipse(g, x, y, radius, radius);
	gfx_fill_radial(g, x, y, radius, color_alpha(HEX(0x2b1206), 0.95f), color_alpha(HEX(0x2b1206), 0));
}

/* Only the shape changes the alpha channel. Measure the opaque middle
 * after a pour or a change of relief, then reuse it as the light moves. */
static void solid_wax(void)
{
	int y;

	for (y = 0; y < se.size; y++) {
		const u32* row = se.lit.px + y * se.size;
		int left = se.size / 2;
		int right = left;

		while (left && (row[left - 1] >> 24) == 255) {
			left--;
		}
		while (right < se.size && (row[right] >> 24) == 255) {
			right++;
		}
		se.solid[y].left = left;
		se.solid[y].right = right;
	}
}

static void seal_shadow(Gfx* g, float cx, float cy, float press, int left, int top)
{
	float x = cx + 2 - press;
	float y = cy + 5 - press * 3;
	float outer = SEAL_R * (1.16f - 0.06f * press);
	float inner = SEAL_R * 1.05f;
	float z = se.zoom;
	Box clip;
	SealShadow* shadow = 0;
	int i;

	if (press || g->m.a != z || g->m.d != z || g->m.b || g->m.c || g->m.e || g->m.f) {
		shadow_layer(g, x, y, outer);
		shadow_layer(g, x, y, inner);
		return;
	}
	clip = box_cut(
		g->clip,
		box_make(
			below((x - outer) * z) - 1,
			below((y - outer) * z) - 1,
			above((x + outer) * z) + 2,
			above((y + outer) * z) + 2
		)
	);
	clip = box_cut(clip, box_make(0, 0, g->im->w, g->im->h));
	if (box_empty(&clip)) {
		return;
	}
	for (i = 0; i < SHADOW_CACHE; i++) {
		SealShadow* entry = se.shadow + i;

		if (entry->layer[0].px && entry->x == x && entry->y == y && !memcmp(&entry->clip, &clip, sizeof(clip))) {
			shadow = entry;
			break;
		}
	}
	if (!shadow) {
		Image canvas = {0, 0, 0};
		Gfx paint;

		shadow = se.shadow + se.shadow_next;
		se.shadow_next = (se.shadow_next + 1) % SHADOW_CACHE;
		shadow->clip = clip;
		shadow->x = x;
		shadow->y = y;
		/* Render at the original coordinates so sampling and dithering stay aligned. */
		image_new(&canvas, clip.x1, clip.y1);
		gfx_begin(&paint, &canvas, z);
		paint.clip = clip;
		free(shadow->bounds);
		shadow->bounds = gfx_alloc((unsigned int) (clip.y1 - clip.y0) * sizeof(*shadow->bounds));
		for (i = 0; i < 2; i++) {
			Image* layer = shadow->layer + i;
			int row;

			image_new(layer, clip.x1 - clip.x0, clip.y1 - clip.y0);
			image_clear(&canvas, 0);
			shadow_layer(&paint, x, y, i ? inner : outer);
			for (row = 0; row < layer->h; row++) {
				Span* span = &shadow->bounds[row][i];
				u32* pixels = layer->px + row * layer->w;

				/* Cache the nonempty part of each shadow row. The two circles
				 * leave different margins, particularly near the top and bottom. */
				memcpy(pixels, canvas.px + (clip.y0 + row) * canvas.w + clip.x0, (size_t) layer->w * sizeof(u32));
				span->left = 0;
				span->right = layer->w;
				while (span->left < span->right && !pixels[span->left]) {
					span->left++;
				}
				while (span->right > span->left && !pixels[span->right - 1]) {
					span->right--;
				}
			}
		}
		gfx_end(&paint);
		image_free(&canvas);
	}
	for (i = clip.y0; i < clip.y1; i++) {
		int row = i - top;
		int w = clip.x1 - clip.x0;
		int at = (i - clip.y0) * w;
		u32* out = g->im->px + i * g->im->w + clip.x0;
		int end = w;
		int start = w;
		int k;

		if (row >= 0 && row < se.size) {
			const Span* wax = se.solid + row;

			end = left + wax->left - clip.x0;
			start = left + wax->right - clip.x0;
		}
		for (k = 0; k < 2; k++) {
			const u32* in = shadow->layer[k].px + at;
			const Span* span = &shadow->bounds[i - clip.y0][k];
			int x0 = start > span->left ? start : span->left;
			int x1 = end < span->right ? end : span->right;

			if (x1 > span->left) {
				image_over_span(out + span->left, in + span->left, x1 - span->left);
			}
			if (x0 < span->right) {
				image_over_span(out + x0, in + x0, span->right - x0);
			}
		}
	}
}

void seal_light(Point light, float melt, float glow)
{
	int i;
	int area = se.size * se.size;
	Lamp lamp;

	if (!se.fresh) {
		return;
	}
	light.x = (float) below(light.x / 4) * 4;
	light.y = (float) below(light.y / 4) * 4;
	glow = (float) below(glow * 32) / 32;
	if (melt != se.melt || se.pour || light.x != se.light.x || light.y != se.light.y || glow != se.glow) {
		if (melt != se.melt && !se.pour) {
			float t = smooth(clampf(melt, 0, 1));

			for (i = 0; i < area; i++) {
				se.mix[i] = se.from[i] + (se.to[i] - se.from[i]) * t;
			}
		}
		lamp.light = light;
		lamp.glow = glow;
		gfx_each(light_wax, &lamp, (se.size + WAX_ROWS - 1) / WAX_ROWS);
		if (melt != se.melt || se.pour) {
			solid_wax();
		}
		se.melt = melt;
		se.light = light;
		se.glow = glow;
	}
}

void seal_draw(Gfx* g, float cx, float cy, float press)
{
	int left;
	int top;

	if (!se.fresh) {
		return;
	}
	left = below((cx - ROOM) * se.zoom + 0.5f);
	top = below((cy - ROOM + press * 2) * se.zoom + 0.5f);
	seal_shadow(g, cx, cy, press, left, top);
	image_blend(g->im, &se.lit, left, top, &g->clip, 1);
}

static void tail(Gfx* g, float x, float y, float lean, float sway, u32 color, u32 stripe)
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
		tail(
			g,
			cx - 20,
			cy + 52,
			-26,
			sway,
			color_mix(color, HEX(0x1a0d08), 0.15f),
			color_mix(stripe, HEX(0x1a0d08), 0.12f)
		);
	}
	tail(g, cx + 20, cy + 54, 24, sway * 0.8f, color, stripe);
}
