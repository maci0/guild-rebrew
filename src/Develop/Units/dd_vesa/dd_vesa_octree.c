/* clang-format off */
#include <stdlib.h>
#include <string.h>
/* Colour quantiser: d3_OctreeLevelNodes[level] points to that level's nodes
 * (8^level of them), d3_OctreeHeap is a heap of node references ordered by key,
 * and the palette it builds is d3_OctreePalette[3][0x100] (r, g, b planes). */
typedef struct {
	unsigned int r;
	unsigned int g;
	unsigned int b;
	unsigned int count;
	unsigned int key;
	unsigned char mask;
	unsigned char idx;
	char pad[2];
} COLOR_OCTREE_NODE;
/* SIZE 0x18 */

typedef struct {
	unsigned char lvl;
	char pad;
	unsigned short idx;
} OctRef;
/* SIZE 0x4 */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

extern COLOR_OCTREE_NODE* d3_OctreeLevels[6];
extern OctRef* d3_OctreeHeap;
void d3_SiftDownOctreeHeap();
unsigned int d3_QuantizeImagePixels(unsigned char* input, char* output, int width, int height, int dither);

unsigned short d3_OctreeMortonG[256] = {0};
unsigned char d3_OctreePalette[3][0x100] = {0};
int d3_OctreePaletteCount = 0;
/* 8 bytes no function names in any client; type, number and names are unknown. */
int d3_OctreeUnused1 = 0;
int d3_OctreeUnused2 = 0;
int d3_OctreeSqDist[511] = {0};
unsigned short d3_OctreeMortonB[256] = {0};
unsigned int* d3_OctreeSqDiffTable = 0;
unsigned short d3_OctreeMortonR[256] = {0};
COLOR_OCTREE_NODE* d3_OctreeLevels[6] = {0};
unsigned int d3_OctreeHeapSize = 0;
int d3_OctreeTablesInitialized = 0;
OctRef* d3_OctreeHeap = 0;
void* d3_OctreeAuxBuffer = 0;

/* ADDRESS: GOLDDETL 0x00419970 */
/* ADDRESS: GOLDDE 0x004206d0 */
int dl1quant(void* dst, void* src, int w, int h, int mode, int pitch, int fmt)
{
	if (d3_OctreeTablesInitialized == 0) {
		d3_OctreeTablesInitialized = 1;
		d3_InitOctreeTables();
	}
	if (!d3_AllocOctreeNodes()) {
		d3_FreeOctreeNodes();
		return 0;
	}
	if (!d3_BuildOctreeHistogram(dst, (w * h))) {
		d3_FreeOctreeNodes();
		return 0;
	}
	d3_ReduceOctreeColors(mode);
	d3_AssignOctreePalette(0, 0);
	if (!d3_QuantizeImagePixels(dst, src, w, h, pitch)) {
		d3_FreeOctreeNodes();
		return 0;
	}
	d3_FreeOctreeNodes();
	d3_CopyOctreePalette((char*) fmt);
	return 1;
}

/* ADDRESS: GOLD 0x00420780 */
/* ADDRESS: GOLDTL 0x0041bd80 */
/* ADDRESS: GOLDDETL 0x00419a20 */
/* ADDRESS: GOLDDE 0x00420780 */
void d3_CopyOctreePalette(char* out_palette)
{
	int i;

	for (i = 0; i < 0x100; i++) {
		out_palette[i] = (char) d3_OctreePalette[0][i];
		out_palette[i + 0x100] = (char) d3_OctreePalette[1][i];
		out_palette[i + 0x200] = (char) d3_OctreePalette[2][i];
	}
}

/* ADDRESS: GOLDTL 0x0041bdc0 */
/* ADDRESS: GOLDDETL 0x00419a60 */
/* ADDRESS: GOLDDE 0x004207c0 */
void d3_InitOctreeTables(void)
{
	int i;

	for (i = 0; i < 0x100; i++) {
		d3_OctreeMortonR[i] =
			((((((((i & 0x80) << 2) | (i & 0x40)) << 2) | (i & 0x20)) * 4 | (i & 0x10)) * 2) | ((i >> 1) & 4));
		d3_OctreeMortonG[i] =
			(((i >> 2) & 2) | (((((i & 0x80) << 2) | (i & 0x40)) << 2) | (i & 0x20)) * 4 | (i & 0x10));
		d3_OctreeMortonB[i] =
			(((i >> 3) & 1) | (((((i & 0x80) << 2) | (i & 0x40)) << 2) | (i & 0x20)) * 2 | ((i >> 1) & 8));
	}
	for (i = -0xff; i <= 0xff; i++) {
		(d3_OctreeSqDist + 0xff)[i] = i * i;
	}
	(*(int**) &d3_OctreeSqDiffTable) = d3_OctreeSqDist + 0xff;
}

