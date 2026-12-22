#include <string.h>
extern int d3_RasterHeightParam;

#ifdef REBREW_GOLD
#define VA_456590 ((int) d3_BindShadowMapTexture)
#else
#define VA_456590 ((int) d3_BindShadowMapTexture)
#endif

typedef struct Col {
	unsigned char a;
	unsigned char b;
	unsigned char c0 : 1;
	unsigned char c1 : 1;
	unsigned char c2 : 6;
	unsigned char d;
} Col;

typedef struct Tex {
	int h;
	int* owner;
	int x8;
	unsigned int id;
	char flag;
} Tex;

extern int d3_ShadowTextureFormat;
extern char d3_ShadowFormatSupported;
extern char str_shadow_star[];

#if defined(REBREW_GOLD)
void d3_ReleaseSceneResourceRef(int);
int d3_CreateSceneTexture(char*, int, char, int, unsigned char, unsigned char, unsigned int, unsigned int, char);
#else
void d3_ReleaseTexture(int);
int d3_CreateTexture(char*, unsigned int, int, int, Col, int, int, char);
#endif
#include "d3_shadow_textures.h"
extern int d3_BindShadowMapTexture(D3_SHADOW_TEX_CACHE_SLOT* s, int a, char b, unsigned int key, unsigned int stamp);
extern int d3_BindShadowMapTexture(D3_SHADOW_TEX_CACHE_SLOT* s, int a, char b, unsigned int key, unsigned int stamp);
extern unsigned int d3s_ShadowCacheCapacity;
extern unsigned int d3s_ShadowCacheSlotSize;

int d3_BindShadowMapTexture(D3_SHADOW_TEX_CACHE_SLOT* s, int a, char b, unsigned int key, unsigned int stamp);

extern int g_633dc4;
extern int g_633dc8;
extern void* g_633df8;
extern int g_fb91dc;
extern void* g_fb9218;
extern int g_fb9220;
extern void* g_fb9258;
extern int g_fb925c;
extern int g_fb9260;
/* ADDRESS: GOLD 0x0045abb0 */
/* ADDRESS: GOLDTL 0x00456590 */
/* ADDRESS: GOLDDETL 0x0044bd50 */
/* ADDRESS: GOLDDE 0x0045abc0 */
int d3_BindShadowMapTexture(Tex* t, int* owner, char flag, unsigned int id, int x8)
{
	Col c;

	t->x8 = x8;
#if defined(REBREW_GOLD)
	owner[2] = (int) t;
#else
	owner[3] = (int) t;
#endif
	if (t->id > 0 && t->owner != 0) {
		*t->owner = 0;
	}
	t->owner = owner;
	if (t->id != id || t->flag != flag) {
		if (t->h != 0) {
#if defined(REBREW_GOLD)
			d3_ReleaseSceneResourceRef(t->h);
#else
			d3_ReleaseTexture(t->h);
#endif
		}
		memset(&c, 0, sizeof(c));
#if defined(REBREW_GOLD)
		c.a = 0x7f;
#endif
		c.c1 = 1;
		t->id = id;
		t->flag = flag;
#if !defined(REBREW_GOLD)
		c.a = 0x7f;
#endif
#if defined(REBREW_GOLD)
		t->h = d3_CreateSceneTexture("*shadow", id, 1, *(int*) &c, 0, 0, 2, 0x5ebbe0, flag);
#else
		t->h =
			d3_CreateTexture(str_shadow_star, id, d3_ShadowTextureFormat, d3_ShadowFormatSupported != 0, c, 0, 0, flag);
#endif
	}
	return t->h;
}

