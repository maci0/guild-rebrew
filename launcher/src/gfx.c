#include "raster.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define PI 3.14159265f
#define CURVE_PIECES 64

/* ---- Work for several processors ---- */

void (*gfx_pool)(Job job, void* data, int count);

void gfx_each(Job job, void* data, int count)
{
	int i;

	if (gfx_pool) {
		gfx_pool(job, data, count);
		return;
	}
	for (i = 0; i < count; i++) {
		job(data, i);
	}
}

/* ---- State ---- */

void gfx_begin(Gfx* g, Image* im, float zoom)
{
	memset(g, 0, sizeof(*g));
	gfx_reuse(g, im, zoom);
}

void gfx_reuse(Gfx* g, Image* im, float zoom)
{
	Matrix m = {0, 0, 0, 0, 0, 0};

	g->im = im;
	g->clip = box_make(0, 0, im->w, im->h);
	m.a = zoom;
	m.d = zoom;
	g->m = m;
	g->path.points = 0;
	g->path.contours = 0;
	g->at.x = 0;
	g->at.y = 0;
	g->zoom = zoom;
	g->prefix = 0;
	g->rows_above = 0;
	g->covered = 0;
	g->alpha = 1;
}

void gfx_end(Gfx* g)
{
	free(g->path.pt);
	free(g->path.first);
	free(g->spare.pt);
	free(g->spare.first);
	free(g->cells);
	image_free(&g->radial.pixels);
	memset(g, 0, sizeof(*g));
}

float gfx_zoom(const Gfx* g)
{
	return (float) sqrt(fabs((double) (g->m.a * g->m.d - g->m.b * g->m.c)));
}

void gfx_clip(Gfx* g, float x, float y, float w, float h)
{
	Box b;

	b.x0 = below(x * g->m.a + g->m.e + 0.5);
	b.y0 = below(y * g->m.d + g->m.f + 0.5);
	b.x1 = below((x + w) * g->m.a + g->m.e + 0.5);
	b.y1 = below((y + h) * g->m.d + g->m.f + 0.5);
	g->clip = box_cut(g->clip, b);
}

void gfx_translate(Gfx* g, float x, float y)
{
	g->m.e += x * g->m.a + y * g->m.c;
	g->m.f += x * g->m.b + y * g->m.d;
}

void gfx_scale(Gfx* g, float x, float y)
{
	g->m.a *= x;
	g->m.b *= x;
	g->m.c *= y;
	g->m.d *= y;
}

void gfx_rotate(Gfx* g, float radians)
{
	float s = (float) sin(radians);
	float c = (float) cos(radians);
	Matrix m = g->m;

	g->m.a = m.a * c + m.c * s;
	g->m.b = m.b * c + m.d * s;
	g->m.c = m.c * c - m.a * s;
	g->m.d = m.d * c - m.b * s;
}

/* ---- Paths ---- */

static void add_point(Gfx* g, float x, float y)
{
	Point p;

	p.x = x * g->m.a + y * g->m.c + g->m.e;
	p.y = x * g->m.b + y * g->m.d + g->m.f;
	if (g->path.points == g->path.point_cap) {
		int cap = g->path.point_cap ? g->path.point_cap * 2 : 256;
		Point* grown = (Point*) realloc(g->path.pt, (size_t) cap * sizeof(Point));

		if (grown == 0) {
			exit(3);
		}
		g->path.pt = grown;
		g->path.point_cap = cap;
	}
	g->path.pt[g->path.points++] = p;
}

void gfx_move(Gfx* g, float x, float y)
{
	if (g->path.contours == g->path.contour_cap) {
		int cap = g->path.contour_cap ? g->path.contour_cap * 2 : 64;
		int* grown = (int*) realloc(g->path.first, (size_t) cap * sizeof(int));

		if (grown == 0) {
			exit(3);
		}
		g->path.first = grown;
		g->path.contour_cap = cap;
	}
	g->path.first[g->path.contours++] = g->path.points;
	add_point(g, x, y);
	g->at.x = x;
	g->at.y = y;
}

void gfx_line(Gfx* g, float x, float y)
{
	add_point(g, x, y);
	g->at.x = x;
	g->at.y = y;
}

/* Enough straight pieces that the error stays below a tenth of a pixel. */
static int pieces(const Gfx* g, float deviation)
{
	int n = (int) (sqrt((double) (deviation * gfx_zoom(g))) * 1.6) + 1;

	return n > CURVE_PIECES ? CURVE_PIECES : n;
}

