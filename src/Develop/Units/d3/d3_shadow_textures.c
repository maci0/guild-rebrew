#ifdef REBREW_GOLD
#include "Develop/Units/dd_vesa/dd_device.h"
#endif
#include <string.h>
extern int d3_RasterHeightParam;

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

#if defined(REBREW_GOLD)
void d3_ReleaseTexture(int);
int d3_CreateSceneTexture(char*, int, char, int, unsigned char, unsigned char, unsigned int, unsigned int, char);
#else
void d3_ReleaseTexture(int);
int d3_CreateTexture(char*, unsigned int, int, int, Col, int, int, char);
#endif
#include "d3_shadow_textures.h"
extern float d3s_ShadowDecalVectorB[6];
extern int d3s_BuildingPointCount;
extern int d3s_BuildingPolyCount;
extern unsigned char d3_WBufferEnabled;
extern unsigned int d3s_ShadowCellCount;
extern unsigned int d3s_ShadowGridSize;
extern void* d3s_BuildingPolyBuffer;
/* black and white */
const unsigned char d3_ShadowPalette[6] = {0, 0, 0, 0xff, 0xff, 0xff};
extern char* d3_FlaggedObjects[];
extern int d3_FlaggedObjectCount;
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
extern void* g_633448;
extern char g_fb91f0;
extern int g_fb9240;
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
			d3_ReleaseTexture(t->h);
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
		t->h = d3_CreateSceneTexture("*shadow", id, 1, *(int*) &c, 0, 0, 2, (int) d3_ShadowPalette, flag);
#else
		t->h = d3_CreateTexture("*shadow", id, d3_ShadowTextureFormat, d3_ShadowFormatSupported != 0, c, 0, 0, flag);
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

	if (maxSize_local >= d3d_UsedCard.info.maxTextureWidth) {
		maxSize_local = d3d_UsedCard.info.maxTextureWidth;
	}
	d3_ShadowMaxTextureSize = maxSize_local;
	d3_ShadowTextureSize = minSize;
	if (minSize >= maxSize_local) {
		d3_ShadowTextureSize = maxSize_local;
	}
	d3s_ShadowGridSize = gridSize;
	{
		cells = gridSize * gridSize;
		d3s_ShadowCellCount = cells;
	}
	d3_ShadowSupermapDepth = gridParam;
	d3s_BuildingPolyBuffer = m_alloc((cells * 48), ((int) "d3s:BuildingPolyBuffer(Shadow)"));
	d3s_BuildingPolyCount = 0;
	*(void**) ((char*) d3s_ShadowDecalVectorB + 0x18) =
		m_alloc(((d3s_ShadowCellCount >> 4) * 600), ((int) "d3s:BuildingPointBuffer(Shadow)"));
	*(unsigned char*) ((char*) d3_FlaggedObjects + 0x10) = 1;
	d3_ShadowMapEnabled = 1;
	d3s_BuildingPointCount = 0;
	*(float*) &d3_RasterHeightParam = 0.0f;
	*(float*) ((char*) &d3_RasterHeightParam + 0x4) = 1.0f;
	*(float*) ((char*) &d3_RasterHeightParam + 0x8) = 1.0f;
	*(float*) ((char*) &d3_RasterHeightParam + 0x10) = 0.0f;
	*(float*) ((char*) &d3_RasterHeightParam + 0xc) = 1.0f;
	*(float*) d3s_ShadowDecalVectorB = 1.0f;
	*(float*) ((char*) d3s_ShadowDecalVectorB + 0x8) = 1.0f;
	*(float*) ((char*) d3s_ShadowDecalVectorB + 0x4) = 1.0f;
	*(float*) ((char*) &d3_RasterHeightParam + 0x14) = 0.0f;
	*(float*) ((char*) d3s_ShadowDecalVectorB + 0xc) = 0.0f;
	*(float*) ((char*) d3s_ShadowDecalVectorB + 0x10) = 0.0f;
	*(float*) ((char*) d3s_ShadowDecalVectorB + 0x14) = 0.0f;
	d3_ShadowFormatFlag = flag;
	d3s_CreateCache(cacheCount, cacheAge);
	*(int*) d3_FlaggedObjects = 0;
	d3_FlaggedObjectCount = 0;
	*(int*) ((char*) d3_FlaggedObjects + 0x4) = 0;
	*(int*) ((char*) d3_FlaggedObjects + 0x8) = 0;
	*(int*) ((char*) d3_FlaggedObjects + 0xc) = 0;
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
					pos = (float*) (*(int*) ((char*) d3s_ShadowDecalVectorB + 0x18) + d3s_BuildingPointCount * 0x18);
					vertBase = outMesh[2] * 0x50 + outMesh[0];
					uvOut = (float*) (*(int*) &d3s_BuildingPolyBuffer + d3s_BuildingPolyCount * 0x18);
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
									(d3s_BuildingPointCount)++;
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
									d3s_BuildingPolyCount += 2;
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
	posBase = *(int*) ((char*) d3s_ShadowDecalVectorB + 0x18);
	posBaseDup = posBase;
	vertBase = outMesh[0] + outMesh[2] * 0x50;
	vertBaseDup = vertBase;
	pos = (float*) (posBaseDup + d3s_BuildingPointCount * 0x18);
	uvBase = *(int*) &d3s_BuildingPolyBuffer;
	uvBaseDup = uvBase;
	uvOut = (float*) (uvBaseDup + d3s_BuildingPolyCount * 0x18);
	bias = (d3_WBufferEnabled != 0) ? 2.0f : 1.0f;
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
					(d3s_BuildingPointCount)++;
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
					(d3s_BuildingPolyCount)++;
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
					uvOut[5] = curV + uv[3];
					(d3s_BuildingPolyCount)++;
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