/* ADDRESS: GOLD 0x0045ac50 */
/* ADDRESS: GOLDTL 0x00456630 */
/* ADDRESS: GOLDDETL 0x0044bdf0 */
/* ADDRESS: GOLDDE 0x0045ac60 */
int d3_AcquireCachedShadowTexture(int a, char b, unsigned int key, unsigned int stamp, int unused)
{
	D3_SHADOW_TEX_CACHE_SLOT* s;
	D3_SHADOW_TEX_CACHE_SLOT* best;
	unsigned int i;
	unsigned int bs;

	best = 0;
	bs = stamp;
	s = d3s_ShadowCacheEntries;
	for (i = 0; i < d3s_ShadowCacheCapacity; i++, s++) {
		if (s->key == key && s->b == b && s->stamp < bs) {
			bs = s->stamp;
			best = s;
		}
		if (s->key == 0) {
			return d3_BindShadowMapTexture(s, a, b, key, stamp);
		}
	}
	if (best != 0 && stamp - bs > d3s_ShadowCacheSlotSize) {
		return d3_BindShadowMapTexture(best, a, b, key, stamp);
	}
	best = 0;
	bs = stamp;
	s = d3s_ShadowCacheEntries;
	for (i = d3s_ShadowCacheCapacity; i > 0; i--, s++) {
		if (s->key > 0 && s->b == b && s->stamp < bs) {
			bs = s->stamp;
			best = s;
		}
	}
	if (best != 0 && stamp - bs > 1) {
		return d3_BindShadowMapTexture(best, a, b, key, stamp);
	}
	return 0;
}

#if defined(REBREW_GOLD)
void* m_alloc(int, int);
void d3s_CreateCache(int, int);

extern char d3_ShadowFormatFlag;
extern unsigned char d3_ShadowMapEnabled;
extern unsigned int d3_ShadowMaxTextureSize;
extern int d3_ShadowSupermapDepth;
extern unsigned int d3_ShadowTextureSize;

/* ADDRESS: GOLD 0x0045ad70 */
/* ADDRESS: GOLDDE 0x0045ad80 */
void d3_InitShadowSystem(
	unsigned int minSize,
	unsigned int maxSize,
	int cacheCount,
	int cacheAge,
	char flag,
	unsigned int gridSize,
	int gridParam
)
{
	unsigned int maxSize_local = maxSize;
	unsigned int cells;

	if (maxSize_local >= *(unsigned int*) 0xfe7998) {
		maxSize_local = *(unsigned int*) 0xfe7998;
	}
	d3_ShadowMaxTextureSize = maxSize_local;
	d3_ShadowTextureSize = minSize;
	if (minSize >= maxSize_local) {
		d3_ShadowTextureSize = maxSize_local;
	}
	*(unsigned int*) 0x633dc8 = gridSize;
	{
		cells = gridSize * gridSize;
		*(unsigned int*) 0x633dc4 = cells;
	}
	d3_ShadowSupermapDepth = gridParam;
	*(void**) 0xfb9218 = m_alloc((cells * 48), 0x5fce14);
	*(int*) 0xfb925c = 0;
	*(void**) 0xfb9258 = m_alloc(((*(unsigned int*) 0x633dc4 >> 4) * 600), 0x5fcdf4);
	*(unsigned char*) 0xfb91f0 = 1;
	d3_ShadowMapEnabled = 1;
	*(int*) 0xfb9220 = 0;
	*(float*) &d3_RasterHeightParam = 0.0f;
	*(float*) 0xfb9204 = 1.0f;
	*(float*) 0xfb9208 = 1.0f;
	*(float*) 0xfb9210 = 0.0f;
	*(float*) 0xfb920c = 1.0f;
	*(float*) 0xfb9240 = 1.0f;
	*(float*) 0xfb9248 = 1.0f;
	*(float*) 0xfb9244 = 1.0f;
	*(float*) 0xfb9214 = 0.0f;
	*(float*) 0xfb924c = 0.0f;
	*(float*) 0xfb9250 = 0.0f;
	*(float*) 0xfb9254 = 0.0f;
	d3_ShadowFormatFlag = flag;
	d3s_CreateCache(cacheCount, cacheAge);
	*(int*) 0xfb91e0 = 0;
	*(int*) 0xfb9264 = 0;
	*(int*) 0xfb91e4 = 0;
	*(int*) 0xfb91e8 = 0;
	*(int*) 0xfb91ec = 0;
}

void m_FreeTracked(void*);
void d3s_FreeCache(void);
void d3sm_Destroy(void*);

