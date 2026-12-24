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

/* ADDRESS: GOLDTL 0x0043c2c0 */
/* ADDRESS: GOLDDETL 0x00434e90 */
/* ADDRESS: GOLD 0x00441300 */
/* ADDRESS: GOLDDE 0x00441300 */
void d3_BuildFloorGeometry(int* floor)
{
	unsigned char div[3];
	int mask, x, y, i, level;
	unsigned char* rec;
	int x1, y1, row, size, off;
	unsigned char mn, mx, c;

	div[0] = 1;
	div[1] = 2;
	div[2] = 4;
	mask = floor[3];
	{
		int r;
		int yn;
		int xn;
		unsigned char* h;

		size = floor[0];
		for (y = 0; y < size; y++) {
			r = y * size;
			for (x = 0; x < size; x++) {
				yn = ((y + 1) & mask) * size;
				h = (unsigned char*) floor[4];
				xn = (x + 1) & mask;
				((unsigned char*) floor[9])[y * size + x] =
					((abs(h[r + x] - h[yn + xn]) <=
					  abs(((unsigned char*) floor[4])[y * size + xn] - ((unsigned char*) floor[4])[yn + x])) *
						 2 |
					 d3_IsFloorBlockUniform(floor, x, y, 1)) *
					0x40;
			}
		}
	}
	for (level = 1; level < 3; level++) {
		int step = div[level];

		size = floor[0] / step;
		for (y = 0; y < size; y++) {
			for (x = 0; x < size; x++) {
				((unsigned char*) floor[9 + level])[y * size + x] =
					((abs(((unsigned char*) floor[4])[(floor[0] * y + x) * step] -
						  ((unsigned char*)
							   floor[4])[((y * step + step) & mask) * floor[0] + ((x * step + step) & mask)]) <=
					  abs(((unsigned char*) floor[4])[floor[0] * step * y + ((x * step + step) & mask)] -
						  ((unsigned char*) floor[4])[((y * step + step) & mask) * floor[0] + x * step])) *
						 2 |
					 d3_IsFloorBlockUniform(floor, x * step, y * step, step)) *
					0x40;
			}
		}
	}
	PrepareFloorWater((void*) floor);
#if defined(REBREW_GOLD)
	/* Native 441553/44161c: Gold stores its bounds in 0x64-byte tiles. */
	rec = (unsigned char*) floor + 0x13c;
#else
	rec = (unsigned char*) floor + 0x28c;
#endif
	for (y = 0; y < 8; y++) {
		for (x = 0; x < 8; x++) {
			mx = 0;
			mn = 0xff;
			y1 = floor[1] * y;
			x1 = floor[1] * x;
			for (level = 0; level <= floor[1]; level++) {
				row = ((y1 + level) & mask) * floor[0];
				for (i = 0; i <= floor[1]; i++) {
					off = ((x1 + i) & mask) + row;
					c = ((unsigned char*) floor[4])[off];
					mx = mx > c ? mx : c;
					mn = mn < c ? mn : c;
					if (floor[6] != 0) {
						c = ((unsigned char*) floor[6])[off];
						if (c > 0) {
							mx = mx > c ? mx : c;
							mn = mn < c ? mn : c;
						}
					}
				}
			}
			rec[1] = mx;
			rec[0] = mn;
			rec[3] = 0xff;
#if defined(REBREW_GOLD)
			rec += 0x64;
#else
			rec += 0x1f4;
#endif
		}
	}
#if !defined(REBREW_GOLD)
	*(float*) ((char*) floor + 0x802c) = 0.05f;
	*(float*) ((char*) floor + 0x8030) = 0.25f;
	d3_BuildTerrainTileMeshes((D3_FLOOR_TL*) floor);
	d3_RebuildFloorMeshes((char*) floor);
	((D3_FLOOR_TL*) floor)->renderFlags |= 1;
#else
	/* Native 44163e..441648 returns after marking the Gold floor dirty. */
	((D3_FLOOR_GOLD*) floor)->renderFlags.u8 |= 1;
#endif
}
