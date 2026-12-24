#ifdef REBREW_GOLD
#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/dd_vesa/dd_device.h"
#endif
#include <math.h>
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
	d3_ShadowMaxTextureSize = maxSize < d3d_UsedCard.info.maxTextureWidth ? maxSize : d3d_UsedCard.info.maxTextureWidth;
	d3_ShadowTextureSize = minSize;
	if (d3_ShadowTextureSize >= d3_ShadowMaxTextureSize) {
		d3_ShadowTextureSize = d3_ShadowMaxTextureSize;
	}
	d3s_ShadowGridSize = gridSize;
	d3s_ShadowCellCount = d3s_ShadowGridSize * d3s_ShadowGridSize;
	d3_ShadowSupermapDepth = gridParam;
	d3s_BuildingPolyBuffer = m_alloc(d3s_ShadowCellCount * 48, (int) "d3s:BuildingPolyBuffer(Shadow)");
	d3s_BuildingPolyCount = 0;
	g_fb9258 = m_alloc((d3s_ShadowCellCount >> 4) * 600, (int) "d3s:BuildingPointBuffer(Shadow)");
	d3s_BuildingPointCount = 0;
	g_fb91f0 = 1;
	d3_ShadowMapEnabled = 1;
	((float*) &d3_RasterHeightParam)[0] = 0.0f;
	((float*) &d3_RasterHeightParam)[1] = 1.0f;
	((float*) &d3_RasterHeightParam)[2] = 1.0f;
	((float*) &d3_RasterHeightParam)[3] = 1.0f;
	((float*) &d3_RasterHeightParam)[4] = 0.0f;
	((float*) &d3_RasterHeightParam)[5] = 0.0f;
	d3s_ShadowDecalVectorB[0] = 1.0f;
	d3s_ShadowDecalVectorB[1] = 1.0f;
	d3s_ShadowDecalVectorB[2] = 1.0f;
	d3s_ShadowDecalVectorB[3] = 0.0f;
	d3s_ShadowDecalVectorB[4] = 0.0f;
	d3s_ShadowDecalVectorB[5] = 0.0f;
	d3_ShadowFormatFlag = flag;
	d3s_CreateCache(cacheCount, cacheAge);
	d3_FlaggedObjectCount = 0;
	memset(d3_FlaggedObjects, 0, 4 * sizeof(d3_FlaggedObjects[0]));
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

