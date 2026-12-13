


/* SIZE 0x14 */
typedef struct {
	int w;
	int pad[3];
	unsigned char* data;
} Map;

/* ADDRESS: GOLDDE 0x00411d90 */
int d3_ScanMapRowMinMax(Map* map, int* lo, int* hi, int x0, int x1, int y)
{
	int tmp;
	int i;
	unsigned char* p;

	if (y < 0 || y >= map->w) {
		return 1;
	}
	if (x1 < x0) {
		tmp = x0;
		x0 = x1;
		x1 = tmp;
	}
	if (x0 >= map->w || x1 < 0) {
		return 1;
	}
	x0 = x0 < 0 ? 0 : x0;
	if (x1 >= map->w - 1) {
		x1 = map->w - 1;
	}
	p = map->data + map->w * y + x0;
	for (i = x0; i <= x1; i++) {
		*lo = *lo < *p ? *lo : *p;
		*hi = *hi > *p ? *hi : *p;
		p++;
	}
	return 0;
}

/* Terrain height probe: converts three map points to cell coordinates,
 * sorts them by row, then walks every scanline between them through
 * d3_ScanMapRowMinMax while keeping the lowest and highest terrain height.  Each
 * early guard bails out with 1; on success the two float outputs carry the
 * height range scaled back through the tile map. */

typedef struct GOLDTL_TileMap {
	int stride;                 /* 0x00, cells per row */
	char pad_04[0x0c];
	unsigned char* cells;       /* 0x10 */
#if defined(REBREW_GOLD)
	char unknown_14[0x7c];
#else
	char pad_14[0x3c];
#endif
	float base_x;               /* 0x50 */
	float base_y;               /* 0x54 */
	float base_z;               /* 0x58 */
	char pad_5c[0x04];
	float cell_x;               /* 0x60 */
	char pad_64[0x14];
	float cell_z;               /* 0x78 */
	char pad_7c[0x08];
	float height_scale;         /* 0x84 */
} GOLDTL_TileMap;

#include "Develop/DieGildeAddOn/game/game_data.h"
extern float flt_1;
#if defined(REBREW_GOLD)
#define flt_1_0 flt_1
#endif


/* ADDRESS: GOLDTL 0x00413870 */
/* ADDRESS: GOLDDE 0x00411e20 */
/* ADDRESS: GOLD 0x00412090 */
int d3_ComputeTriangleHeightRange(void* obj, void* a, void* b, void* c, void* d,
	void* e)
{
	GOLDTL_TileMap* map;
	float* hi_out;
	float* lo_out;
	float* p1;
	float* p2;
	float* p3;
	float sx;
	float sy;
	float slope_a;
	float slope_b;
	float left;
	float right;
	int ax;
	int ay;
	int bx;
	int by;
	int cx;
	int cy;
	int y;
	int hit;
	int t;

	map = obj;
	lo_out = a;
	hi_out = b;
	p1 = c;
	p2 = d;
	p3 = e;

	sx = flt_1_0 / map->cell_x;
	ax = ((p1[0] - map->base_x) * sx);
	sy = flt_1_0 / map->cell_z;
	ay = ((p1[2] - map->base_z) * sy);
	bx = ((p2[0] - map->base_x) * sx);
	by = ((p2[2] - map->base_z) * sy);
	cx = ((p3[0] - map->base_x) * sx);
	cy = ((p3[2] - map->base_z) * sy);

	/* order the three points by row, carrying their column along */
	if (ay > by) {
		t = ax;
		ax = bx;
		bx = t;
		t = ay;
		ay = by;
		by = t;
	}
	if (ay > cy) {
		t = ax;
		ax = cx;
		cx = t;
		t = ay;
		ay = cy;
		cy = t;
	}
	if (by > cy) {
		t = bx;
		bx = cx;
		cx = t;
		t = by;
		by = cy;
		cy = t;
	}

	if (ay >= map->stride || cy < 0) {
		return 1;
	}
	if (ax < 0 && bx < 0 && cx < 0) {
		return 1;
	}
	if (ax >= map->stride && bx >= map->stride && cx >= map->stride) {
		return 1;
	}
	d = (void*) 0xff;
	e = 0;
	if (ay == by) {
		if (ay == cy) {
			/* one row: a single span from the leftmost to the rightmost x */
			left = ((ax < bx ? ax : bx) < cx ? (ax < bx ? ax : bx) : cx);
			right = ((ax > bx ? ax : bx) > cx ? (ax > bx ? ax : bx) : cx);
			hit = d3_ScanMapRowMinMax((Map*) map, (int*) &d, (int*) &e, left, right, ay);
		} else {
			/* flat top: advance each edge toward the bottom vertex */
			left = ax;
			right = bx;
			hit = d3_ScanMapRowMinMax((Map*) map, (int*) &d, (int*) &e, left, right, ay);
			slope_a = ((double) (cx - ax) / (double) (cy - ay));
			left += slope_a;
			slope_b = ((double) (cx - bx) / (double) (cy - by));
			right += slope_b;
			for (y = ay + 1; y <= cy; y++) {
				hit &= d3_ScanMapRowMinMax((Map*) map, (int*) &d, (int*) &e, left, right, y);
				left += slope_a;
				right += slope_b;
			}
		}
	} else {
		/* general triangle: the top row collapses to the apex */
		left = ax;
		slope_a = ((double) (cx - ax) / (double) (cy - ay));
		right = left;
		slope_b = ((double) (bx - ax) / (double) (by - ay));
		hit = 1;
		for (y = ay; y <= by; y++) {
			hit &= d3_ScanMapRowMinMax((Map*) map, (int*) &d, (int*) &e, left, right, y);
			left += slope_a;
			right += slope_b;
		}
		slope_b = ((double) (cx - bx) / (double) (cy - by));
		right = (float) bx - slope_b;
		for (; y <= cy; y++) {
			hit &= d3_ScanMapRowMinMax((Map*) map, (int*) &d, (int*) &e, left, right, y);
			left += slope_a;
			right += slope_b;
		}
	}
	if (hit != 0) {
		return hit;
	}
	*lo_out = (float) (int) d * map->height_scale + map->base_y;
	*hi_out = (float) (int) e * map->height_scale + map->base_y;
	return hit;
}
