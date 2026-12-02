#include <string.h>

#ifdef REBREW_GOLD
#define VA_456590 0x45abb0
#else
#define VA_456590 0x456590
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

extern int g_6b89b8;
extern char g_6b89bd;
extern char g_67bcb0[];

#if defined(REBREW_GOLD)
void __cdecl d3_ReleaseSceneResourceRef(int);
int __cdecl d3_CreateSceneTexture(char*, int, char, int, unsigned char, unsigned char, unsigned int, unsigned int, char);
#else
void __cdecl d3_ReleaseTexture(int);
int __cdecl d3_CreateTexture(char*, unsigned int, int, int, Col, int, int, char);
#endif
#include "d3_shadow_textures.h"
extern unsigned int g_6b89a8;
extern unsigned int g_6b89ac;

int __cdecl d3_BindShadowMapTexture(D3_SHADOW_TEX_CACHE_SLOT* s, int a, char b, unsigned int key, unsigned int stamp);

/* ADDRESS: GOLD 0x0045abb0 */
/* ADDRESS: GOLDTL 0x00456590 */
/* ADDRESS: GOLDDE 0x0044bd50 */
int __cdecl d3_BindShadowMapTexture(Tex* t, int* owner, char flag, unsigned int id, int x8)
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
		t->h = d3_CreateSceneTexture((char*) 0x5fcdec, (int) id, 1, *(int*) &c, 0, 0, 2, 0x5ebbe0, flag);
#else
		t->h = d3_CreateTexture(g_67bcb0, id, g_6b89b8, g_6b89bd != 0, c, 0, 0, flag);
#endif
	}
	return t->h;
}