/* ADDRESS: GOLD 0x0045aed0 */
/* ADDRESS: GOLDDE 0x0045aee0 */
void d3_ShutdownShadowSystem(void)
{
	g_fb91dc = 0;
	g_fb9260 = 0;
	g_633dc8 = 0;
	g_633dc4 = 0;
	g_fb925c = 0;
	m_FreeTracked(g_fb9218);
	g_fb9218 = 0;
	g_fb9220 = 0;
	m_FreeTracked(g_fb9258);
	g_fb9258 = 0;
	d3s_FreeCache();
	if (g_633df8 != 0) {
		d3sm_Destroy(g_633df8);
		g_633df8 = 0;
	}
}

/* ADDRESS: GOLDDE 0x0045af50 */
char d3_BuildShadowLodMesh(unsigned int* map, int* bounds, float* uv, int* outMesh, int tex, unsigned int color)
{
	float ox, oy, oz, sx, sy, sz;
	float du, dv;
	unsigned int hmapBase, mapWidth, blockSize;
	int bx0, bx1, by1;
	int bx, by, byNext;
	int yStart, yEnd, xStart, xEnd;
	unsigned int ustep;
	unsigned char stepByte;
	char built;
	float curV, curU, curZ, curX, nextV, fStep;
	double dstep;
	int rowPtr;
	int* face;
	float* pos;
	float* uvOut;
	int vertBase, vertCur;
	unsigned int y, x;
	unsigned int rows, cols;
	unsigned int flagsBase, flagsRow;
	int rowStride, vRow0, vRow1, cVert0, cVert1;
	int col;
	float u0;

	sx = ((float*) map)[0x28];
	sy = ((float*) map)[0x31];
	oz = ((float*) map)[0x26];
	ox = ((float*) map)[0x24];
	oy = ((float*) map)[0x25];

	hmapBase = map[4];
	sz = ((float*) map)[0x2e];
	mapWidth = map[0];
	blockSize = map[1];
	col = mapWidth;
	by1 = bounds[3] / (int) blockSize;
	built = 0;
	bx1 = bounds[1] / (int) blockSize;
	bx0 = bounds[0] / (int) blockSize;
	curV = uv[2];
	yStart = bounds[2];
	by = yStart / (int) blockSize;
	byNext = by + 1;
	while (by <= by1) {
		if (by == by1) {
			yEnd = bounds[3];
		}
		else {
			yEnd = byNext * (int) blockSize;
		}
		curU = uv[0];
		xStart = bounds[0];
		for (bx = bx0; bx <= bx1; bx++) {
			if (by >= 0 && by < 8 && bx >= 0 && bx < 8) {
				stepByte = ((unsigned char*) map)[(bx + by * 8) * 100 + 0x13e];
				ustep = stepByte;
				if (stepByte != 0) {
					built = 1;
					col = (int) (mapWidth / ustep);
					flagsBase = map[(ustep >> 1) + 9];
					dstep = (double) ustep;
					du = (float) (dstep * (double) uv[1]);
					dv = (float) (dstep * (double) uv[3]);

					if (bx == bx1) {
						xEnd = bounds[1];
					}
					else {
						xEnd = (bx + 1) * (int) blockSize;
					}
					fStep = sx * (float) dstep;
					face = (int*) (outMesh[1] + outMesh[3] * 0x28);
					pos = (float*) (*(int*) 0xfb9258 + *(int*) 0xfb9220 * 0x18);
					vertBase = outMesh[2] * 0x50 + outMesh[0];
					uvOut = (float*) (*(int*) 0xfb9218 + *(int*) 0xfb925c * 0x18);
					oy += 1.0f;
					curZ = (float) yStart * sz + oz;
					if (yStart <= yEnd) {
						rowPtr = yStart * (int) mapWidth + (int) hmapBase;
						vertCur = vertBase;
						y = yStart;
						do {
							curX = (float) xStart * sx + ox;
							x = xStart;
							if ((int) x <= xEnd) {
								do {
									vertCur += 0x50;
									pos[0] = curX;
									pos[1] = (float) (*(unsigned char*) (rowPtr + (int) x)) * sy + oy;
									pos[2] = curZ;
									*(unsigned int*) (vertCur - 0xc) = color;
									*(float**) (vertCur - 8) = pos;
									pos += 6;
									(*(int*) 0xfb9220)++;
									curX += fStep;
									outMesh[2]++;
									x += ustep;
								} while ((int) x <= xEnd);
							}
							rowPtr += (int) (ustep * mapWidth);
							curZ += (float) ustep * sz;
							y += ustep;
						} while ((int) y <= yEnd);
					}
					rows = (unsigned int) (yEnd - yStart) / ustep;
					cols = (unsigned int) (xEnd - xStart) / ustep;
					flagsRow = ((unsigned int) xStart / ustep) + flagsBase +
							   ((unsigned int) yStart / ustep) * (unsigned int) col;
					if ((int) rows > 0) {
						vRow0 = vertBase + 0x50;
						rowStride = ((cols * 5 + 5) * 0x10);
						vRow1 = vertBase + rowStride;
						curZ = curV;
						do {
							*(&nextV) = curZ;
							nextV += dv;
							cVert0 = vRow0;
							cVert1 = vRow1;
							curX = curU;
							col = 0;
							if ((int) cols > 0) {
								do {
									u0 = curX;
									face[2] = cVert1;
									if (*(unsigned char*) (flagsRow + (unsigned int) col) & 0x80) {
										face[1] = cVert0;
										uvOut[3] = curZ;
										curX = u0 + du;
										face[11] = cVert1 + 0x50;
										face[10] = cVert0;
										face[12] = cVert1;
										uvOut[10] = u0;
										uvOut[6] = curX;
										uvOut[9] = nextV;
									}
									else {
										face[1] = cVert1 + 0x50;
										uvOut[3] = nextV;
										face[10] = cVert0 - 0x50;
										face[11] = cVert0;
										face[12] = cVert1 + 0x50;
										uvOut[9] = curZ;
										curX = u0 + du;
										uvOut[6] = u0;
										uvOut[10] = curX;
									}
									((unsigned char*) face)[0x4e] &= 0xfd;
									((unsigned char*) face)[0x26] &= 0xfd;
									face[14] = (int) &uvOut[6];
									*(float*) &face[16] = -1.0f;
									*(float*) &face[6] = -1.0f;
									face[0] = cVert0 - 0x50;
									face[4] = (int) uvOut;
									face[15] = tex;
									face[5] = tex;
									uvOut[1] = curZ;
									face += 20;
									uvOut[2] = curX;
									uvOut[0] = u0;
									uvOut[4] = u0;
									uvOut[5] = nextV;
									cVert1 += 0x50;
									uvOut[7] = curZ;
									cVert0 += 0x50;
									uvOut[8] = curX;
									uvOut[11] = nextV;
									uvOut += 12;
									*(int*) 0xfb925c += 2;
									outMesh[3] += 2;
									col++;
								} while (col < (int) cols);
							}
							curZ = nextV;
							flagsRow += (unsigned int) mapWidth / ustep;
							vRow1 += rowStride;
							vRow0 += rowStride;
							rows--;
						} while (rows != 0);
					}
				}
			}
			blockSize = map[1];
			curU += (double) ((bx + 1) * (int) blockSize - xStart) * (double) uv[1];
			xStart = ((xStart + (int) blockSize) / (int) blockSize) * (int) blockSize;
		}
		blockSize = map[1];
		curV += (double) (byNext * (int) blockSize - yStart) * (double) uv[3];
		yStart = ((yStart + (int) blockSize) / (int) blockSize) * (int) blockSize;
		by++;
		byNext++;
	}
	return built;
}

