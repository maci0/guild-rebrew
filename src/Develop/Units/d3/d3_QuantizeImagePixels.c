#include <stdlib.h>
#include <string.h>
#include "octree.h"
#include "Develop/Units/d3/d3_object.h"

extern COLOR_OCTREE_NODE* d3_OctreeLevels[6];
extern unsigned short d3_OctreeMortonG[256];
extern unsigned short d3_OctreeMortonB[256];
extern unsigned short d3_OctreeMortonR[256];


/* ADDRESS: GOLDTL 0x0041c470 */
/* ADDRESS: GOLDDE 0x0041a110 */
unsigned int d3_QuantizeImagePixels(unsigned char* input, char* output, int width, int height, int dither)
{
	unsigned int i;
	unsigned int count;
	unsigned char* map;
	unsigned char* clamp;
	short* cache;
	int entries;
	int size;
	short* a;
	short* b;
	char* error;
	int row;
	int reverse;
	int step;
	short* down;
	short* up;
	int x;
	int r;
	int g;
	int bl;
	unsigned int key;
	int index;
	int dr;
	int dg;
	int db;
	unsigned char* clamp_mid;
	unsigned char* clamp_hi;
	char* error_mid;

	i = 0;
	if (!dither) {
		count = (unsigned int) width * height;
		map = malloc(32768);
		if (!map) {
			return 0;
		}
		for (; i < 32768; i++) {
			if (d3_OctreeLevels[5][i].count) {
				map[i] = d3_FindNearestPaletteColor(
					(unsigned char) ((i >> 7) & 128) | (unsigned char) ((unsigned char) (i & 4) * 2) |
						((unsigned char) (i >> 1) & 16) | ((unsigned char) (i >> 3) & 32) |
						((unsigned char) (i >> 5) & 64),
					(unsigned char) ((i >> 6) & 128) | (unsigned char) ((i >> 4) & 64) |
						(unsigned char) ((i >> 2) & 32) | (unsigned char) ((unsigned char) (i & 2) << 2) |
						((unsigned char) i & 16),
					(unsigned char) (((unsigned char) (i & 1) << 2 | (unsigned char) (i & 8)) * 2) |
						((unsigned char) (i >> 1) & 32) | ((unsigned char) (i >> 3) & 64) |
						((unsigned char) (i >> 5) & 128)
				);
			}
		}
		for (i = 0; i < count; i++, input += 3) {
			output[i] = map[d3_OctreeMortonR[input[0]] + d3_OctreeMortonG[input[1]] + d3_OctreeMortonB[input[2]]];
		}
		free(map);
		return 1;
	}
	reverse = 0;
	size = width * 3 + 6;
	clamp = malloc(768);
	clamp_mid = clamp + 256;
	clamp_hi = clamp_mid + 256;
	cache = malloc(65536);
	a = malloc(size * 2);
	b = malloc(size * 2);
	error = malloc(512);
	error_mid = error + 256;
	if (clamp && cache && a && b && error) {
		if (width * 3 + 6 > 0) {
			for (x = 0; x < width * 3 + 6; x++) {
				a[x] = 0;
			}
		}
		memset(cache, 255, 65536);
		for (x = 0; x < 256; x++) {
			clamp_mid[x] = x;
			clamp[x] = 0;
			clamp_hi[x] = 255;
		}
		for (x = 0; x < 256; x++) {
			error[x] = -20;
			error_mid[x] = 20;
		}
		for (x = -20; x <= 20; x++) {
			error[256 + x] = x;
		}
		for (row = 0; row < height; row++) {
			if (reverse) {
				step = -1;
				input += width * 3 - 3;
				output += width - 1;
				up = b + 3;
				down = a + width * 3;
			}
			else {
				step = 1;
				up = a + 3;
				down = b + width * 3;
			}
			down[2] = 0;
			down[1] = 0;
			down[0] = 0;
			for (x = width; x > 0; x--) {
				r = clamp_mid[input[0] + ((up[0] + 8) >> 4)];
				g = clamp_mid[input[1] + ((up[1] + 8) >> 4)];
				bl = clamp_mid[input[2] + ((up[2] + 8) >> 4)];
				key = (((r & 248) << 5) | (g & 248)) << 2 | (bl >> 3);
				if (cache[key] < 0) {
					cache[key] = d3_FindNearestPaletteColor(r, g, bl);
				}
				up += 3;
				down -= 3;
				*output = *(unsigned char*) &cache[key];
				index = cache[key];
				r -= d3_OctreePalette[0][index];
				dr = error_mid[r];
				g -= d3_OctreePalette[1][index];
				dg = error_mid[g];
				bl -= d3_OctreePalette[2][index];
				db = error_mid[bl];
				entries = dr + dr;
				down[0] = dr;
				dr += entries;
				down[6] += (short) dr;
				dr += entries;
				down[3] += (short) dr;
				entries += dr;
				up[0] += (short) entries;
				entries = dg + dg;
				down[1] = dg;
				dg += entries;
				down[7] += (short) dg;
				dg += entries;
				down[4] += (short) dg;
				entries += dg;
				up[1] += (short) entries;
				entries = db + db;
				down[2] = db;
				db += entries;
				down[8] += (short) db;
				db += entries;
				down[5] += (short) db;
				entries += db;
				up[2] += (short) entries;
				input += step * 3;
				output += step;
			}
			if (row % 2 == 1) {
				input += (width + 1) * 3;
				output += width + 1;
			}
			reverse = !reverse;
		}
		free(clamp);
		free(cache);
		free(a);
		free(b);
		free(error);
		return 1;
	}
	if (clamp) {
		free(clamp);
	}
	if (cache) {
		free(cache);
	}
	if (a) {
		free(a);
	}
	if (b) {
		free(b);
	}
	if (error) {
		free(error);
	}
	return 0;
}
