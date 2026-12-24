#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/Units/d3/d3_floor_water.h"
/* ADDRESS: GOLD 0x00441270 */
/* ADDRESS: GOLDTL 0x0043c140 */
/* ADDRESS: GOLDDETL 0x00434e00 */
/* ADDRESS: GOLDDE 0x00441270 */
char d3_IsFloorBlockUniform(int* img, int x, int y, int n)
{
	unsigned char c = 0xff;
	int i;
	int j;
	int off;

	for (j = y; j <= y + n; j++) {
		for (i = x; i <= x + n; i++) {
			off = (img[3] & j) * img[0] + (img[3] & i);
			if (c == 0xff) {
				c = ((unsigned char*) img[5])[off];
			}
			else if (c != ((unsigned char*) img[5])[off]) {
				return 0;
			}
		}
	}
	return 1;
}

/* Mip-map preparation for one terrain image: writes the diagonal-split and
 * edge bits of level 0 and the two reduced levels, then the per-tile min/max
 * heights, and lets the texture code rebuild the surfaces. */

#include "Develop/Units/d3/d3_object.h"

#include <stdlib.h>

void d3_RebuildFloorMeshes(char*);

/* The start of the floor record, the same in Gold and T&L. */
typedef struct {
	int size; /* 0x00: squares per side */
	int span; /* 0x04: squares per side of a tile */
	unsigned char pad08[4];
	int mask;                 /* 0x0c: size - 1 */
	unsigned char* heights;   /* 0x10 */
	unsigned char* textures;  /* 0x14 */
	unsigned char* water;     /* 0x18: water heights, or 0 */
	void* light;              /* 0x1c */
	void* offsets;            /* 0x20 */
	unsigned char* divide[3]; /* 0x24: one map per detail level */
} D3_FLOOR_HEAD;
#define HEAD(floor) ((D3_FLOOR_HEAD*) (floor))

/* Height bounds inside a tile record. Native 441553/44161c: Gold tiles have 0x64 bytes, T&L tiles 0x1f4. */
#if defined(REBREW_GOLD)
#define TILE_BOUNDS_AT 0x13c
#define TILE_SIZE 0x64
#else
#define TILE_BOUNDS_AT 0x28c
#define TILE_SIZE 0x1f4
#endif
typedef struct {
	unsigned char lowest;
	unsigned char highest;
	unsigned char pad02;
	unsigned char previous_step; /* name from the Gold chunk, role in T&L unconfirmed */
	unsigned char rest[TILE_SIZE - 4];
} D3_TILE_BOUNDS;
#define BOUNDS(floor) ((D3_TILE_BOUNDS(*)[8])((char*) (floor) + TILE_BOUNDS_AT))

/* ADDRESS: GOLDTL 0x0043c2c0 */
/* ADDRESS: GOLDDETL 0x00434e90 */
/* ADDRESS: GOLD 0x00441300 */
/* ADDRESS: GOLDDE 0x00441300 */
void d3_BuildFloorGeometry(int* floor)
{
	unsigned char steps[3];
	int mask, size;
	int x, y, i;
	int k; /* detail level, then row of a tile */
	int tile_x, tile_y;
	unsigned char lowest, highest;

	steps[0] = 1;
	steps[1] = 2;
	steps[2] = 4;
	mask = HEAD(floor)->mask;
	size = HEAD(floor)->size;
	for (y = 0; y < size; y++) {
		for (x = 0; x < size; x++) {
			int next_row = ((y + 1) & mask) * size;

			HEAD(floor)->divide[0][y * size + x] =
				((abs(HEAD(floor)->heights[y * size + x] - HEAD(floor)->heights[next_row + ((x + 1) & mask)]) <=
				  abs(HEAD(floor)->heights[y * size + ((x + 1) & mask)] - HEAD(floor)->heights[next_row + x])) *
					 2 |
				 d3_IsFloorBlockUniform(floor, x, y, 1)) *
				0x40;
		}
	}
	for (k = 1; k < 3; k++) {
		int step = steps[k];

		size = HEAD(floor)->size / step;
		for (y = 0; y < size; y++) {
			for (x = 0; x < size; x++) {
				HEAD(floor)->divide[k][y * size + x] =
					((abs(HEAD(floor)->heights[(HEAD(floor)->size * y + x) * step] -
						  HEAD(floor)
							  ->heights[((y * step + step) & mask) * HEAD(floor)->size + ((x * step + step) & mask)]) <=
					  abs(HEAD(floor)->heights[HEAD(floor)->size * step * y + ((x * step + step) & mask)] -
						  HEAD(floor)->heights[((y * step + step) & mask) * HEAD(floor)->size + x * step])) *
						 2 |
					 d3_IsFloorBlockUniform(floor, x * step, y * step, step)) *
					0x40;
			}
		}
	}
	PrepareFloorWater((void*) floor);
	for (y = 0; y < 8; y++) {
		for (x = 0; x < 8; x++) {
			highest = 0;
			tile_x = x * HEAD(floor)->span;
			lowest = 0xff;
			tile_y = y * HEAD(floor)->span;
			for (k = 0; k <= HEAD(floor)->span; k++) {
				for (i = 0; i <= HEAD(floor)->span; i++) {
					int at = ((tile_x + i) & mask) + ((tile_y + k) & mask) * HEAD(floor)->size;

					highest = max(highest, HEAD(floor)->heights[at]);
					lowest = min(lowest, HEAD(floor)->heights[at]);
					if (HEAD(floor)->water) {
						int water_at = ((tile_x + i) & mask) + ((tile_y + k) & mask) * HEAD(floor)->size;

						if (HEAD(floor)->water[water_at] > 0) {
							highest = max(highest, HEAD(floor)->water[water_at]);
							lowest = min(lowest, HEAD(floor)->water[water_at]);
						}
					}
				}
			}
			BOUNDS(floor)[y][x].highest = highest;
			BOUNDS(floor)[y][x].lowest = lowest;
			BOUNDS(floor)[y][x].previous_step = 0xff;
		}
	}
#if !defined(REBREW_GOLD)
	((D3_FLOOR_TL*) floor)->textureJitter = 0.05f;
	((D3_FLOOR_TL*) floor)->textureStep = 0.25f;
	d3_BuildTerrainTileMeshes((D3_FLOOR_TL*) floor);
	d3_RebuildFloorMeshes((char*) floor);
	((D3_FLOOR_TL*) floor)->renderFlags |= 1;
#else
	/* Native 44163e..441648 returns after marking the Gold floor dirty. */
	((D3_FLOOR_GOLD*) floor)->renderFlags.u8 |= 1;
#endif
}