/* ADDRESS: GOLDDE 0x0045b510 */
char d3_BuildShadowGridMesh(
	int* bounds,
	int stride,
	unsigned char* heightmap,
	float* origin,
	float* step,
	float* uv,
	int* outMesh,
	int tex,
	unsigned int color
)
{
	int x0, x1, y, cols, rows;
	int vertBase;
	int* face;
	float* pos;
	float* uvOut;
	float bias;
	float curZ, curX, curV, curU;
	double diff;
	unsigned char* rowPtr;
	char* vertCur;
	int x, r, c, rowStride, hb;
	int vRow0, vRow1, cVert0, cVert1;
	float h0, h1, h2, h3;
	float biasY;
	int steep;
	int posBase, uvBase;
	int vertBaseDup, posBaseDup, uvBaseDup;

	x1 = bounds[1];
	x0 = bounds[0];
	cols = x1 - x0;
	y = bounds[2];
	rows = bounds[3] - y;
	face = (int*) (outMesh[1] + outMesh[3] * 0x28);
	posBase = *(int*) 0xfb9258;
	posBaseDup = posBase;
	vertBase = outMesh[0] + outMesh[2] * 0x50;
	vertBaseDup = vertBase;
	pos = (float*) (posBaseDup + *(int*) 0xfb9220 * 0x18);
	uvBase = *(int*) 0xfb9218;
	uvBaseDup = uvBase;
	uvOut = (float*) (uvBaseDup + *(int*) 0xfb925c * 0x18);
	bias = (*(unsigned char*) 0x63342d != 0) ? 2.0f : 1.0f;
	biasY = bias + origin[1];
	curZ = (float) y * step[2] + origin[2];
	if (y <= bounds[3]) {
		rowPtr = heightmap + y * stride;
		vertCur = (char*) vertBaseDup;
		do {
			curX = (float) x0 * step[0] + origin[0];
			x = bounds[0];
			if (x <= bounds[1]) {
				do {
					hb = 0;
					hb = rowPtr[x];
					vertCur += 0x50;
					pos[0] = curX;
					pos[1] = ((float) hb + bias) * step[1] + biasY;
					pos[2] = curZ;
					*(unsigned int*) (vertCur - 0xc) = color;
					*(float**) (vertCur - 8) = pos;
					pos += 6;
					(*(int*) 0xfb9220)++;
					outMesh[2]++;
					curX += step[0];
					x++;
				} while (x <= bounds[1]);
			}
			rowPtr += stride;
			curZ += step[2];
			y++;
		} while (y <= bounds[3]);
	}
	curV = uv[2];
	if (rows > 0) {
		vRow0 = vertBase + 0x98;
		rowStride = (cols * 5 + 5) * 0x10;
		vRow1 = vertBase + rowStride + 0x98;
		r = rows;
		do {
			curU = uv[0];
			if (cols > 0) {
				cVert0 = vRow0;
				cVert1 = vRow1;
				c = cols;
				do {
					face[0] = cVert0 - 0x98;
					h0 = *(float*) (*(int*) (cVert0 - 0x50) + 4);
					face[1] = cVert0 - 0x48;
					h1 = *(float*) (*(int*) cVert0 + 4);
					face[2] = cVert1 - 0x98;
					h2 = *(float*) (*(int*) (cVert1 - 0x50) + 4);
					face[4] = (int) uvOut;
					face[5] = tex;
					*(float*) &face[6] = -1.0f;
					diff = (double) h0 - (double) h1;
					steep = diff > 25.0 || diff < -25.0;
					if (!steep) {
						diff = (double) h0 - (double) h2;
						steep = diff > 25.0 || diff < -25.0;
					}
					((unsigned char*) face)[0x26] =
						((((steep << 1) ^ ((unsigned char*) face)[0x26]) & 2) ^ ((unsigned char*) face)[0x26]);
					uvOut[0] = curU;
					uvOut[1] = curV;
					uvOut[2] = curU + uv[1];
					uvOut[3] = curV;
					uvOut[4] = curU;
					uvOut[5] = curV + uv[3];
					(*(int*) 0xfb925c)++;
					outMesh[3]++;
					face += 10;
					uvOut += 6;
					face[0] = cVert0 - 0x48;
					face[1] = cVert1 - 0x48;
					h3 = *(float*) (*(int*) cVert1 + 4);
					face[4] = (int) &uvOut[0];
					*(float*) &face[6] = -1.0f;
					face[5] = tex;
					face[2] = cVert1 - 0x98;
					diff = (double) h3 - (double) h1;
					steep = diff > 25.0 || diff < -25.0;
					if (!steep) {
						diff = (double) h3 - (double) h2;
						steep = diff > 25.0 || diff < -25.0;
					}
					((unsigned char*) face)[0x26] =
						((((steep << 1) ^ ((unsigned char*) face)[0x26]) & 2) ^ ((unsigned char*) face)[0x26]);
					uvOut[0] = curU + uv[1];
					uvOut[1] = curV;
					uvOut[2] = curU + uv[1];
					uvOut[3] = curV + uv[3];
					uvOut[4] = curU;
					(*(int*) 0xfb925c)++;
					uvOut[5] = curV + uv[3];
					outMesh[3]++;
					curU += uv[1];
					cVert0 += 0x50;
					cVert1 += 0x50;
					uvOut += 6;
					face += 10;
					c--;
				} while (c != 0);
			}
			vRow1 += rowStride;
			vRow0 += rowStride;
			curV += uv[3];
			r--;
		} while (r != 0);
	}
	return 1;
}

