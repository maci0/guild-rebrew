#include <string.h>

extern int* d3_CachedTerrainMap;
extern int d3_TerrainLayerSurfaceTypes[8];
extern char d3_TerrainSurfaceNames[15][9];

/* GOLD twin of GOLDTL d3sm_GetCellMaterial: the name strings sit at img + 0x1a64
 * instead of 0x7e24. */


int __cdecl d3_GetTerrainSurfaceType(int x, int y, int* img)
{
	int off;
	int k;
	int i;

	off = (img[0] - 1 & y) * img[0] + (img[0] - 1 & x);
	if ((((unsigned char*) img[5])[off] & 0x80) != 0) {
		return 0;
	}
	if (d3_CachedTerrainMap != img) {
		for (k = 0; k < 8; k++) {
			d3_TerrainLayerSurfaceTypes[k] = 1;
			if (((char*) img)[0x1a64 + k * 0x40] != 0) {
				for (i = 0; i < 15; i++) {
					if (strstr(_strupr((char*) img + 0x1a64 + k * 0x40), d3_TerrainSurfaceNames[i]) != 0) {
						d3_TerrainLayerSurfaceTypes[k] = i;
						break;
					}
				}
			}
		}
		d3_CachedTerrainMap = img;
	}
	return d3_TerrainLayerSurfaceTypes[((unsigned char*) img[5])[off]];
}

void __cdecl d3_ResampleTerrainSupermap(unsigned int* srcMap, int* dstMap)
{
	unsigned int dstW, srcW, scale, half, blocks, x, y, i, j, k;
	float invScaleY;
	unsigned char* srcH;
	unsigned char* dstH;
	int* dstTypes;
	unsigned int hist[15];
	unsigned int bestCnt, bestType, sum, sx, sy, s;

	dstW = (unsigned int) dstMap[8];
	srcW = srcMap[0];
	scale = dstW / srcW;
	invScaleY = (float) (1.0 / (double) ((float*) dstMap)[5]);
	srcH = (unsigned char*) srcMap[4];
	dstH = (unsigned char*) dstMap[10];
	dstTypes = (int*) dstMap[9];
	if (scale != 0) {
		for (y = 0; y < srcW; y++) {
			for (x = 0; x < srcW; x++) {
				unsigned char hv = srcH[y * srcW + x];
				dstH[(y * scale) * dstW + x * scale] = (unsigned char) (int) (
				    (((double) hv * (double) ((float*) srcMap)[0x31]
				    + (double) ((float*) srcMap)[0x25])
				    - (double) ((float*) dstMap)[1]) * (double) invScaleY);
				*(int*) ((char*) dstTypes + ((y * scale) * dstW + x * scale) * 0x1c) = d3_GetTerrainSurfaceType((int) x, (int) y, (int*) srcMap);
			}
		}
		while (scale >= 2) {
			blocks = dstW / scale;
			half = scale >> 1;
			for (y = 0; y < blocks; y++) {
				unsigned int y0 = y * scale;
				unsigned int y1 = (y0 + scale) & (dstW - 1);
				for (x = 0; x < blocks; x++) {
					unsigned int x0 = x * scale;
					unsigned int x1 = (x0 + scale) & (dstW - 1);
					unsigned int h00 = dstH[y0 * dstW + x0];
					unsigned int h10 = dstH[y0 * dstW + x1];
					unsigned int h01 = dstH[y1 * dstW + x0];
					unsigned int h11 = dstH[y1 * dstW + x1];
					unsigned int mid = (h00 + h10 + h01 + h11) >> 2;
					int t00 = *(int*) ((char*) dstTypes + (y0 * dstW + x0) * 0x1c);
					dstH[y0 * dstW + x0 + half] = (unsigned char) ((mid + (h00 + h10) * 2) / 5);
					dstH[(y0 + half) * dstW + x0] = (unsigned char) ((mid + (h00 + h01) * 2) / 5);
					dstH[(y0 + half) * dstW + x0 + half] = (unsigned char) mid;
					*(int*) ((char*) dstTypes + (y0 * dstW + x0 + half) * 0x1c) = t00;
					*(int*) ((char*) dstTypes + ((y0 + half) * dstW + x0) * 0x1c) = t00;
					*(int*) ((char*) dstTypes + ((y0 + half) * dstW + x0 + half) * 0x1c) = t00;
				}
			}
			scale = half;
		}
		return;
	}
	s = srcW / dstW;
	for (y = 0; y < dstW; y++) {
		for (x = 0; x < dstW; x++) {
			sum = 0;
			for (sy = y * s; sy < (y + 1) * s; sy++) {
				for (sx = x * s; sx < (x + 1) * s; sx++) {
					unsigned char hv = srcH[sy * srcW + sx];
					sum += (unsigned int) (int) ((((double) hv * (double) ((float*) srcMap)[0x31] + (double) ((float*) srcMap)[0x25]) - (double) ((float*) dstMap)[1]) * (double) invScaleY);
				}
			}
			dstH[y * dstW + x] = (unsigned char) (sum / (s * s));
			memset(hist, 0, sizeof(hist));
			for (sy = y * s; sy < (y + 1) * s; sy++) {
				for (sx = x * s; sx < (x + 1) * s; sx++) {
					int st = d3_GetTerrainSurfaceType((int) sx, (int) sy, (int*) srcMap);
					hist[st]++;
				}
			}
			bestCnt = 0;
			bestType = 0xffffffff;
			for (k = 0; k < 15; k++) {
				if (hist[k] > bestCnt) {
					bestCnt = hist[k];
					bestType = k;
				}
			}
			*(unsigned int*) ((char*) dstTypes + (y * dstW + x) * 0x1c) = (bestType != 0xffffffff) ? bestType : 0;
		}
	}
}