void gfx_quad(Gfx* g, float cx, float cy, float x, float y)
{
	Point p = g->at;
	int n = pieces(g, (float) (fabs(p.x - 2 * cx + x) + fabs(p.y - 2 * cy + y)));
	int i;

	for (i = 1; i <= n; i++) {
		float t = (float) i / (float) n;
		float s = 1 - t;

		add_point(g, s * s * p.x + 2 * s * t * cx + t * t * x, s * s * p.y + 2 * s * t * cy + t * t * y);
	}
	g->at.x = x;
	g->at.y = y;
}

void gfx_cubic(Gfx* g, float ax, float ay, float bx, float by, float x, float y)
{
	Point p = g->at;
	int n = pieces(
		g,
		(float) (fabs(p.x - 2 * ax + bx) + fabs(p.y - 2 * ay + by) + fabs(ax - 2 * bx + x) + fabs(ay - 2 * by + y))
	);
	int i;

	n += 1;
	for (i = 1; i <= n; i++) {
		float t = (float) i / (float) n;
		float s = 1 - t;
		float k0 = s * s * s;
		float k1 = 3 * s * s * t;
		float k2 = 3 * s * t * t;
		float k3 = t * t * t;

		add_point(g, k0 * p.x + k1 * ax + k2 * bx + k3 * x, k0 * p.y + k1 * ay + k2 * by + k3 * y);
	}
	g->at.x = x;
	g->at.y = y;
}

void gfx_rect(Gfx* g, float x, float y, float w, float h)
{
	gfx_move(g, x, y);
	gfx_line(g, x + w, y);
	gfx_line(g, x + w, y + h);
	gfx_line(g, x, y + h);
}

void gfx_arc(Gfx* g, float cx, float cy, float r, float from, float to)
{
	int n = pieces(g, r * 2) * 2 + 2;
	int i;

	for (i = 0; i <= n; i++) {
		float t = from + (to - from) * (float) i / (float) n;
		float x = cx + r * (float) cos(t);
		float y = cy + r * (float) sin(t);

		gfx_line(g, x, y);
	}
}

void gfx_round(Gfx* g, float x, float y, float w, float h, float r)
{
	if (r > w / 2) {
		r = w / 2;
	}
	if (r > h / 2) {
		r = h / 2;
	}
	gfx_move(g, x + r, y);
	gfx_arc(g, x + w - r, y + r, r, -PI / 2, 0);
	gfx_arc(g, x + w - r, y + h - r, r, 0, PI / 2);
	gfx_arc(g, x + r, y + h - r, r, PI / 2, PI);
	gfx_arc(g, x + r, y + r, r, PI, PI * 3 / 2);
}

static Point circle[CURVE_PIECES][(CURVE_PIECES + 1) * 4];
static int circle_ready;

void gfx_prepare(void)
{
	int divisions;

	if (circle_ready) {
		return;
	}
	for (divisions = 1; divisions <= CURVE_PIECES; divisions++) {
		int n = (divisions + 1) * 4;
		int i;

		for (i = 1; i < n; i++) {
			float t = 2 * PI * (float) i / (float) n;

			circle[divisions - 1][i].x = (float) cos(t);
			circle[divisions - 1][i].y = (float) sin(t);
		}
	}
	circle_ready = 1;
}

static void ellipse(Gfx* g, float cx, float cy, float rx, float ry, int reverse)
{
	int divisions = pieces(g, rx > ry ? rx * 2 : ry * 2);
	int n = (divisions + 1) * 4;
	int i;

	gfx_move(g, cx + rx, cy);
	if (circle_ready) {
		const Point* unit = circle[divisions - 1];
		float height = reverse ? -ry : ry;

		/* Stroke joins are already in pixels. Append their vertices
		 * directly when the point buffer has room for the entire arc. */
		if (g->m.a == 1 && g->m.d == 1 && !g->m.b && !g->m.c && !g->m.e && !g->m.f &&
			g->path.points + n - 1 <= g->path.point_cap) {
			Point* p = g->path.pt + g->path.points - 1;

			for (i = 1; i < n; i++) {
				p[i].x = cx + rx * unit[i].x;
				p[i].y = cy + height * unit[i].y;
			}
			g->at = p[n - 1];
			g->path.points += n - 1;
		}
		else {
			for (i = 1; i < n; i++) {
				gfx_line(g, cx + rx * unit[i].x, cy + height * unit[i].y);
			}
		}
	}
	else {
		float turn = reverse ? -2 * PI : 2 * PI;

		for (i = 1; i < n; i++) {
			float t = turn * (float) i / (float) n;

			gfx_line(g, cx + rx * (float) cos(t), cy + ry * (float) sin(t));
		}
	}
}