/* ADDRESS: GOLDDETL 0x00419b10 */
/* ADDRESS: GOLDDE 0x00420870 */
int d3_AllocOctreeNodes(void)
{
	COLOR_OCTREE_NODE** p;

	d3_OctreeLevels[0] = calloc(0x18, 1);
	d3_OctreeLevels[1] = calloc(0x18, 8);
	d3_OctreeLevels[2] = calloc(0x18, 0x40);
	d3_OctreeLevels[3] = calloc(0x18, 0x200);
	d3_OctreeLevels[4] = calloc(0x18, 0x1000);
	d3_OctreeLevels[5] = calloc(0x18, 0x8000);
	for (p = d3_OctreeLevels; (int) p <= (int) &d3_OctreeLevels[5]; p++) {
		if (*p == 0) {
			return 0;
		}
	}
	d3_OctreePaletteCount = 0;
	return 1;
}

/* ADDRESS: GOLDDETL 0x00419ba0 */
/* ADDRESS: GOLDDE 0x00420900 */
void d3_FreeOctreeNodes(void)
{
	if (d3_OctreeLevels[0] != 0) {
		free(d3_OctreeLevels[0]);
	}
	if (d3_OctreeLevels[1] != 0) {
		free(d3_OctreeLevels[1]);
	}
	if (d3_OctreeLevels[2] != 0) {
		free(d3_OctreeLevels[2]);
	}
	if (d3_OctreeLevels[3] != 0) {
		free(d3_OctreeLevels[3]);
	}
	if (d3_OctreeLevels[4] != 0) {
		free(d3_OctreeLevels[4]);
	}
	if (d3_OctreeLevels[5] != 0) {
		free(d3_OctreeLevels[5]);
	}
	if (d3_OctreeHeap != 0) {
		free(d3_OctreeHeap);
	}
	if (d3_OctreeAuxBuffer != 0) {
		free(d3_OctreeAuxBuffer);
	}
}