/* ADDRESS: GOLD 0x0045b8c0 */
/* ADDRESS: GOLDDE 0x0045b8d0 */
char d3_SubmitShadowDecal(int* decal, void* lodMap)
{
	typedef struct ShadowDecalPos {
		float x;
		float y;
		float z;
		float pad0c[3];
	} ShadowDecalPos;
	typedef struct ShadowDecalVert {
		char pad00[0x40];
		unsigned int color0;
		unsigned int color1;
		ShadowDecalPos* pos;
		int pad4c;
	} ShadowDecalVert;
	typedef struct ShadowDecalFace {
		ShadowDecalVert* v[3];
		int pad0c;
		int* param;
		int tex;
		int pad18[4];
	} ShadowDecalFace;
	typedef struct ShadowDecalMesh {
		ShadowDecalVert* verts;
		ShadowDecalFace* faces;
		unsigned int vertCount;
		unsigned int faceCount;
	} ShadowDecalMesh;
	typedef struct ShadowDecalUv {
		float u;
		float du;
		float v;
		float dv;
	} ShadowDecalUv;
	typedef struct ShadowDecal {
		int tex;
		char* light;
		int pad08;
		unsigned char* heights;
		int gridSize;
		int pad14[5];
		float step[4];
		float origin[4];
		float quadX0;
		float quadX1;
		float quadZ1;
		float quadZ0;
		float quadY;
		int gridX0;
		int gridX1;
		int gridZ0;
		int gridZ1;
		int pad6c[4];
		char flat;
	} ShadowDecal;
	ShadowDecal* s;
	ShadowDecalMesh* mesh;
	ShadowDecalVert* vert;
	ShadowDecalFace* face;
	ShadowDecalPos* pos;
	char* light;
	int tex;
	unsigned char c[4];
	char ok;
	unsigned char* heights;
	int gridSize;
	int x0;
	int x1;
	int z0;
	int z1;
	float u0;
	float du;
	float v0;
	float dv;
	int w;
	int h;
	float f;
	unsigned int vertNeed;
	unsigned int vertMax;
	int lod;
	int rect[4];
	ShadowDecalUv uv;

	s = (ShadowDecal*) decal;
	ok = 0;
	mesh = (ShadowDecalMesh*) (*(char**) ((char*) g_633448 + 0x1ec) + 0xf4);
	light = s->light;
	tex = s->tex;
	c[2] = (unsigned char) (int) *(float*) (light + 0x5c);
	c[1] = (unsigned char) (int) *(float*) (light + 0x60);
	c[0] = (unsigned char) (int) *(float*) (light + 0x64);
	c[3] = (unsigned char) (int) (*(float*) (light + 0x94) * 0.5f);

	if (g_fb91f0 != 0 && (heights = s->heights) != 0 && (gridSize = s->gridSize) != 0 && s->flat == 0) {
		if (s->gridX0 < gridSize && s->gridX1 >= 0 && s->gridZ0 < gridSize && s->gridZ1 >= 0 &&
			s->gridX1 - s->gridX0 > 0 && s->gridZ1 - s->gridZ0 > 0) {
			x0 = s->gridX0;
			x1 = s->gridX1;
			z0 = s->gridZ0;
			z1 = s->gridZ1;
			u0 = 0.0f;
			v0 = 0.0f;
			du = 1.0f / (float) (x1 - x0);
			dv = 1.0f / (float) (z1 - z0);
			if (x0 < 0) {
				u0 = (float) (0 - x0) / (float) (x1 - x0);
				x0 = 0;
			}
			if (x1 >= gridSize) {
				x1 = gridSize - 1;
			}
			if (z0 < 0) {
				v0 = (float) (0 - z0) / (float) (z1 - z0);
				z0 = 0;
			}
			if (z1 >= gridSize) {
				z1 = gridSize - 1;
			}
			w = x1 - x0;
			h = z1 - z0;
			if (mesh->faceCount + (h << 1) * w < (unsigned int) g_633dc4 * 2) {
				vertNeed = (h + 1) * (w + 1);
				vertMax = ((unsigned int) g_633dc4 >> 4) * 25;
				if (mesh->vertCount + vertNeed < vertMax) {
					uv.u = u0;
					uv.du = du;
					uv.v = v0;
					uv.dv = dv;
					rect[0] = x0;
					rect[1] = x1;
					rect[2] = z0;
					rect[3] = z1;
					if (lodMap != 0) {
						lod = ((int*) lodMap)[1];
						if (mesh->vertCount + (w / lod + 1) * h + (h / lod + 1) * w + vertNeed < vertMax) {
							ok =
								d3_BuildShadowLodMesh(lodMap, rect, (float*) &uv, (int*) mesh, tex, *(unsigned int*) c);
						}
					}
					else {
						ok = d3_BuildShadowGridMesh(
							rect,
							gridSize,
							heights,
							s->origin,
							s->step,
							(float*) &uv,
							(int*) mesh,
							tex,
							*(unsigned int*) c
						);
					}
				}
			}
			return ok;
		}
		return 0;
	}
	else if (mesh->faceCount < (unsigned int) g_633dc4 * 2 - 2) {
		face = &mesh->faces[mesh->faceCount];
		vert = &mesh->verts[mesh->vertCount];
		pos = &((ShadowDecalPos*) g_fb9258)[g_fb9220];
		face->v[0] = vert;
		face->v[1] = vert + 1;
		face->v[2] = vert + 2;
		face->param = &d3_RasterHeightParam;
		face->tex = tex;
		face++;
		face->v[0] = vert + 1;
		face->v[1] = vert + 3;
		face->v[2] = vert + 2;
		face->param = &g_fb9240;
		face->tex = tex;
		mesh->faceCount += 2;

		vert->pos = pos;
		f = s->quadX0;
		pos->x = f;
		f = s->quadY;
		pos->y = f;
		f = s->quadZ0;
		pos->z = f;
		vert->color0 = *(unsigned int*) c;
		vert->color1 = *(unsigned int*) c;
		pos++;
		vert++;
		vert->pos = pos;
		f = s->quadX1;
		pos->x = f;
		f = s->quadY;
		pos->y = f;
		f = s->quadZ0;
		pos->z = f;
		vert->color0 = *(unsigned int*) c;
		vert->color1 = *(unsigned int*) c;
		pos++;
		vert++;
		vert->pos = pos;
		f = s->quadX0;
		pos->x = f;
		f = s->quadY;
		pos->y = f;
		f = s->quadZ1;
		pos->z = f;
		vert->color0 = *(unsigned int*) c;
		vert->color1 = *(unsigned int*) c;
		pos++;
		vert++;
		vert->pos = pos;
		f = s->quadX1;
		pos->x = f;
		f = s->quadY;
		pos->y = f;
		f = s->quadZ1;
		pos->z = f;
		vert->color0 = *(unsigned int*) c;
		vert->color1 = *(unsigned int*) c;
		ok = 1;
		mesh->vertCount += 4;
		g_fb9220 += 4;
	}
	return ok;
}
#endif
