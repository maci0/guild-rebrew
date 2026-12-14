#include <string.h>

extern int* d3_CachedTerrainMap;
extern int d3_TerrainLayerSurfaceTypes[8];
extern char d3_TerrainSurfaceNames[15][9];

/* GOLD twin of GOLDTL d3sm_GetCellMaterial: the name strings sit at img + 0x1a64
 * instead of 0x7e24. */


int d3_GetTerrainSurfaceType(int x, int y, int* img)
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

void d3_ResampleTerrainSupermap(unsigned int* srcMap, int* dstMap)
{
	unsigned int dstW, srcW, scale, half, blocks, x, y, k;
	float invScaleY;
	unsigned char* srcH;
	unsigned char* dstH;
	int* dstTypes;
	unsigned int hist[15];
	unsigned int histBytes;
	unsigned int bestCnt, sum, sx, sy, s;
	int bestType;

	dstW = dstMap[8];
	srcW = srcMap[0];
	scale = dstW / srcW;
	invScaleY = 1.0f / ((float*) dstMap)[5];
	srcH = (unsigned char*) srcMap[4];
	dstH = (unsigned char*) dstMap[10];
	dstTypes = (int*) dstMap[9];
	histBytes = (dstW * 8 - dstW) * 4;
	if (scale == 0) {
		s = srcW / dstW;
		if (dstW > 0) {
			for (y = 0; y < dstW; y++) {
				for (x = 0; x < dstW; x++) {
					sum = 0;
					for (sy = y * s; sy < (y + 1) * s; sy++) {
						for (sx = x * s; sx < (x + 1) * s; sx++) {
							unsigned char hv = ((unsigned char*) srcMap[4])[sy * srcW + sx];
							sum += (unsigned int) (int) (((double) hv * (double) ((float*) srcMap)[0x31] +
														  (double) ((float*) srcMap)[0x25] -
														  (double) ((float*) dstMap)[1]) *
														 (double) invScaleY);
						}
					}
					((unsigned char*) dstMap[10])[y * dstW + x] = (sum / (s * s));
					memset(hist, 0, histBytes);
					for (sy = y * s; sy < (y + 1) * s; sy++) {
						for (sx = x * s; sx < (x + 1) * s; sx++) {
							unsigned int st = d3_GetTerrainSurfaceType(sx, sy, (int*) srcMap);
							hist[st]++;
						}
					}
					bestCnt = 0;
					bestType = -1;
					for (k = 0; k < 15; k++) {
						if (hist[k] > bestCnt) {
							bestCnt = hist[k];
							bestType = k;
						}
					}
					if (bestType != -1) {
						*(unsigned int*) ((char*) dstMap[9] + (y * dstW + x) * 0x1c) = bestType;
					}
					else {
						*(unsigned int*) ((char*) dstMap[9] + (y * dstW + x) * 0x1c) = 0;
					}
				}
			}
		}
	}
	else {
		if (srcW > 0) {
			for (y = 0; y < srcW; y++) {
				for (x = 0; x < srcW; x++) {
					unsigned char hv = ((unsigned char*) srcMap[4])[y * srcW + x];
					((unsigned char*) dstMap[10])[(y * scale) * dstW + x * scale] =
						(int) (((double) hv * (double) ((float*) srcMap)[0x31] + (double) ((float*) srcMap)[0x25] -
								(double) ((float*) dstMap)[1]) *
							   (double) invScaleY);
					*(int*) ((char*) dstMap[9] + ((y * scale) * dstW + x * scale) * 0x1c) =
						d3_GetTerrainSurfaceType(x, y, (int*) srcMap);
				}
			}
		}
	}
	while (scale > 1) {
		blocks = dstW / scale;
		half = scale >> 1;
		if (blocks <= 0) {
			return;
		}
		for (y = 0; y < blocks; y++) {
			for (x = 0; x < blocks; x++) {
				unsigned char h10;
				unsigned char h00;
				unsigned char h11;
				unsigned char h01;
				int mid;
				int t00;

				h10 = ((unsigned char*) dstMap[10])[(y * scale) * dstW + (((x * scale + scale) & (dstW - 1)))];
				h00 = ((unsigned char*) dstMap[10])[(y * scale) * dstW + x * scale];
				h11 = ((unsigned char*) dstMap[10]
				)[(((y * scale + scale) & (dstW - 1))) * dstW + (((x * scale + scale) & (dstW - 1)))];
				h01 = ((unsigned char*) dstMap[10])[(((y * scale + scale) & (dstW - 1))) * dstW + x * scale];
				mid = (h01 + (h00 + h11) + h10) >> 2;
				t00 = *(int*) ((char*) dstMap[9] + ((y * scale) * dstW + x * scale) * 0x1c);
				((unsigned char*) dstMap[10])[(y * scale) * dstW + x * scale + half] = ((mid + (h00 + h10) * 2) / 5);
				((unsigned char*) dstMap[10])[(y * scale + half) * dstW + x * scale] = ((mid + (h00 + h01) * 2) / 5);
				((unsigned char*) dstMap[10])[(y * scale + half) * dstW + x * scale + half] = mid;
				*(int*) ((char*) dstMap[9] + ((y * scale) * dstW + x * scale + half) * 0x1c) = t00;
				*(int*) ((char*) dstMap[9] + ((y * scale + half) * dstW + x * scale) * 0x1c) = t00;
				*(int*) ((char*) dstMap[9] + ((y * scale + half) * dstW + x * scale + half) * 0x1c) = t00;
			}
		}
		scale = half;
	}
}