char __cdecl d3_ExpandObjectBounds(void* obj, float* bounds)
{
	int* mesh;
	float* v;
	int i, j;

	mesh = ((int**) obj)[0x73];
	if (mesh != 0 && ((((unsigned char*) obj)[0x212] & 0xc) == 0 || (((unsigned char*) obj)[0x212] & 0x10) != 0)) {
		v = (float*) mesh[0];
		for (i = 0; i < ((int**) obj)[0x73][2]; i++, v += 0x14) {
			for (j = 0; j < 3; j++) {
				bounds[j] = (double) v[j] > (double) bounds[j] ? bounds[j] : v[j];
				bounds[j + 4] = (double) v[j] < (double) bounds[j + 4] ? bounds[j + 4] : v[j];
			}
		}
	}
	return 1;
}

void __cdecl d3_CalculateTriangleNormal(void*, void*, void*, float*);

char __cdecl d3_ProjectObjectToSupermap(void* obj, void* smap)
{
	int* mesh;
	unsigned char flags;
	float invScale[4];
	float* v;
	int i, count;
	double h;
	int* face;
	int v0, v1, v2;
	unsigned char fbyte, cflag;
	float limit, ny;
	unsigned char maxH;
	int* entry;

	mesh = ((int**) obj)[0x73];
	if (mesh != 0) {
		flags = ((unsigned char*) obj)[0x212];
		if (((((unsigned char*) smap)[0x30] & ((flags & 0xc) >> 2)) == 0) || (flags & 0x10)) {
			for (i = 0; i < 3; i++) {
				invScale[i] = (float) (1.0 / (double) ((float*) smap)[4 + i]);
			}
			v = (float*) mesh[0];
			for (i = 0; i < mesh[2]; i++, v += 0x14) {
				v[4] = (float) (((double) v[0] - (double) ((float*) smap)[0]) * (double) invScale[0] + 0.875);
				v[5] = (float) (((double) v[2] - (double) ((float*) smap)[2]) * (double) invScale[2] + 0.875);
				h = ((double) v[1] - (double) ((float*) smap)[1]) * (double) invScale[1];
				if (h >= 1.0 && h > 254.0) {
					h = 254.0;
				} else if (h < 1.0) {
					h = 1.0;
				}
				((unsigned char*) v)[0x42] = (unsigned char) (int) h;
				flags = ((unsigned char*) obj)[0x212];
				((unsigned char*) v)[0x41] = (unsigned char) ((((((unsigned char*) smap)[0x30] & ((flags & 0xc) >> 2)) == 0) | (((flags & 0x20) == 0x20) << 1)) << 1 | ((flags & 0x10) == 0x10));
			}
			count = *(int*) 0xfe73f8 - *(int*) 0xfc2dcc;
			if (mesh[3] < count) {
				count = mesh[3];
			}
			face = (int*) mesh[1];
			limit = (float) ((int*) smap)[8];
			for (; count > 0; count--, face += 10) {
				v0 = face[0];
				v1 = face[1];
				v2 = face[2];
				d3_CalculateTriangleNormal((void*) v0, (void*) v1, (void*) v2, invScale);
				ny = invScale[1];
				if (ny < 0.0f) ny = -ny;
				if ((double) ny < 0.05 && ((((unsigned char*) obj)[0x212] & 0x40) == 0)) {
					fbyte = (unsigned char) (((unsigned char*) face)[0x24] | 0xc0);
				} else {
					cflag = (unsigned char) ((((unsigned char*) face)[0x26] & 4) != 0 ||
						(((double) *(float*) (v2 + 0x14) * (double) *(float*) (v0 + 0x10)
						+ ((double) *(float*) (v1 + 0x10) * (double) *(float*) (v0 + 0x14)
						+ ((double) *(float*) (v1 + 0x14) * (double) *(float*) (v2 + 0x10)
						- (double) *(float*) (v1 + 0x10) * (double) *(float*) (v2 + 0x14)))
						- (double) *(float*) (v1 + 0x14) * (double) *(float*) (v0 + 0x10))
						- (double) *(float*) (v2 + 0x10) * (double) *(float*) (v0 + 0x14) < 0.0));
					fbyte = (unsigned char) ((cflag << 7) ^ (((unsigned char*) face)[0x24] & 0x3f));
				}
				((unsigned char*) face)[0x24] = fbyte;
				if (((signed char) fbyte <= -1 || (signed char) fbyte >= 0) &&
					(((unsigned char*) face)[0x26] & 2) == 0 &&
					*(float*) (v0 + 0x10) >= 0.0f && *(float*) (v0 + 0x10) < limit &&
					*(float*) (v0 + 0x14) >= 0.0f && *(float*) (v0 + 0x14) < limit &&
					*(float*) (v1 + 0x10) >= 0.0f && *(float*) (v1 + 0x10) < limit &&
					*(float*) (v1 + 0x14) >= 0.0f && *(float*) (v1 + 0x14) < limit &&
					*(float*) (v2 + 0x10) >= 0.0f && *(float*) (v2 + 0x10) < limit &&
					*(float*) (v2 + 0x14) >= 0.0f && *(float*) (v2 + 0x14) < limit) {
					entry = *(int**) 0xfc2dc8;
					entry[1] = (int) face;
					(*(int*) 0xfc2dcc)++;
					maxH = *(unsigned char*) (v0 + 0x42);
					if (maxH <= *(unsigned char*) (v1 + 0x42)) maxH = *(unsigned char*) (v1 + 0x42);
					if (maxH <= *(unsigned char*) (v2 + 0x42)) maxH = *(unsigned char*) (v2 + 0x42);
					entry[0] = (int) ((unsigned int) maxH * 0x300);
					*(int**) 0xfc2dc8 = entry + 2;
				}
			}
		}
	}
	return 1;
}
