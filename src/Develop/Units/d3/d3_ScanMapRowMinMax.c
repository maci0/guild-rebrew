/* SIZE 0x14 */
typedef struct {
	int w;
	int pad[3];
	unsigned char* data;
} Map;

int d3_ScanMapRowMinMax(Map* map, int* lo, int* hi, int x0, int x1, int y);
/* ADDRESS: GOLDDETL 0x00411d90 */
/* ADDRESS: GOLDDE 0x00412000 */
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
	int stride; /* 0x00, cells per row */
	char pad_04[0x0c];
	unsigned char* cells; /* 0x10 */
#if defined(REBREW_GOLD)
	char unknown_14[0x7c];
#else
	char pad_14[0x3c];
#endif
	float base_x; /* 0x50 */
	float base_y; /* 0x54 */
	float base_z; /* 0x58 */
	char pad_5c[0x04];
	float cell_x; /* 0x60 */
	char pad_64[0x14];
	float cell_z; /* 0x78 */
	char pad_7c[0x08];
	float height_scale; /* 0x84 */
} GOLDTL_TileMap;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern float flt_1;
#if defined(REBREW_GOLD)
#define flt_1_0 flt_1
#endif

/* ADDRESS: GOLDTL 0x00413870 */
/* ADDRESS: GOLDDETL 0x00411e20 */
/* ADDRESS: GOLD 0x00412090 */
/* ADDRESS: GOLDDE 0x00412090 */
int d3_ComputeTriangleHeightRange(void* obj, void* a, void* b, void* c, void* d, void* e)
{
	GOLDTL_TileMap* map;
	float sx;
	float sy;
	float left;
	float right;
	int ay;
	int cx;
	int cy;
	int y;
	int hit;
	int t;
	float slope_b;
	struct {
		float slope_a;
		float tmp;
		int ax;
		int bx;
		int pad0;
		int pad1;
		int by;
		int pad2;
	} l;
	float dx;
	float dy;

	map = (GOLDTL_TileMap*) obj;
	sx = flt_1_0 / map->cell_x;
	l.ax = (((float*) c)[0] - map->base_x) * sx;
	sy = flt_1_0 / map->cell_z;
	ay = (((float*) c)[2] - map->base_z) * sy;
	l.bx = (((float*) d)[0] - map->base_x) * sx;
	l.by = (((float*) d)[2] - map->base_z) * sy;
	cx = (((float*) e)[0] - map->base_x) * sx;
	cy = (((float*) e)[2] - map->base_z) * sy;

	if (ay > l.by) {
		t = l.ax;
		l.ax = l.bx;
		l.bx = t;
		t = ay;
		ay = l.by;
		l.by = t;
	}
	if (ay > cy) {
		t = l.ax;
		l.ax = cx;
		cx = t;
		t = ay;
		ay = cy;
		cy = t;
	}
	if (l.by > cy) {
		t = l.bx;
		l.bx = cx;
		cx = t;
		t = l.by;
		l.by = cy;
		cy = t;
	}

	if (ay >= map->stride || cy < 0) {
		return 1;
	}
	if (l.ax < 0 && l.bx < 0 && cx < 0) {
		return 1;
	}
	if (l.ax >= map->stride && l.bx >= map->stride && cx >= map->stride) {
		return 1;
	}
	*(int*) &d = 0xff;
	*(int*) &e = 0;
	if (ay == l.by) {
		if (ay == cy) {
			hit = ((l.ax < l.bx ? l.ax : l.bx) < cx ? (l.ax < l.bx ? l.ax : l.bx) : cx);
			left = (float) hit;
			hit = ((l.ax > l.bx ? l.ax : l.bx) > cx ? (l.ax > l.bx ? l.ax : l.bx) : cx);
			right = (float) hit;
			hit = d3_ScanMapRowMinMax((Map*) map, (int*) &d, (int*) &e, left, right, ay);
		}
		else {
			left = (float) l.ax;
			l.tmp = (float) l.bx;
			hit = d3_ScanMapRowMinMax((Map*) map, (int*) &d, (int*) &e, left, l.tmp, ay);
			dx = (float) (cx - l.ax);
			dy = (float) (cy - ay);
			l.slope_a = dx / dy;
			slope_b = ((double) (cx - l.bx) / (double) (cy - l.by));
			left += l.slope_a;
			right = slope_b + l.tmp;
			for (y = ay + 1; y <= cy; y++) {
				hit &= d3_ScanMapRowMinMax((Map*) map, (int*) &d, (int*) &e, left, right, y);
				left += l.slope_a;
				right += slope_b;
			}
		}
	}
	else {
		left = (float) l.ax;
		dx = (float) (cx - l.ax);
		dy = (float) (cy - ay);
		l.slope_a = dx / dy;
		right = (float) l.ax;
		slope_b = ((double) (l.bx - l.ax) / (double) (l.by - ay));
		hit = 1;
		for (y = ay; y <= l.by; y++) {
			hit &= d3_ScanMapRowMinMax((Map*) map, (int*) &d, (int*) &e, left, right, y);
			left += l.slope_a;
			right += slope_b;
		}
		slope_b = ((double) (cx - l.bx) / (double) (cy - l.by));
		right = (float) l.bx - slope_b;
		for (; y <= cy; y++) {
			hit &= d3_ScanMapRowMinMax((Map*) map, (int*) &d, (int*) &e, left, right, y);
			left += l.slope_a;
			right += slope_b;
		}
	}
	if (hit != 0) {
		return hit;
	}
	*(float*) a = (float) (*(int*) &d) * map->height_scale + map->base_y;
	*(float*) b = (float) (*(int*) &e) * map->height_scale + map->base_y;
	return hit;
}
