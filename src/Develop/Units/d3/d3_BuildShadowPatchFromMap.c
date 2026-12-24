/* Terrain patch builder: locks a D3D8 vertex buffer (FVF 0x142, 24-byte
 * vertices) and an index buffer, fills both from the tile grid and unlocks. */

typedef int(__stdcall* GOLDTL_BufferLock)(void*, int, int, void**, int);
typedef void(__stdcall* GOLDTL_BufferUnlock)(void*);

typedef struct GOLDTL_BufferVtbl {
	char pad_00[0x2c];
	GOLDTL_BufferLock Lock;     /* 0x2c */
	GOLDTL_BufferUnlock Unlock; /* 0x30 */
} GOLDTL_BufferVtbl;

typedef struct GOLDTL_TerrainVertex {
	float x;               /* 0x00 */
	float y;               /* 0x04 */
	float z;               /* 0x08 */
	unsigned long diffuse; /* 0x0c */
	float u;               /* 0x10 */
	float v;               /* 0x14 */
} GOLDTL_TerrainVertex;

typedef struct GOLDTL_TileMap {
	int stride; /* 0x00, bytes per cell row */
	char pad_04[0x0c];
	unsigned char* cells; /* 0x10 */
	char pad_14[0x10];
	unsigned char* rows[11]; /* 0x24, row anchors indexed by half the step */
	float base_x;            /* 0x50 */
	float base_y;            /* 0x54 */
	float base_z;            /* 0x58 */
	char pad_5c[0x04];
	float cell_x; /* 0x60 */
	char pad_64[0x14];
	float cell_z; /* 0x78 */
	char pad_7c[0x08];
	float height_scale; /* 0x84 */
} GOLDTL_TileMap;

typedef struct GOLDTL_TileUv {
	float u;  /* 0x00 */
	float du; /* 0x04, scaled by the step on entry */
	float v;  /* 0x08 */
	float dv; /* 0x0c, scaled by the step on entry */
} GOLDTL_TileUv;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x00457c10 */
/* ADDRESS: GOLDDETL 0x0044d3d0 */
int d3_BuildShadowPatchFromMap(
	void* vb,
	void* ib,
	void* mapArg,
	int step,
	int* rect,
	void* uvArg,
	unsigned long diffuse
)
{
	GOLDTL_TileMap* map = (GOLDTL_TileMap*) mapArg;
	GOLDTL_TileUv* uv = (GOLDTL_TileUv*) uvArg;
	float hf;
	float u2;
	float u;
	float base_z;
	float base_x;
	float p[4];
	float scale[4];
	float fs;
	unsigned char* tile;
	int wp;
	int i;
	int y;
	int x;
	int h;
	int w;
	int count;
	void* idxs;
	GOLDTL_TerrainVertex* verts;
	GOLDTL_BufferVtbl* ops;

	w = (rect[1] - rect[0]) / step;
	h = (rect[3] - rect[2]) / step;
	verts = 0;
	idxs = 0;
	count = 0;
	wp = w + 1;
	ops = *(GOLDTL_BufferVtbl**) vb;
	ops->Lock(vb, 0, (h + 1) * wp * 0x18, (void**) &verts, 0x2000);
	ops = *(GOLDTL_BufferVtbl**) ib;
	ops->Lock(ib, 0, h * w * 0xc, &idxs, 0x2000);
	if (verts != 0 && idxs != 0) {
		fs = step;
		scale[0] = map->cell_x * fs;
		scale[1] = map->height_scale;
		scale[2] = map->cell_z * fs;
		uv->du = uv->du * fs;
		uv->dv = uv->dv * fs;
		p[0] = (float) rect[0] * scale[0] + map->base_x;
		p[1] = map->base_y + 0.5f;
		base_z = (float) rect[2] * scale[2] + map->base_z;
		u2 = uv->v;
		y = rect[2];
		while (y <= rect[3]) {
			x = rect[0];
			base_x = p[0];
			u = uv->u;
			while (x <= rect[1]) {
				hf = (float) map->cells[map->stride * y + x];
				verts->x = base_x;
				verts->y = hf * scale[1] + p[1];
				verts->z = base_z;
				verts->diffuse = diffuse;
				verts->u = u;
				verts->v = u2;
				verts++;
				base_x += scale[0];
				u += uv->du;
				x += step;
			}
			base_z += scale[2];
			u2 += uv->dv;
			y += step;
		}
		ops = *(GOLDTL_BufferVtbl**) vb;
		ops->Unlock(vb);
		verts = 0;
		tile = map->rows[step >> 1] + (rect[2] / step * map->stride) / step;
		tile += rect[0] / step;
		i = 0;
		while (i < h) {
			wp = w + 1;
			x = 0;
			while (x < w) {
				if (tile[x] & 0x80) {
					((unsigned short*) idxs)[0] = i * wp + x;
					((unsigned short*) idxs)[1] = i * wp + x + 1;
					((unsigned short*) idxs)[2] = (i + 1) * wp + x;
					((unsigned short*) idxs)[3] = (i + 1) * wp + x;
					((unsigned short*) idxs)[4] = i * wp + x + 1;
					((unsigned short*) idxs)[5] = (i + 1) * wp + x + 1;
					idxs = (char*) idxs + 0xc;
					count += 2;
				}
				else {
					((unsigned short*) idxs)[0] = (i + 1) * wp + x;
					((unsigned short*) idxs)[1] = i * wp + x;
					((unsigned short*) idxs)[2] = (i + 1) * wp + x + 1;
					((unsigned short*) idxs)[3] = (i + 1) * wp + x + 1;
					((unsigned short*) idxs)[4] = i * wp + x;
					((unsigned short*) idxs)[5] = i * wp + x + 1;
					idxs = (char*) idxs + 0xc;
					count += 2;
				}
				x++;
			}
			tile += map->stride / step;
			i++;
		}
		ops = *(GOLDTL_BufferVtbl**) ib;
		ops->Unlock(ib);
		idxs = 0;
	}
	if (verts != 0) {
		ops = *(GOLDTL_BufferVtbl**) vb;
		ops->Unlock(vb);
	}
	if (idxs != 0) {
		ops = *(GOLDTL_BufferVtbl**) ib;
		ops->Unlock(ib);
	}
	return count;
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#pragma data_seg(".text")