/* ADDRESS: GOLDDE 0x0045b8d0 */
char d3_SubmitShadowDecal(int* decal, void* lodMap)
{
	int drawData;
	int tex;
	float* mat;
	unsigned int color;
	float fx, fy, fz;
	char ok;
	int gridW, x0, x1, y0, y1, dx, dy;
	int bounds[4];
	float uv[4];
	unsigned int cells, maxVerts, needVerts, curFaces;
	int dy2;
	int* face;
	int vertBase;
	int vertCur;
	float* pos;
	int vertUsed;

	ok = 0;
	drawData = *(int*) (*(int*) 0x633448 + 0x1ec) + 0xf4;
	mat = (float*) decal[1];
	tex = decal[0];
	((unsigned char*) &color)[0] = (unsigned char) (int) mat[0x5c / 4];
	((unsigned char*) &color)[1] = (unsigned char) (int) mat[0x60 / 4];
	((unsigned char*) &color)[2] = (unsigned char) (int) mat[0x64 / 4];
	((unsigned char*) &color)[3] = (unsigned char) (int) (mat[0x94 / 4] * 0.5f);
	if (*(unsigned char*) 0xfb91f0 != 0 && decal[3] != 0 && decal[4] != 0 && *(char*) &decal[0x1f] == 0) {
		gridW = decal[4];
		x0 = decal[0x17];
		if (x0 >= gridW) {
			goto fail_zero;
		}
		x1 = decal[0x18];
		if (x1 < 0) {
			goto fail_zero;
		}
		y0 = decal[0x19];
		if (y0 >= gridW) {
			goto fail_zero;
		}
		y1 = decal[0x1a];
		if (y1 < 0) {
			goto fail_zero;
		}
		if (x1 - x0 <= 0) {
			goto fail_zero;
		}
		if (y1 - y0 <= 0) {
			goto fail_zero;
		}
		uv[0] = 0.0f;
		uv[1] = (1.0f / (float) (x1 - x0));
		uv[2] = 0.0f;
		uv[3] = (1.0f / (float) (y1 - y0));
		bounds[0] = x0;
		bounds[1] = x1;
		bounds[2] = y0;
		bounds[3] = y1;
		if (x0 < 0) {
			uv[0] = ((float) (-x0) / (float) (x1 - x0));
			x0 = 0;
		}
		if (x1 >= gridW) {
			x1 = gridW - 1;
		}
		if (y0 <= -1) {
			uv[2] = ((float) (-y0) / (float) (y1 - y0));
			y0 = 0;
		}
		if (y1 >= gridW) {
			y1 = gridW - 1;
		}
		dx = x1 - x0;
		dy = y1 - y0;
		cells = *(unsigned int*) 0x633dc4;
		dy2 = dy + dy;
		if ((unsigned int) (dy2 * dx + *(int*) (drawData + 0xc)) >= cells + cells) {
			goto fail_ok;
		}
		needVerts = ((dy + 1) * (dx + 1));
		maxVerts = (cells >> 4) * 25;
		if ((unsigned int) (*(int*) (drawData + 8)) + needVerts >= maxVerts) {
			goto fail_ok;
		}
		bounds[2] = y0;
		bounds[0] = x0;
		bounds[1] = x1;
		bounds[3] = y1;
		uv[0] = uv[0];
		uv[1] = uv[1];
		uv[2] = uv[2];
		uv[3] = uv[3];
		if (lodMap != 0) {
			unsigned int lodVerts;
			lodVerts = (dx / ((int*) lodMap)[1] + 1) * dy;
			lodVerts += (dy / ((int*) lodMap)[1] + 1) * dx;
			lodVerts += needVerts;
			lodVerts = *(int*) (drawData + 8) + lodVerts;
			if (lodVerts < maxVerts) {
				return d3_BuildShadowLodMesh(lodMap, bounds, uv, (int*) drawData, tex, color);
			}
			goto fail_ok;
		}
		return d3_BuildShadowGridMesh(
			bounds,
			gridW,
			(unsigned char*) decal[3],
			(float*) &decal[0xe],
			(float*) &decal[10],
			uv,
			(int*) drawData,
			tex,
			color
		);
	}
	else {
		curFaces = *(unsigned int*) (drawData + 0xc);
		if (curFaces < *(unsigned int*) 0x633dc4 + *(unsigned int*) 0x633dc4 - 2) {
			tex = decal[0];
			face = (int*) (*(int*) (drawData + 4) + curFaces * 0x28);
			vertUsed = *(int*) (drawData + 8);
			vertBase = *(int*) drawData + vertUsed * 0x50;
			pos = (float*) (*(int*) 0xfb9258 + *(int*) 0xfb9220 * 0x18);
			face[0] = vertBase;
			face[4] = (int) &d3_RasterHeightParam;
			face[2] = vertBase + 0xa0;
			vertCur = vertBase + 0x50;
			face[1] = vertCur;
			face[5] = tex;
			face += 10;
			face[1] = vertBase + 0xf0;
			face[2] = vertBase + 0xa0;
			face[0] = vertCur;
			face[4] = 0xfb9240;
			face[5] = tex;
			*(int*) (drawData + 0xc) += 2;
			*(float**) (vertBase + 0x48) = pos;
			fx = ((float*) decal)[0x12];
			pos[0] = fx;
			fy = ((float*) decal)[0x16];
			pos += 6;
			pos[-5] = fy;
			fz = ((float*) decal)[0x15];
			pos[-4] = fz;
			*(unsigned int*) (vertBase + 0x40) = color;
			*(unsigned int*) (vertBase + 0x44) = color;
			*(float**) (vertCur + 0x48) = pos;
			fx = ((float*) decal)[0x13];
			pos[0] = fx;
			fy = ((float*) decal)[0x16];
			pos[1] = fy;
			fz = ((float*) decal)[0x15];
			pos[2] = fz;
			*(unsigned int*) (vertCur + 0x40) = color;
			*(unsigned int*) (vertCur + 0x44) = color;
			pos += 6;
			*(float**) (vertCur + 0x98) = pos;
			vertCur += 0xa0;
			fx = ((float*) decal)[0x12];
			pos[0] = fx;
			fy = ((float*) decal)[0x16];
			pos[1] = fy;
			fz = ((float*) decal)[0x14];
			pos[2] = fz;
			pos += 6;
			*(float**) (vertCur + 0x48) = pos;
			fx = ((float*) decal)[0x13];
			pos[0] = fx;
			fy = ((float*) decal)[0x16];
			pos[1] = fy;
			fz = ((float*) decal)[0x14];
			pos[2] = fz;
			*(unsigned int*) (vertCur + 0x40) = color;
			*(unsigned int*) (vertCur + 0x44) = color;
			ok = 1;
			*(int*) (drawData + 8) += 4;
			*(int*) 0xfb9220 += 4;
		}
	}
	return ok;
fail_zero:
	return 0;
fail_ok:
	return ok;
}
#endif