/* ADDRESS: GOLD 0x0045ac50 */
/* ADDRESS: GOLDTL 0x00456630 */
/* ADDRESS: GOLDDE 0x0044bdf0 */
int __cdecl d3_AcquireCachedShadowTexture(int a, char b, unsigned int key, unsigned int stamp, int unused)
{
	D3_SHADOW_TEX_CACHE_SLOT* s;
	D3_SHADOW_TEX_CACHE_SLOT* best;
	unsigned int i;
	unsigned int bs;

	best = 0;
	bs = stamp;
	s = g_6b89b4;
	for (i = 0; i < g_6b89a8; i++, s++) {
		if (s->key == key && s->b == b && s->stamp < bs) {
			bs = s->stamp;
			best = s;
		}
		if (s->key == 0) {
			return d3_BindShadowMapTexture(s, a, b, key, stamp);
		}
	}
	if (best != 0 && stamp - bs > g_6b89ac) {
		return d3_BindShadowMapTexture(best, a, b, key, stamp);
	}
	best = 0;
	bs = stamp;
	s = g_6b89b4;
	for (i = g_6b89a8; i > 0; i--, s++) {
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
void* __cdecl m_alloc(int, int);
void __cdecl d3s_CreateCache(int, int);

/* ADDRESS: GOLD 0x0045ad70 */
void __cdecl d3_InitShadowSystem(unsigned int minSize, unsigned int maxSize, int cacheCount, int cacheAge, char flag, unsigned int gridSize, int gridParam)
{
	unsigned int cells;

	if (maxSize >= *(unsigned int*) 0xfe7998) {
		maxSize = *(unsigned int*) 0xfe7998;
	}
	*(unsigned int*) 0xfb91dc = maxSize;
	*(unsigned int*) 0xfb9260 = minSize;
	if (minSize >= maxSize) {
		*(unsigned int*) 0xfb9260 = maxSize;
	}
	*(unsigned int*) 0x633dc8 = gridSize;
	cells = gridSize * gridSize;
	*(unsigned int*) 0x633dc4 = cells;
	*(int*) 0x633dcc = gridParam;
	*(void**) 0xfb9218 = m_alloc((int) (cells * 48), 0x5fce14);
	*(int*) 0xfb925c = 0;
	*(void**) 0xfb9258 = m_alloc((int) ((*(unsigned int*) 0x633dc4 >> 4) * 600), 0x5fcdf4);
	*(unsigned char*) 0xfb91f0 = 1;
	*(unsigned char*) 0xfb91d8 = 1;
	*(int*) 0xfb9220 = 0;
	*(float*) 0xfb9200 = 0.0f;
	*(float*) 0xfb9204 = 1.0f;
	*(float*) 0xfb9208 = 1.0f;
	*(float*) 0xfb920c = 1.0f;
	*(float*) 0xfb9210 = 0.0f;
	*(float*) 0xfb9214 = 0.0f;
	*(float*) 0xfb9240 = 1.0f;
	*(float*) 0xfb9244 = 1.0f;
	*(float*) 0xfb9248 = 1.0f;
	*(float*) 0xfb924c = 0.0f;
	*(float*) 0xfb9250 = 0.0f;
	*(float*) 0xfb9254 = 0.0f;
	*(char*) 0xfb921c = flag;
	d3s_CreateCache(cacheCount, cacheAge);
	*(int*) 0xfb91e0 = 0;
	*(int*) 0xfb9264 = 0;
	*(int*) 0xfb91e4 = 0;
	*(int*) 0xfb91e8 = 0;
	*(int*) 0xfb91ec = 0;
}

void __cdecl m_FreeTracked(void*);
void __cdecl d3s_FreeCache(void);
void __cdecl d3sm_Destroy(void*);

void __cdecl d3_ShutdownShadowSystem(void)
{
	*(int*) 0xfb91dc = 0;
	*(int*) 0xfb9260 = 0;
	*(int*) 0x633dc8 = 0;
	*(int*) 0x633dc4 = 0;
	*(int*) 0xfb925c = 0;
	m_FreeTracked(*(void**) 0xfb9218);
	*(int*) 0xfb9218 = 0;
	*(int*) 0xfb9220 = 0;
	m_FreeTracked(*(void**) 0xfb9258);
	*(int*) 0xfb9258 = 0;
	d3s_FreeCache();
	if (*(void**) 0x633df8 != 0) {
		d3sm_Destroy(*(void**) 0x633df8);
		*(int*) 0x633df8 = 0;
	}
}

char __cdecl d3_BuildShadowLodMesh(unsigned int* map, int* bounds, float* uv, int* outMesh, int tex, unsigned int color)
{
	float ox, oy, oz, sx, sy, sz;
	float du, dv;
	unsigned int hmapBase, mapWidth, blockSize;
	int bx0, bx1, by0, by1;
	int bx, by, byNext;
	int yStart, yEnd, xStart, xEnd;
	unsigned char step, hbyte;
	char built;
	double curV, curU, curZ, curX, nextV, fStep;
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

	ox = ((float*) map)[0x24];
	oy = ((float*) map)[0x25];
	oz = ((float*) map)[0x26];
	sx = ((float*) map)[0x28];
	sy = ((float*) map)[0x31];
	hmapBase = map[4];
	sz = ((float*) map)[0x2e];
	mapWidth = map[0];
	blockSize = map[1];
	by1 = bounds[3] / (int) blockSize;
	built = 0;
	bx1 = bounds[1] / (int) blockSize;
	bx0 = bounds[0] / (int) blockSize;
	curV = (double) uv[2];
	yStart = bounds[2];
	by = yStart / (int) blockSize;
	byNext = by + 1;
	while (by <= by1) {
		if (by != by1) {
			yEnd = byNext * (int) blockSize;
		} else {
			yEnd = bounds[3];
		}
		xStart = bounds[0];
		curU = (double) uv[0];
		for (bx = bx0; bx <= bx1; bx++) {
			if (by >= 0 && by <= 7 && bx >= 0 && bx <= 7) {
				step = ((unsigned char*) map)[(bx + by * 8) * 100 + 0x13e];
				if (step != 0) {
					fStep = (double) step;
					built = 1;
					flagsBase = map[(step >> 1) + 9];
					du = uv[1];
					dv = uv[3];
					if (bx != bx1) {
						xEnd = (bx + 1) * (int) blockSize;
					} else {
						xEnd = bounds[1];
					}
					face = (int*) (outMesh[1] + outMesh[3] * 0x28);
					pos = (float*) (*(int*) 0xfb9258 + *(int*) 0xfb9220 * 0x18);
					vertBase = outMesh[2] * 0x50 + outMesh[0];
					uvOut = (float*) (*(int*) 0xfb9218 + *(int*) 0xfb925c * 0x18);
					curZ = (double) yStart * (double) sz + (double) oz;
					rowPtr = yStart * (int) mapWidth + (int) hmapBase;
					vertCur = vertBase;
					for (y = (unsigned int) yStart; (int) y <= yEnd; y += step) {
						curX = (double) (float) ((double) xStart * (double) sx + (double) ox);
						for (x = (unsigned int) xStart; (int) x <= xEnd; x += step) {
							hbyte = *(unsigned char*) (rowPtr + (int) x);
							pos[0] = (float) curX;
							pos[1] = (float) ((double) hbyte * (double) sy + (double) (float) ((double) oy + 1.0));
							pos[2] = (float) curZ;
							*(unsigned int*) (vertCur + 0x44) = color;
							*(float**) (vertCur + 0x48) = pos;
							pos += 6;
							(*(int*) 0xfb9220)++;
							curX += (double) (float) ((double) sx * fStep);
							outMesh[2]++;
							vertCur += 0x50;
						}
						rowPtr += (int) (step * mapWidth);
						curZ += (double) (float) (fStep * (double) sz);
					}
					rows = (unsigned int) (yEnd - yStart) / (unsigned int) step;
					cols = (unsigned int) (xEnd - xStart) / (unsigned int) step;
					flagsRow = ((unsigned int) xStart / (unsigned int) step) + flagsBase + ((unsigned int) yStart / (unsigned int) step) * (mapWidth / (unsigned int) step);
					if ((int) rows >= 1) {
						vRow0 = vertBase + 0x50;
						rowStride = (int) ((cols * 5 + 5) * 0x10);
						vRow1 = vertBase + rowStride;
						curZ = curV;
						do {
							nextV = (double) (float) (fStep * (double) dv) + curZ;
							cVert0 = vRow0;
							cVert1 = vRow1;
							curX = curU;
							for (col = 0; col < (int) cols; col++) {
								u0 = (float) curX;
								hbyte = *(unsigned char*) (flagsRow + (unsigned int) col);
								face[2] = cVert1;
								if (hbyte & 0x80) {
									face[1] = cVert0;
									uvOut[3] = (float) curZ;
									curX = (double) u0 + (double) (float) (fStep * (double) du);
									face[11] = cVert1 + 0x50;
									face[10] = cVert0;
									face[12] = cVert1;
									uvOut[10] = u0;
									uvOut[6] = (float) curX;
									uvOut[9] = (float) nextV;
								} else {
									face[1] = cVert1 + 0x50;
									uvOut[3] = (float) nextV;
									face[10] = cVert0 - 0x50;
									face[11] = cVert0;
									face[12] = cVert1 + 0x50;
									uvOut[9] = (float) curZ;
									curX = (double) u0 + (double) (float) (fStep * (double) du);
									uvOut[6] = u0;
									uvOut[10] = (float) curX;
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
								uvOut[1] = (float) curZ;
								face += 20;
								uvOut[2] = (float) curX;
								uvOut[0] = u0;
								uvOut[4] = u0;
								uvOut[5] = (float) nextV;
								cVert1 += 0x50;
								uvOut[7] = (float) curZ;
								cVert0 += 0x50;
								uvOut[8] = (float) curX;
								uvOut[11] = (float) nextV;
								uvOut += 12;
								*(int*) 0xfb925c += 2;
								outMesh[3] += 2;
							}
							curZ += (double) (float) (fStep * (double) dv);
							flagsRow += mapWidth / (unsigned int) step;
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

char __cdecl d3_BuildShadowGridMesh(int* bounds, int stride, unsigned char* heightmap, float* origin, float* step, float* uv, int* outMesh, int tex, unsigned int color)
{
	int x0, x1, y, cols, rows;
	int vertBase;
	int* face;
	float* pos;
	float* uvOut;
	float bias, stepX, origX, origY;
	double curZ, curX, curV, curU, diff;
	unsigned char* rowPtr;
	char* vertCur;
	int x, r, c, rowStride;
	int vRow0, vRow1, cVert0, cVert1;
	float h0, h1, h2, h3;
	unsigned char steep;

	x1 = bounds[1];
	x0 = bounds[0];
	cols = x1 - x0;
	y = bounds[2];
	rows = bounds[3] - y;
	face = (int*) (outMesh[1] + outMesh[3] * 0x28);
	vertBase = outMesh[2] * 0x50 + outMesh[0];
	pos = (float*) (*(int*) 0xfb9258 + *(int*) 0xfb9220 * 0x18);
	uvOut = (float*) (*(int*) 0xfb9218 + *(int*) 0xfb925c * 0x18);
	bias = (*(unsigned char*) 0x63342d != 0) ? 2.0f : 1.0f;
	stepX = step[0];
	origX = origin[0];
	origY = origin[1];
	curZ = (double) y * (double) step[2] + (double) origin[2];
	if (y <= bounds[3]) {
		rowPtr = heightmap + y * stride;
		vertCur = (char*) vertBase;
		do {
			curX = (double) (float) ((double) x0 * (double) stepX + (double) origX);
			x = bounds[0];
			if (x <= x1) {
				do {
					pos[1] = (float) (((double) rowPtr[x] + (double) bias) * (double) step[1] + (double) (float) ((double) bias + (double) origY));
					pos[0] = (float) curX;
					pos[2] = (float) curZ;
					*(unsigned int*) (vertCur + 0x44) = color;
					*(float**) (vertCur + 0x48) = pos;
					pos += 6;
					(*(int*) 0xfb9220)++;
					outMesh[2]++;
					curX += (double) step[0];
					x++;
					x1 = bounds[1];
					vertCur += 0x50;
				} while (x <= x1);
			}
			rowPtr += stride;
			curZ += (double) step[2];
			y++;
		} while (y <= bounds[3]);
	}
	curV = (double) uv[2];
	if (rows >= 1) {
		rowStride = (cols * 5 + 5) * 0x10;
		vRow0 = vertBase + 0x98;
		vRow1 = vertBase + rowStride + 0x98;
		r = rows;
		do {
			curU = (double) uv[0];
			if (cols >= 1) {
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
					if (diff < 0.0) diff = -diff;
					steep = (diff > 25.0);
					if (!steep) {
						diff = (double) h0 - (double) h2;
						if (diff < 0.0) diff = -diff;
						steep = (diff > 25.0);
					}
					((unsigned char*) face)[0x26] = (unsigned char) ((((steep << 1) ^ ((unsigned char*) face)[0x26]) & 2) ^ ((unsigned char*) face)[0x26]);
					uvOut[0] = (float) curU;
					uvOut[1] = (float) curV;
					uvOut[2] = (float) (curU + (double) uv[1]);
					uvOut[3] = (float) curV;
					uvOut[4] = (float) curU;
					uvOut[5] = (float) (curV + (double) uv[3]);
					(*(int*) 0xfb925c)++;
					outMesh[3]++;
					face[10] = cVert0 - 0x48;
					face[11] = cVert1 - 0x48;
					h3 = *(float*) (*(int*) cVert1 + 4);
					face[14] = (int) &uvOut[6];
					face[12] = cVert1 - 0x98;
					face[15] = tex;
					*(float*) &face[16] = -1.0f;
					diff = (double) h3 - (double) h1;
					if (diff < 0.0) diff = -diff;
					steep = (diff > 25.0);
					if (!steep) {
						diff = (double) h3 - (double) h2;
						if (diff < 0.0) diff = -diff;
						steep = (diff > 25.0);
					}
					((unsigned char*) face)[0x4e] = (unsigned char) ((((steep << 1) ^ ((unsigned char*) face)[0x4e]) & 2) ^ ((unsigned char*) face)[0x4e]);
					uvOut[6] = (float) (curU + (double) uv[1]);
					uvOut[7] = (float) curV;
					uvOut[8] = (float) (curU + (double) uv[1]);
					uvOut[9] = (float) (curV + (double) uv[3]);
					uvOut[10] = (float) curU;
					uvOut[11] = (float) (curV + (double) uv[3]);
					(*(int*) 0xfb925c)++;
					outMesh[3]++;
					curU += (double) uv[1];
					cVert0 += 0x50;
					cVert1 += 0x50;
					uvOut += 12;
					face += 20;
					c--;
				} while (c != 0);
			}
			vRow1 += rowStride;
			vRow0 += rowStride;
			curV += (double) uv[3];
			r--;
		} while (r != 0);
	}
	return 1;
}

char __cdecl d3_SubmitShadowDecal(int* decal, void* lodMap)
{
	int drawData;
	int* outMesh;
	int tex;
	float* mat;
	unsigned int color;
	unsigned char r, g, b, a;
	char ok;
	int gridW, x0, x1, y0, y1, dx, dy;
	int bounds[4];
	float uv[4];
	unsigned int cells, maxVerts, needVerts, curFaces;
	int* face;
	int vertBase;
	int* pos;
	int vertBaseBuf, vertUsed;

	vertBaseBuf = *(int*) 0xfb9258;
	vertUsed = *(int*) 0xfb9220;
	drawData = *(int*) (*(int*) 0x633448 + 0x1ec);
	ok = 0;
	mat = (float*) decal[1];
	tex = decal[0];
	outMesh = (int*) (drawData + 0xf4);
	r = (unsigned char) (int) mat[0x5c / 4];
	g = (unsigned char) (int) mat[0x60 / 4];
	b = (unsigned char) (int) mat[0x64 / 4];
	a = (unsigned char) (int) (mat[0x94 / 4] * 0.5f);
	color = ((unsigned int) a << 24) | ((unsigned int) r << 16) | ((unsigned int) g << 8) | (unsigned int) b;
	if (*(unsigned char*) 0xfb91f0 != 0 && decal[3] != 0 && decal[4] != 0 && *(char*) &decal[0x1f] == 0) {
		gridW = decal[4];
		x0 = decal[0x17];
		x1 = decal[0x18];
		y0 = decal[0x19];
		y1 = decal[0x1a];
		if (x0 >= gridW || x1 < 0 || y0 >= gridW || y1 < 0 || x1 <= x0 || y1 <= y0) {
			return 0;
		}
		uv[0] = 0.0f;
		uv[2] = 0.0f;
		dx = x1 - x0;
		dy = y1 - y0;
		uv[1] = (float) (1.0 / (double) dx);
		uv[3] = (float) (1.0 / (double) (float) dy);
		if (x0 < 0) {
			uv[0] = (float) ((double) (-x0) / (double) dx);
			x0 = 0;
		}
		if (x1 >= gridW) {
			x1 = gridW - 1;
		}
		if (y0 < 0) {
			uv[2] = (float) ((double) (-y0) / (double) (float) dy);
			y0 = 0;
		}
		if (y1 >= gridW) {
			y1 = gridW - 1;
		}
		dy = y1 - y0;
		dx = x1 - x0;
		cells = *(unsigned int*) 0x633dc4;
		if ((unsigned int) (dy * 2 * dx + *(int*) (drawData + 0x100)) >= cells * 2) {
			return 0;
		}
		needVerts = (unsigned int) ((dy + 1) * (dx + 1));
		maxVerts = (cells >> 4) * 25;
		if ((unsigned int) (*(int*) (drawData + 0xfc)) + needVerts >= maxVerts) {
			return 0;
		}
		bounds[0] = x0;
		bounds[1] = x1;
		bounds[2] = y0;
		bounds[3] = y1;
		if (lodMap == 0) {
			return d3_BuildShadowGridMesh(bounds, gridW, (unsigned char*) decal[3], (float*) &decal[0xe], (float*) &decal[10], uv, outMesh, tex, color);
		}
		if ((unsigned int) ((dy / ((int*) lodMap)[1] + 1) * dx + *(int*) (drawData + 0xfc) + (dx / ((int*) lodMap)[1] + 1) * dy + (int) needVerts) < maxVerts) {
			return d3_BuildShadowLodMesh((unsigned int*) lodMap, bounds, uv, outMesh, tex, color);
		}
	} else {
		curFaces = *(unsigned int*) (drawData + 0x100);
		if (curFaces < *(unsigned int*) 0x633dc4 * 2 - 2) {
			face = (int*) (*(int*) (drawData + 0xf8) + curFaces * 0x28);
			vertBase = *(int*) (drawData + 0xfc) * 0x50 + outMesh[0];
			pos = (int*) (vertBaseBuf + vertUsed * 0x18);
			face[0] = vertBase;
			face[4] = 0xfb9200;
			face[2] = vertBase + 0xa0;
			face[1] = vertBase + 0x50;
			face[5] = tex;
			face[11] = vertBase + 0xf0;
			face[12] = vertBase + 0xa0;
			face[10] = vertBase + 0x50;
			face[14] = 0xfb9240;
			face[15] = tex;
			*(int*) (drawData + 0x100) += 2;
			*(int**) (vertBase + 0x48) = pos;
			pos[0] = decal[0x12];
			pos[1] = decal[0x16];
			pos[2] = decal[0x15];
			*(unsigned int*) (vertBase + 0x40) = color;
			*(unsigned int*) (vertBase + 0x44) = color;
			*(int**) (vertBase + 0x98) = &pos[6];
			pos[6] = decal[0x13];
			pos[7] = decal[0x16];
			pos[8] = decal[0x15];
			*(unsigned int*) (vertBase + 0x90) = color;
			*(unsigned int*) (vertBase + 0x94) = color;
			*(int**) (vertBase + 0xe8) = &pos[12];
			pos[12] = decal[0x12];
			pos[13] = decal[0x16];
			pos[14] = decal[0x14];
			*(unsigned int*) (vertBase + 0xe0) = color;
			*(unsigned int*) (vertBase + 0xe4) = color;
			*(int**) (vertBase + 0x138) = &pos[18];
			pos[18] = decal[0x13];
			pos[19] = decal[0x16];
			pos[20] = decal[0x14];
			*(unsigned int*) (vertBase + 0x130) = color;
			*(unsigned int*) (vertBase + 0x134) = color;
			ok = 1;
			*(int*) (drawData + 0xfc) += 4;
			*(int*) 0xfb9220 += 4;
		}
	}
	return ok;
}
#endif
