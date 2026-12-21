#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_floor_tl.h"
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

typedef struct Tile Tile;
void d3_BuildTerrainTileMeshes(Tile*);
void d3_RebuildFloorMeshes(char*);

/* ADDRESS: GOLDTL 0x0043c2c0 */
/* ADDRESS: GOLDDETL 0x00434e90 */
/* ADDRESS: GOLD 0x00441300 */
/* ADDRESS: GOLDDE 0x00441300 */
void d3_BuildFloorGeometry(int* floor)
{
	unsigned char div[3];
	int mask;
	int w;
	int n;
	int s;
	int lv;
	int x;
	int y;
	int x1;
	int y1;
	int i;
	int j;
	int ty;
	int row;
	unsigned char* h;
	unsigned char mn;
	unsigned char mx;
	unsigned char c;
	unsigned char* rec;

	div[0] = 1;
	div[1] = 2;
	div[2] = 4;
	mask = floor[3];
	w = floor[0];
	for (y = 0; y < w; y++) {
		y1 = y + 1;
		{
			y1 &= mask;
			y1 *= w;
		}
		row = y * w;
		for (x = 0; x < w; x++) {
			h = (unsigned char*) floor[4];
			x1 = (x + 1) & mask;
			((unsigned char*) floor[9])[row + x] = ((abs(h[y1 + x1] - h[row + x]) <= abs(h[y1 + x] - h[row + x1])) * 2 |
													d3_IsFloorBlockUniform(floor, x, y, 1)) *
												   0x40;
			row += w;
			y1 -= w;
			row -= w;
			y1 += w;
		}
	}
	for (lv = 1; lv < 3; lv++) {
		s = div[lv];
		n = floor[0] / s;
		for (y = 0; y < n; y++) {
			y1 = (y * s + s) & mask;
			y1 *= floor[0];
			for (x = 0; x < n; x++) {
				x1 = (x * s + s) & mask;
				h = (unsigned char*) floor[4];
				((unsigned char*) floor[10 + lv - 1])[y * n + x] =
					((abs(h[y1 + x1] - h[(floor[0] * y + x) * s]) <= abs(h[y1 + x * s] - h[floor[0] * s * y + x1])) *
						 2 |
					 d3_IsFloorBlockUniform(floor, x * s, y * s, s)) *
					0x40;
			}
		}
	}
	PrepareFloorWater((char*) floor);
#if defined(REBREW_GOLD)
	/* Native 441553/44161c: Gold stores its bounds in 0x64-byte tiles. */
	rec = (unsigned char*) floor + 0x13c;
#else
	rec = (unsigned char*) floor + 0x28c;
#endif
	for (ty = 0; ty < 8; ty++) {
		for (x = 0; x < 8; x++) {
			mx = 0;
			mn = 0xff;
			x1 = floor[1] * x;
			y1 = floor[1] * ty;
			for (j = 0; j <= floor[1]; j++) {
				row = ((y1 + j) & mask) * floor[0];
				for (i = 0; i <= floor[1]; i++) {
					c = ((unsigned char*) floor[4])[((x1 + i) & mask) + row];
					if (mx <= c) {
						mx = c;
					}
					if (mn >= c) {
						mn = c;
					}
					if (floor[6] != 0) {
						c = ((unsigned char*) floor[6])[((x1 + i) & mask) + row];
						if (c > 0) {
							if (mx <= c) {
								mx = c;
							}
							if (mn >= c) {
								mn = c;
							}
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
	d3_BuildTerrainTileMeshes((Tile*) floor);
	d3_RebuildFloorMeshes((char*) floor);
	((D3_FLOOR_TL*) floor)->renderFlags |= 1;
#else
	/* Native 44163e..441648 returns after marking the Gold floor dirty. */
	((D3_FLOOR_GOLD*) floor)->renderFlags.u8 |= 1;
#endif
}