char d3_ExpandObjectBounds(void* obj, float* bounds)
{
	int* mesh;
	float* v;
	int i, j;

	mesh = ((int**) obj)[0x73];
	if (mesh != 0 && ((((unsigned char*) obj)[0x212] & 0xc) == 0 || (((unsigned char*) obj)[0x212] & 0x10) != 0)) {
		v = (float*) mesh[0];
		for (i = 0; i < ((int**) obj)[0x73][2]; i++, v += 0x14) {
			for (j = 0; j < 3; j++) {
				bounds[j] = (double) bounds[j] < (double) v[j] ? bounds[j] : v[j];
				bounds[j + 4] = (double) bounds[j + 4] > (double) v[j] ? bounds[j + 4] : v[j];
			}
		}
	}
	return 1;
}

void d3_CalculateTriangleNormal(void*, void*, void*, float*);

char d3_ProjectObjectToSupermap(void* obj, void* smap)
{
	unsigned char _mk_38 = 0x10;
	unsigned char _mk_43;
	int _dummy_6;
	float invScale[4];
	float* v;
	unsigned char flags;
	int i, count;
	int* face;
	float h;
	int v0, v1, v2;
	signed char fbyte;
	int cflag;
	register int maxH;
	_mk_43 = 2;

	if (((int**) obj)[0x73] != 0) {
		flags = ((unsigned char*) obj)[0x212];
		if ((((flags >> 2) & 3) & ((unsigned char*) smap)[0x30]) && ((flags & 0x10) == 0)) {
			return 1;
		}
		for (i = 0; i < 3; ++i) {
			*(invScale + i) = 1.0f / ((float*) smap)[4 + i];
		}
		/* fabs intrinsic target pattern */
		v = (float*) ((int**) obj)[0x73][0];
		for (i = 0; i < ((int**) obj)[0x73][_mk_43]; i++, v += 0x14) {
			v[4] = (v[0] - ((float*) smap)[0]) * 0 [invScale] + 0.875f;
			v[5] = 2 [invScale] * (v[2] - ((float*) smap)[2]) + 0.875f;
			h = (v[1] - ((float*) smap)[1]) * invScale[1];
			h = 254.0f < (1.0f > h ? 1.0 : h) ? 254.0f : (1.0f > h ? 1.0f : h);
			((unsigned char*) v)[0x42] = h;
			flags = ((unsigned char*) obj)[0x212];
			((unsigned char*) v)[0x41] =
				((((((flags >> 2) & 3) & ((unsigned char*) smap)[0x30]) == 0) | (((flags & 0x20) == 0x20) << 1)) << 1 |
				 ((flags & 0x10) == 0x10));
		}
		count = *(int*) 0xfe73f8 - *(int*) 0xfc2dcc;
		if (((int**) obj)[0x73][3] < count) {
			count = ((int**) obj)[0x73][3];
		}
		face = (int*) ((int**) obj)[0x73][1];
		for (; count > 0; --count, face += 10) {
			v2 = 2 [face];
			v0 = face[0];
			v1 = face[1];
			d3_CalculateTriangleNormal((void*) v0, (void*) v1, (void*) v2, invScale);
			if (fabs(invScale[1]) < 0.05 && ((((unsigned char*) obj)[0x212] & 0x40) == 0)) {
				fbyte = (0xc0 | ((unsigned char*) face)[0x24]);
				((unsigned char*) face)[0x24] = fbyte;
			}
			else {
				if (!(((((unsigned char*) face)[0x26] & 4) != 0 ||
					   (*(float*) (v1 + 0x14) * *(float*) (v2 + 0x10) - *(float*) (0x10 + v1) * *(float*) (v2 + 0x14) +
							*(float*) (v1 + _mk_38) * *(float*) (v0 + 0x14) -
							(*(float*) (v1 + 0x14)) * (*(float*) (v0 + 0x10)) +
							*(float*) (v2 + 0x14) * *(float*) (v0 + 0x10) -
							*(float*) (v2 + 0x10) * *(float*) (v0 + 0x14) <
						0.0f)))) {
					cflag = 1;
				}
				else {
					cflag &= 0;
				}
				fbyte = (((cflag << 7) & 0x80) ^ (((unsigned char*) face)[0x24] & 0x3f));
			}
			((unsigned char*) face)[0x24] = fbyte;
			if ((0 > fbyte && (((unsigned char*) face)[0x26] & 2) == 0 && *(float*) (v0 + 0x10) >= 0.0f &&
				 *(float*) (v0 + 0x10) < (float) ((int*) smap)[8] && *(float*) (v0 + 0x14) >= 0.0f &&
				 *(float*) (v0 + 0x14) < (float) ((int*) smap)[8] && *(float*) (v1 + 0x10) >= 0.0f &&
				 *(float*) (v1 + 0x10) < (float) ((int*) smap)[8] && *(float*) (v1 + 0x14) >= 0.0f &&
				 *(float*) (v1 + 0x14) < (float) ((int*) smap)[8] && *(float*) (v2 + 0x10) >= 0.0f &&
				 *(float*) (v2 + 0x10) < (float) ((int*) smap)[8] && *(float*) (v2 + 0x14) >= 0.0f) &&
				(*(float*) (v2 + 0x14) < (float) ((int*) smap)[8])) {
				((int*) *(int**) 0xfc2dc8)[1] = face;
				(*(int*) 0xfc2dcc)++;
				maxH = *(signed char*) (v0 + 0x42);
				if (maxH <= *(unsigned char*) (v1 + 0x42)) {
					maxH = *(unsigned char*) (v1 + 0x42);
				}
				if (maxH <= *(unsigned char*) (v2 + 0x42)) {
					maxH = *(unsigned char*) (v2 + 0x42);
				}
				{
					register int _reg_96;
					((int*) *(int**) 0xfc2dc8)[0] = (maxH * 0x300);
					*(int**) 0xfc2dc8 = (int**) ((int*) *(int**) 0xfc2dc8 + 2);
				}
			}
		}
	}
	return 1;
}