/* ADDRESS: GOLDTL 0x0041bf90 */
/* ADDRESS: GOLDDETL 0x00419c30 */
/* ADDRESS: GOLDDE 0x00420990 */
int d3_BuildOctreeHistogram(unsigned char* pixels, unsigned int count)
{
	unsigned int left;
	unsigned int key;
	unsigned int c;
	unsigned int i;
	unsigned int idx;
	unsigned int bit;
	unsigned int byte_offset;
	COLOR_OCTREE_NODE** pp;

	d3_OctreeHeap = malloc(0x20004);
	if (!d3_OctreeHeap) {
		return 0;
	}
	for (left = count; left > 0; left--) {
		key = d3_OctreeMortonB[pixels[2]] + d3_OctreeMortonG[pixels[1]] + d3_OctreeMortonR[pixels[0]];
		d3_OctreeLevels[5][key].count++;
		pixels += 3;
	}
	d3_OctreeHeapSize = 0;
	for (i = 0; i < 0x8000; i++) {
		c = d3_OctreeLevels[5][i].count;
		if (c) {
			d3_OctreeHeapSize++;
			d3_OctreeHeap[d3_OctreeHeapSize].lvl = 5;
			d3_OctreeHeap[d3_OctreeHeapSize].idx = i;
			d3_OctreeLevels[5][i].key = c;
			d3_OctreeLevels[5][i].r =
				((((((i >> 2) & 0x1000 | i & 0x800) >> 2 | i & 0x100) >> 2 | i & 0x20) >> 1 | (i & 4) * 2) + 4) * c;
			d3_OctreeLevels[5][i].g =
				(((((i >> 2) & 0x800 | i & 0x400) >> 2 | i & 0x80) >> 2 | (i & 2) << 2 | i & 0x10) + 4) * c;
			d3_OctreeLevels[5][i].b =
				(((((i >> 2) & 0x400 | i & 0x200) >> 2 | i & 0x40) >> 1 | ((i & 1) << 2 | i & 8) * 2) + 4) * c;
			idx = i;
			for (pp = d3_OctreeLevels + 4; (int) pp >= (int) d3_OctreeLevels; pp--) {
				bit = idx & 7;
				idx >>= 3;
				byte_offset = idx * sizeof(COLOR_OCTREE_NODE);
				((COLOR_OCTREE_NODE*) ((char*) *pp + byte_offset))->key += c;
				((COLOR_OCTREE_NODE*) ((char*) *pp + byte_offset))->mask |= (unsigned char) (1 << bit);
			}
		}
	}
	i = d3_OctreeHeapSize;
	if (d3_OctreeHeapSize > 0) {
		do {
			d3_SiftDownOctreeHeap(i);
		} while (--i != 0);
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x00419e30 */
/* ADDRESS: GOLDDE 0x00420b90 */
void d3_SiftDownOctreeHeap(unsigned int half, int unused)
{
	unsigned char lvl;
	unsigned int idx;
	unsigned int key;
	unsigned int j;
	unsigned int i;

	/* the parameter slot holds the midpoint, as in the reference frame */
	i = half;
	half = d3_OctreeHeapSize >> 1;
	lvl = d3_OctreeHeap[i].lvl;
	idx = d3_OctreeHeap[i].idx;
	key = d3_OctreeLevels[lvl][idx].key;
	while (i <= half) {
		j = i * 2;
		if (j < d3_OctreeHeapSize && d3_OctreeLevels[d3_OctreeHeap[j].lvl][d3_OctreeHeap[j].idx].key >
										 d3_OctreeLevels[d3_OctreeHeap[j + 1].lvl][d3_OctreeHeap[j + 1].idx].key) {
			j++;
		}
		if (key <= d3_OctreeLevels[d3_OctreeHeap[j].lvl][d3_OctreeHeap[j].idx].key) {
			break;
		}
		d3_OctreeHeap[i] = d3_OctreeHeap[j];
		i = j;
	}
	d3_OctreeHeap[i].lvl = lvl;
	d3_OctreeHeap[i].idx = idx;
}

/* ADDRESS: GOLDTL 0x0041c290 */
/* ADDRESS: GOLDDETL 0x00419f30 */
/* ADDRESS: GOLDDE 0x00420c90 */
void d3_ReduceOctreeColors(unsigned int limit)
{
	unsigned char lvl;
	unsigned char lvl1;
	unsigned int idx;
	unsigned int i8;

	if (d3_OctreeHeapSize <= limit) {
		return;
	}
	do {
		lvl = d3_OctreeHeap[1].lvl;
		lvl1 = (lvl - 1);
		idx = d3_OctreeHeap[1].idx;
		i8 = idx >> 3;
		if (d3_OctreeLevels[lvl1][i8].count != 0) {
			d3_OctreeHeap[1] = d3_OctreeHeap[d3_OctreeHeapSize];
			d3_OctreeHeapSize--;
		}
		else {
			d3_OctreeHeap[1].lvl = lvl1;
			d3_OctreeHeap[1].idx = (idx >> 3);
		}
		d3_OctreeLevels[lvl1][i8].count += d3_OctreeLevels[lvl][idx].count;
		d3_OctreeLevels[lvl1][i8].r += d3_OctreeLevels[lvl][idx].r;
		d3_OctreeLevels[lvl1][i8].g += d3_OctreeLevels[lvl][idx].g;
		d3_OctreeLevels[lvl1][i8].b += d3_OctreeLevels[lvl][idx].b;
		d3_OctreeLevels[lvl1][i8].mask &= ~(1 << (idx & 7));
		((void (*)()) d3_SiftDownOctreeHeap)(1);
	} while (d3_OctreeHeapSize > limit);
}

/* ADDRESS: GOLDDETL 0x0041a050 */
/* ADDRESS: GOLDDE 0x00420db0 */
void d3_AssignOctreePalette(int node_idx, int level)
{
	int i;
	unsigned int cnt;
	unsigned int gg;
	unsigned int bb;
	COLOR_OCTREE_NODE* node;

	if (d3_OctreeLevels[level][node_idx].mask != 0) {
		for (i = 7; i >= 0; i--) {
			if (d3_OctreeLevels[level][node_idx].mask & (1 << i)) {
				d3_AssignOctreePalette(node_idx * 8 + i, level + 1);
			}
		}
	}
	node = &d3_OctreeLevels[level][node_idx];
	if (node->count != 0) {
		node->idx = d3_OctreePaletteCount;
		cnt = d3_OctreeLevels[level][node_idx].count;
		gg = d3_OctreeLevels[level][node_idx].g;
		bb = d3_OctreeLevels[level][node_idx].b;
		d3_OctreePalette[0][d3_OctreePaletteCount] = ((d3_OctreeLevels[level][node_idx].r + cnt / 2) / cnt);
		d3_OctreePalette[1][d3_OctreePaletteCount] = ((cnt / 2 + gg) / cnt);
		d3_OctreePalette[2][d3_OctreePaletteCount++] = ((cnt / 2 + bb) / cnt);
	}
}

/* ADDRESS: GOLDTL 0x0041c470 */
/* ADDRESS: GOLDDETL 0x0041a110 */
/* ADDRESS: GOLD 0x00420e70 */
/* ADDRESS: GOLDDE 0x00420e70 */
unsigned int d3_QuantizeImagePixels(unsigned char* input, char* output, int width, int height, int dither)
{
	volatile int _t_29;
	unsigned char* clamp;
	unsigned char* clamp_mid;
	short* cache;
	int entries;
	short* a;
	short* b;
	char* error;
	char* error_mid;
	int row;
	int reverse;
	int step;
	short* down;
	short* up;
	int x;
	int r;
	int g;
	int bl;
	int key;
	int two;
	int index;
	int dr;
	int dg;
	int db;

	if (!dither) {
		unsigned char* map;
		unsigned int i;
		unsigned int count;

		count = (unsigned int) width * height;
		map = malloc(32768);
		if (!map) {
			return 0;
		}
		for (i = 0; i < 32768; i++) {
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
	entries = (width + 2) * 3;
	clamp = malloc(768);
	clamp_mid = clamp + 256;
	cache = malloc(65536);
	a = malloc(entries * sizeof(short));
	b = malloc(entries * sizeof(short));
	error = malloc(512);
	error_mid = error + 256;
	if (clamp && cache && a && b && error) {
		for (x = 0; x < entries; x++) {
			a[x] = 0;
		}
		memset(cache, 255, 65536);
		for (x = 0; x < 256; x++) {
			clamp[x] = 0;
			clamp[x + 256] = x;
			clamp[x + 512] = 255;
		}
		for (x = 0; x < 256; x++) {
			error[x] = -20;
			error[256 + x] = 20;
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
				*output = (unsigned char) cache[key];
				index = cache[key];
				dr = error_mid[r - d3_OctreePalette[0][index]];
				dg = error_mid[g - d3_OctreePalette[1][index]];
				db = error_mid[bl - d3_OctreePalette[2][index]];
				two = dr * 2;
				down[-3] = dr;
				dr += two;
				down[3] += dr;
				dr += two;
				down[0] += dr;
				dr += two;
				up[3] += dr;
				two = dg * 2;
				down[-2] = dg;
				dg += two;
				down[4] += dg;
				dg += two;
				down[1] += dg;
				dg += two;
				up[4] += dg;
				two = db * 2;
				down[-1] = db;
				db += two;
				down[5] += db;
				db += two;
				down[2] += db;
				db += two;
				up[5] += db;
				up += 3;
				down -= 3;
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

/* ADDRESS: GOLDDETL 0x0041a6b0 */
/* ADDRESS: GOLDDE 0x00421410 */
int d3_FindNearestPaletteColor(int r, int g, int b)
{
	unsigned int i;
	unsigned int d;
	unsigned int best;
	int bi;

	r = (r & 0xf8) + 4;
	g = (g & 0xf8) + 4;
	b = (b & 0xf8) + 4;
	best = 200000;
	for (i = 0; i < d3_OctreeHeapSize; i++) {
		d = d3_OctreeSqDiffTable[d3_OctreePalette[0][i] - r] + d3_OctreeSqDiffTable[d3_OctreePalette[2][i] - b];
		d += d3_OctreeSqDiffTable[d3_OctreePalette[1][i] - g];
		if (d < best) {
			best = d;
			bi = i;
		}
	}
	return bi;
}