void gfx_ellipse(Gfx* g, float cx, float cy, float rx, float ry)
{
	ellipse(g, cx, cy, rx, ry, 0);
}

/* Runs the other way round, so it cuts a hole into the shape it lies in. */
void gfx_hole(Gfx* g, float cx, float cy, float rx, float ry)
{
	ellipse(g, cx, cy, rx, ry, 1);
}

void gfx_poly(Gfx* g, const float* xy, int count)
{
	int i;

	gfx_move(g, xy[0], xy[1]);
	for (i = 1; i < count; i++) {
		gfx_line(g, xy[i * 2], xy[i * 2 + 1]);
	}
}

/* ---- Strokes ----
 * A stroke is a row of quads and round joints that all turn the same way, so they unite. */

/* `t` runs from 0 at the start of the line to 1 at its end. */
PIXEL_INLINE float pen_radius(float r0, float r1, float r2, float t)
{
	return t < 0.5f ? r0 + (r1 - r0) * t * 2 : r1 + (r2 - r1) * (t * 2 - 1);
}

static void outline(Gfx* g, float w0, float w1, float w2)
{
	Path line = g->path;
	const Point* pt = line.pt;
	Matrix keep = g->m;
	float zoom = gfx_zoom(g);
	int c;
	int i;

	g->path = g->spare;
	g->spare = line;
	g->path.points = 0;
	g->path.contours = 0;
	memset(&g->m, 0, sizeof(g->m));
	g->m.a = 1;
	g->m.d = 1;
	w0 *= zoom / 2;
	w1 *= zoom / 2;
	w2 *= zoom / 2;
	for (c = 0; c < line.contours; c++) {
		int from = line.first[c];
		int to = c + 1 < line.contours ? line.first[c + 1] : line.points;
		float total = 0;
		float done = 0;

		/* Only tapered strokes need the length of the contour. */
		if (w0 != w1 || w0 != w2) {
			for (i = from; i + 1 < to; i++) {
				float dx = pt[i + 1].x - pt[i].x;
				float dy = pt[i + 1].y - pt[i].y;

				total += (float) sqrt(dx * dx + dy * dy);
			}
		}
		if (total <= 0) {
			total = 1;
		}
		for (i = from; i < to; i++) {
			float r = pen_radius(w0, w1, w2, done / total);

			if (r > 0.35f) {
				gfx_ellipse(g, pt[i].x, pt[i].y, r, r);
			}
			if (i + 1 < to) {
				float dx = pt[i + 1].x - pt[i].x;
				float dy = pt[i + 1].y - pt[i].y;
				float len = (float) sqrt(dx * dx + dy * dy);

				if (len > 0) {
					float s = pen_radius(w0, w1, w2, (done + len) / total);

					dx /= len;
					dy /= len;
					gfx_move(g, pt[i].x + dy * r, pt[i].y - dx * r);
					gfx_line(g, pt[i + 1].x + dy * s, pt[i + 1].y - dx * s);
					gfx_line(g, pt[i + 1].x - dy * s, pt[i + 1].y + dx * s);
					gfx_line(g, pt[i].x - dy * r, pt[i].y + dx * r);
				}
				done += len;
			}
		}
	}
	g->m = keep;
}

/* Reject the centerline before building the discs and quadrilaterals
 * of a stroke. Leave a pixel beyond the widest radius for rounding. */
static int outside_band(const Gfx* g, float width)
{
	float margin = width * gfx_zoom(g) * 0.5f + 1;
	float top = (float) g->clip.y0 - margin;
	float bottom = (float) g->clip.y1 + margin;
	int i;

	for (i = 0; i < g->path.points && g->path.pt[i].y < top; i++) {
	}
	if (i == g->path.points) {
		return 1;
	}
	for (i = 0; i < g->path.points; i++) {
		if (g->path.pt[i].y <= bottom) {
			return 0;
		}
	}
	return 1;
}

void gfx_stroke(Gfx* g, float width, u32 color)
{
	gfx_pen(g, width, width, width, color);
}

void gfx_pen(Gfx* g, float width0, float width1, float width2, u32 color)
{
	float widest = width0 > width1 ? width0 : width1;

	widest = widest > width2 ? widest : width2;
	if (outside_band(g, widest)) {
		path_drop(g);
		return;
	}
	outline(g, width0, width1, width2);
	gfx_fill(g, color);
}

void gfx_stroke_mask(Gfx* g, float width, u8* mask, int w, int h)
{
	outline(g, width, width, width);
	gfx_mask(g, mask, w, h);
}