/* records of the shadow mesh: one point per grid corner, one uv triple per triangle */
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
typedef struct ShadowDecalFaceUv {
	struct {
		float u;
		float v;
	} corner[3];
} ShadowDecalFaceUv;
typedef struct ShadowDecalFace {
	ShadowDecalVert* v[3];
	int pad0c;
	ShadowDecalFaceUv* uv;
	int tex;
	float f18;
	int pad1c[2];
	unsigned char pad24[2];
	unsigned char flag0 : 1;
	unsigned char steep : 1;
	unsigned char flags2 : 6;
	unsigned char pad27;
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

/* origin of the floor grid (+0x90), which the record does not declare */
#define FLOOR_ORIGIN(floor) ((float*) &(floor)->pad_30[0x60])

/* bounds is x0, x1, z0, z1; samples each floor chunk in it at the chunk's current step.
   Bit 7 of the subdivision map picks the diagonal of a cell. */
/* ADDRESS: GOLDDE 0x0045af50 */
char d3_BuildShadowLodMesh(
	D3_FLOOR_GOLD* floor,
	int* bounds,
	ShadowDecalUv* uv,
	ShadowDecalMesh* mesh,
	int tex,
	unsigned int color
)
{
	float origin[4];
	float start[4];
	ShadowDecalUv cell;
	float sx;
	float sy;
	float sz;
	float dx;
	float dz;
	float px;
	float u;
	float v;
	float u0;
	float v0;
	float h;
	unsigned int width;
	unsigned char* heights;
	unsigned char* flags;
	unsigned int step;
	unsigned int rowCells;
	int bx;
	int bz;
	int bx0;
	int bx1;
	int bz1;
	int xStart;
	int xEnd;
	int zStart;
	int zEnd;
	int x;
	int z;
	int rows;
	int cols;
	int rowVerts;
	char built;
	ShadowDecalVert* verts;
	ShadowDecalVert* vert;
	ShadowDecalFace* face;
	ShadowDecalPos* pos;
	ShadowDecalFaceUv* faceUv;

	origin[0] = FLOOR_ORIGIN(floor)[0];
	origin[1] = FLOOR_ORIGIN(floor)[1];
	origin[2] = FLOOR_ORIGIN(floor)[2];
	sx = floor->horizontalCellSize.f32;
	sy = floor->heightUnitScale.f32;
	sz = floor->negativeCellStep;
	heights = floor->heightMap.up;
	width = floor->heightGridSide.u32;
	built = 0;
	bz1 = bounds[3] / floor->floorCellSpan.s32;
	bx1 = bounds[1] / floor->floorCellSpan.s32;
	bx0 = bounds[0] / floor->floorCellSpan.s32;
	v = uv->v;
	zStart = bounds[2];
	for (bz = zStart / floor->floorCellSpan.s32; bz <= bz1; bz++) {
		if (bz == bz1) {
			zEnd = bounds[3];
		}
		else {
			zEnd = (bz + 1) * floor->floorCellSpan.s32;
		}
		u = uv->u;
		xStart = bounds[0];
		for (bx = bx0; bx <= bx1; bx++) {
			if (bz >= 0 && bz < 8 && bx >= 0 && bx < 8 && floor->chunks[bz][bx].step > 0) {
				step = floor->chunks[bz][bx].step;
				rowCells = width / step;
				built = 1;
				flags = ((unsigned char**) &floor->fullResolutionSubdivision)[step >> 1];
				cell.du = (float) step * uv->du;
				cell.dv = (float) step * uv->dv;
				dx = (float) step * sx;
				dz = (float) step * sz;
				if (bx == bx1) {
					xEnd = bounds[1];
				}
				else {
					xEnd = (bx + 1) * floor->floorCellSpan.s32;
				}
				face = &mesh->faces[mesh->faceCount];
				vert = &mesh->verts[mesh->vertCount];
				pos = &((ShadowDecalPos*) g_fb9258)[d3s_BuildingPointCount];
				verts = vert;
				faceUv = &((ShadowDecalFaceUv*) d3s_BuildingPolyBuffer)[d3s_BuildingPolyCount];
				start[0] = (float) xStart * sx + origin[0];
				start[1] = origin[1] + 1.0f;
				start[2] = (float) zStart * sz + origin[2];
				for (z = zStart; z <= zEnd; z += step) {
					px = start[0];
					for (x = xStart; x <= xEnd; x += step) {
						h = (float) heights[z * width + x];
						pos->x = px;
						pos->y = h * sy + start[1];
						pos->z = start[2];
						vert->color1 = color;
						vert->pos = pos;
						vert++;
						pos++;
						d3s_BuildingPointCount++;
						mesh->vertCount++;
						px += dx;
					}
					start[2] += dz;
				}
				rows = (zEnd - zStart) / step;
				cols = (xEnd - xStart) / step;
				flags = &flags[zStart / step * rowCells + xStart / step];
				rowVerts = cols + 1;
				v0 = v;
				for (z = 0; z < rows; z++) {
					u0 = u;
					for (x = 0; x < cols; x++) {
						if (flags[x] & 0x80) {
							face[0].v[1] = &verts[z * rowVerts + x + 1];
							face[0].v[2] = &verts[(z + 1) * rowVerts + x];
							faceUv[0].corner[1].v = v0;
							face[1].v[0] = &verts[z * rowVerts + x + 1];
							face[1].v[1] = &verts[(z + 1) * rowVerts + x + 1];
							face[1].v[2] = &verts[(z + 1) * rowVerts + x];
							faceUv[1].corner[0].u = u0 + cell.du;
							faceUv[1].corner[2].u = u0;
							faceUv[1].corner[1].v = v0 + cell.dv;
						}
						else {
							face[0].v[1] = &verts[(z + 1) * rowVerts + x + 1];
							face[0].v[2] = &verts[(z + 1) * rowVerts + x];
							faceUv[0].corner[1].v = v0 + cell.dv;
							face[1].v[0] = &verts[z * rowVerts + x];
							face[1].v[1] = &verts[z * rowVerts + x + 1];
							face[1].v[2] = &verts[(z + 1) * rowVerts + x + 1];
							faceUv[1].corner[1].v = v0;
							faceUv[1].corner[0].u = u0;
							faceUv[1].corner[2].u = u0 + cell.du;
						}
						face[0].steep = face[1].steep = 0;
						face[0].v[0] = &verts[z * rowVerts + x];
						face[0].uv = &faceUv[0];
						face[1].uv = &faceUv[1];
						face[0].f18 = face[1].f18 = -1.0f;
						face[0].tex = face[1].tex = tex;
						faceUv[0].corner[0].u = u0;
						faceUv[0].corner[0].v = v0;
						faceUv[0].corner[1].u = u0 + cell.du;
						faceUv[0].corner[2].u = u0;
						faceUv[0].corner[2].v = v0 + cell.dv;
						faceUv[1].corner[0].v = v0;
						faceUv[1].corner[1].u = u0 + cell.du;
						faceUv[1].corner[2].v = v0 + cell.dv;
						face += 2;
						faceUv += 2;
						d3s_BuildingPolyCount += 2;
						mesh->faceCount += 2;
						u0 += cell.du;
					}
					v0 += cell.dv;
					flags += rowCells;
				}
			}
			u += (float) ((bx + 1) * floor->floorCellSpan.s32 - xStart) * uv->du;
			xStart = (xStart + floor->floorCellSpan.s32) / floor->floorCellSpan.s32 * floor->floorCellSpan.s32;
		}
		v += (float) ((bz + 1) * floor->floorCellSpan.s32 - zStart) * uv->dv;
		zStart = (zStart + floor->floorCellSpan.s32) / floor->floorCellSpan.s32 * floor->floorCellSpan.s32;
	}
	return built;
}

/* bounds is x0, x1, z0, z1; every grid corner in it becomes a point, every cell two triangles */
/* ADDRESS: GOLDDE 0x0045b510 */
char d3_BuildShadowGridMesh(
	int* bounds,
	int stride,
	unsigned char* heights,
	float* origin,
	float* step,
	ShadowDecalUv* uv,
	ShadowDecalMesh* mesh,
	int tex,
	unsigned int color
)
{
	ShadowDecalVert* verts;
	ShadowDecalVert* vert;
	ShadowDecalFace* face;
	ShadowDecalPos* pos;
	ShadowDecalFaceUv* faceUv;
	int cols;
	int rows;
	int rowVerts;
	int x;
	int z;
	float bias;
	float start[4];
	float px;
	float u;
	float v;
	float y0;
	float y1;
	float y2;

	cols = bounds[1] - bounds[0];
	rows = bounds[3] - bounds[2];
	face = &mesh->faces[mesh->faceCount];
	vert = &mesh->verts[mesh->vertCount];
	pos = &((ShadowDecalPos*) g_fb9258)[d3s_BuildingPointCount];
	verts = vert;
	faceUv = &((ShadowDecalFaceUv*) d3s_BuildingPolyBuffer)[d3s_BuildingPolyCount];
	bias = d3_WBufferEnabled ? 2.0f : 1.0f;

	start[0] = (float) bounds[0] * step[0] + origin[0];
	start[1] = bias + origin[1];
	start[2] = (float) bounds[2] * step[2] + origin[2];
	for (z = bounds[2]; z <= bounds[3]; z++) {
		px = start[0];
		for (x = bounds[0]; x <= bounds[1]; x++) {
			pos->y = ((float) heights[z * stride + x] + bias) * step[1] + start[1];
			pos->x = px;
			pos->z = start[2];
			vert->color1 = color;
			vert->pos = pos;
			vert++;
			pos++;
			d3s_BuildingPointCount++;
			mesh->vertCount++;
			px += step[0];
		}
		start[2] += step[2];
	}

	rowVerts = cols + 1;
	v = uv->v;
	for (z = 0; z < rows; z++) {
		u = uv->u;
		for (x = 0; x < cols; x++) {
			face->v[0] = &verts[z * rowVerts + x];
			y0 = verts[z * rowVerts + x].pos->y;
			face->v[1] = &verts[z * rowVerts + x + 1];
			y1 = verts[z * rowVerts + x + 1].pos->y;
			face->v[2] = &verts[(z + 1) * rowVerts + x];
			y2 = verts[(z + 1) * rowVerts + x].pos->y;
			face->uv = faceUv;
			face->tex = tex;
			face->f18 = -1.0f;
			face->steep = fabs(y0 - y1) > 25.0 || fabs(y0 - y2) > 25.0;
			faceUv->corner[0].u = u;
			faceUv->corner[0].v = v;
			faceUv->corner[1].u = u + uv->du;
			faceUv->corner[1].v = v;
			faceUv->corner[2].u = u;
			faceUv->corner[2].v = v + uv->dv;
			face++;
			faceUv++;
			d3s_BuildingPolyCount++;
			mesh->faceCount++;

			face->v[0] = &verts[z * rowVerts + x + 1];
			face->v[1] = &verts[(z + 1) * rowVerts + x + 1];
			y0 = verts[(z + 1) * rowVerts + x + 1].pos->y;
			face->v[2] = &verts[(z + 1) * rowVerts + x];
			face->uv = faceUv;
			face->tex = tex;
			face->f18 = -1.0f;
			face->steep = fabs(y0 - y1) > 25.0 || fabs(y0 - y2) > 25.0;
			faceUv->corner[0].u = u + uv->du;
			faceUv->corner[0].v = v;
			faceUv->corner[1].u = u + uv->du;
			faceUv->corner[1].v = v + uv->dv;
			faceUv->corner[2].u = u;
			faceUv->corner[2].v = v + uv->dv;
			face++;
			faceUv++;
			d3s_BuildingPolyCount++;
			mesh->faceCount++;
			u += uv->du;
		}
		v += uv->dv;
	}
	return 1;
}

/* ADDRESS: GOLD 0x0045b8c0 */
/* ADDRESS: GOLDDE 0x0045b8d0 */
char d3_SubmitShadowDecal(int* decal, D3_FLOOR_GOLD* floor)
{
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
					if (floor != 0) {
						lod = floor->floorCellSpan.s32;
						if (mesh->vertCount + (w / lod + 1) * h + (h / lod + 1) * w + vertNeed < vertMax) {
							ok = d3_BuildShadowLodMesh(floor, rect, &uv, mesh, tex, *(unsigned int*) c);
						}
					}
					else {
						ok = d3_BuildShadowGridMesh(
							rect,
							gridSize,
							heights,
							s->origin,
							s->step,
							&uv,
							mesh,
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
		face->uv = (ShadowDecalFaceUv*) &d3_RasterHeightParam;
		face->tex = tex;
		face++;
		face->v[0] = vert + 1;
		face->v[1] = vert + 3;
		face->v[2] = vert + 2;
		face->uv = (ShadowDecalFaceUv*) &g_fb9240;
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
