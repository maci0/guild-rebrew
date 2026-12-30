/* The coverage of a path.
 * Every edge adds its signed area to the cells it crosses. The running sum of a row is the coverage: exact areas, no
 * samples. Shapes of the same direction unite, shapes of the other direction cut holes. */
#include "raster.h"

#include <stdlib.h>
#include <string.h>

/* Farther out, the coordinates would not fit into an int. */
#define FAR_AWAY 1e6f

static void cell_add(float* row, int w, int x, float v)
{
	if (x < w) {
		row[x < 0 ? 0 : x] += v;
	}
}

/* Raster coordinates fit in an int. Avoid the compiler's 64-bit conversion
 * call per endpoint but preserve its double precision near pixel borders. */
static int pixel_index(double v)
{
	return _mm_cvttsd_si32(_mm_load_sd(&v));
}

static void vertical_edge(float* acc, int w, int h, float x, float py, float qy, float dir)
{
	int column;
	int last;
	int y;
	float share;

	if (x >= (float) w) {
		return;
	}
	column = x > 0 ? pixel_index(x) : 0;
	share = x > 0 ? x - (float) column : 0;
	py = py < 0 ? 0 : py;
	last = qy >= (float) h ? h - 1 : pixel_index(qy);
	for (y = pixel_index(py); y <= last; y++) {
		float bottom = (float) (y + 1) < qy ? (float) (y + 1) : qy;
		float d = (bottom - py) * dir;
		float* at = acc + y * w + column;

		if (bottom > py) {
			*at += d - d * share;
			if (column + 1 < w) {
				at[1] += d * share;
			}
		}
		py = bottom;
	}
}

/* The part of an edge inside one row, from a to b on the x axis. `d` is its height, with the sign of its direction. */
PIXEL_INLINE void edge_row(float* row, int w, float a, float b, float d)
{
	int first;

	if (a >= (float) w) {
		return;
	}
	if (b <= 0) {
		row[0] += d;
		return;
	}
	first = pixel_index(a);
	first -= first > a;
	if (b <= (float) (first + 1)) {
		float mid = 0.5f * (a + b) - (float) first;

		/* The segment meets the clip in this one column.
		 * Only its trailing weight can fall outside. */
		row[first] += d - d * mid;
		if (first + 1 < w) {
			row[first + 1] += d * mid;
		}
	}
	else {
		int end = pixel_index(b);
		int past = end + (end < b);
		float s = 1 / (b - a);
		float f0 = a - (float) first;
		float a0 = 0.5f * s * (1 - f0) * (1 - f0);
		float f1 = b - (float) past + 1;
		float am = 0.5f * s * f1 * f1;

		cell_add(row, w, first, d * a0);
		if (past == first + 2) {
			cell_add(row, w, first + 1, d * (1 - a0 - am));
		}
		else {
			float a1 = s * (1.5f - f0);
			float a2 = a1 + (float) (past - first - 3) * s;
			int i;

			cell_add(row, w, first + 1, d * (a1 - a0));
			for (i = first + 2; i < past - 1 && i < w; i++) {
				cell_add(row, w, i, d * s);
			}
			cell_add(row, w, past - 1, d * (1 - a2 - am));
		}
		cell_add(row, w, past, d * am);
	}
}

static void edge(float* acc, int w, int h, float px, float py, float qx, float qy)
{
	float dir = 1;
	float slope;
	float x;
	int y;
	int last;

	if (py == qy) {
		return;
	}
	if (py > qy) {
		float t = px;

		px = qx;
		qx = t;
		t = py;
		py = qy;
		qy = t;
		dir = -1;
	}
	if (qy <= 0 || py >= (float) h) {
		return;
	}
	/* A vertical edge uses the same columns and weights on every row. */
	if (px == qx) {
		vertical_edge(acc, w, h, px, py, qy, dir);
		return;
	}
	slope = (qx - px) / (qy - py);
	x = px;
	if (py < 0) {
		x -= py * slope;
		py = 0;
	}
	last = qy >= (float) h ? h - 1 : pixel_index(qy);
	for (y = pixel_index(py); y <= last; y++) {
		float* row = acc + y * w;
		float bottom = (float) (y + 1) < qy ? (float) (y + 1) : qy;
		float dy = bottom - py;
		float next = x + slope * dy;
		float d = dy * dir;
		float a = x < next ? x : next;
		float b = x < next ? next : x;

		if (dy > 0) {
			edge_row(row, w, a, b, d);
		}
		x = next;
		py = bottom;
	}
}

typedef struct {
	float x0;
	float y0;
	float x1;
	float y1;
} Extent;

static Extent path_extent(const Gfx* g)
{
	__m128 lo = _mm_set1_ps(1e9f);
	__m128 hi = _mm_set1_ps(-1e9f);
	float low[4];
	float high[4];
	Extent e;
	int i;

	for (i = 0; i + 1 < g->path.points; i += 2) {
		__m128 pair = _mm_loadu_ps(&g->path.pt[i].x);

		lo = _mm_min_ps(pair, lo);
		hi = _mm_max_ps(pair, hi);
	}
	_mm_storeu_ps(low, _mm_min_ps(lo, _mm_movehl_ps(lo, lo)));
	_mm_storeu_ps(high, _mm_max_ps(hi, _mm_movehl_ps(hi, hi)));
	e.x0 = low[0];
	e.y0 = low[1];
	e.x1 = high[0];
	e.y1 = high[1];
	if (i < g->path.points) {
		Point last = g->path.pt[i];

		e.x0 = last.x < e.x0 ? last.x : e.x0;
		e.y0 = last.y < e.y0 ? last.y : e.y0;
		e.x1 = last.x > e.x1 ? last.x : e.x1;
		e.y1 = last.y > e.y1 ? last.y : e.y1;
	}
	return e;
}

int cover(Gfx* g, Box* b)
{
	Extent extent;
	Box path;
	int i;
	int c;
	int w;
	int h;
	int top = b->y0;

	if (g->path.points < 3) {
		return 0;
	}
	extent = path_extent(g);
	if (extent.x1 < (float) b->x0 || extent.y1 < (float) b->y0 || extent.x0 > (float) b->x1 ||
		extent.y0 > (float) b->y1) {
		return 0;
	}
	path = box_make(
		below(clampf(extent.x0, -FAR_AWAY, FAR_AWAY)),
		below(clampf(extent.y0, -FAR_AWAY, FAR_AWAY)),
		below(clampf(extent.x1, -FAR_AWAY, FAR_AWAY)) + 1,
		below(clampf(extent.y1, -FAR_AWAY, FAR_AWAY)) + 1
	);
	/* Preserve the running coverage sum across adjacent tiles. The right
	 * tile starts with the same path coordinates and skips only the writes. */
	if (g->prefix && b->x0 == g->clip.x0) {
		b->x0 -= g->prefix;
	}
	/* Restart a sloped edge at the original row to preserve rounding. */
	if (g->rows_above && top == g->clip.y0) {
		b->y0 -= g->rows_above;
	}
	*b = box_cut(*b, path);
	if (box_empty(b)) {
		return 0;
	}
	w = b->x1 - b->x0;
	h = b->y1 - b->y0;
	if (w * h > g->cell_cap) {
		free(g->cells);
		g->cell_cap = w * h + 4096;
		g->cells = (float*) gfx_alloc((unsigned int) g->cell_cap * sizeof(float));
	}
	memset(g->cells, 0, (size_t) (w * h) * sizeof(float));
	for (c = 0; c < g->path.contours; c++) {
		int from = g->path.first[c];
		int to = c + 1 < g->path.contours ? g->path.first[c + 1] : g->path.points;

		for (i = from; i < to; i++) {
			const Point* p = g->path.pt + i;
			const Point* q = g->path.pt + (i + 1 < to ? i + 1 : from);

			edge(
				g->cells,
				w,
				h,
				p->x - (float) b->x0,
				p->y - (float) b->y0,
				q->x - (float) b->x0,
				q->y - (float) b->y0
			);
		}
	}
	if (b->y0 < top) {
		if (b->y1 <= top) {
			return 0;
		}
		memmove(g->cells, g->cells + (top - b->y0) * w, (size_t) (b->y1 - top) * w * sizeof(float));
		b->y0 = top;
	}
	return 1;
}

void path_drop(Gfx* g)
{
	g->path.points = 0;
	g->path.contours = 0;
}
