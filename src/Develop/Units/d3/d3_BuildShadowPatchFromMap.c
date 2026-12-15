/* Terrain patch builder: locks a D3D8 vertex buffer (FVF 0x142, 24-byte
 * vertices) and an index buffer, fills both from the tile grid and unlocks. */

typedef int (__stdcall *GOLDTL_BufferLock)(void*, int, int, void**, int);
typedef void (__stdcall *GOLDTL_BufferUnlock)(void*);

typedef struct GOLDTL_BufferVtbl {
	char pad_00[0x2c];
	GOLDTL_BufferLock Lock;     /* 0x2c */
	GOLDTL_BufferUnlock Unlock; /* 0x30 */
} GOLDTL_BufferVtbl;

typedef struct GOLDTL_TerrainVertex {
	float x;                    /* 0x00 */
	float y;                    /* 0x04 */
	float z;                    /* 0x08 */
	unsigned long diffuse;      /* 0x0c */
	float u;                    /* 0x10 */
	float v;                    /* 0x14 */
} GOLDTL_TerrainVertex;

typedef struct GOLDTL_TileMap {
	int stride;                 /* 0x00, bytes per cell row */
	char pad_04[0x0c];
	unsigned char* cells;       /* 0x10 */
	char pad_14[0x10];
	unsigned char* rows[11];    /* 0x24, row anchors indexed by half the step */
	float base_x;               /* 0x50 */
	float base_y;               /* 0x54 */
	float base_z;               /* 0x58 */
	char pad_5c[0x04];
	float cell_x;               /* 0x60 */
	char pad_64[0x14];
	float cell_z;               /* 0x78 */
	char pad_7c[0x08];
	float height_scale;         /* 0x84 */
} GOLDTL_TileMap;

typedef struct GOLDTL_TileUv {
	float u;                    /* 0x00 */
	float du;                   /* 0x04, scaled by the step on entry */
	float v;                    /* 0x08 */
	float dv;                   /* 0x0c, scaled by the step on entry */
} GOLDTL_TileUv;

#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDTL 0x00457c10 */
/* ADDRESS: GOLDDE 0x0044d3d0 */
void* d3_BuildShadowPatchFromMap(
	void* vb,
	void* ib,
	GOLDTL_TileMap* map,
	int step,
	int* rect,
	GOLDTL_TileUv* uv,
	unsigned long diffuse
)
{
	GOLDTL_BufferVtbl* ops;
	unsigned short* idx;
	unsigned char* tile;
	GOLDTL_TerrainVertex* verts;
	void* idxs;
	int w;
	int h;
	int x;
	int y;
	int row;
	int row0;
	int row1;
	int height;
	float fs;
	float sx;
	float sz;
	float base_x;
	float row_x;
	float base_y;
	float height_scale;
	float base_z;
	float u;
	float u2;

	w = (rect[1] - rect[0]) / step;
	h = (rect[3] - rect[2]) / step;
	idxs = 0;
	verts = 0;
	ops = *(GOLDTL_BufferVtbl**) vb;
	ops->Lock(vb, 0, (h + 1) * (w + 1) * 0x18, (void**) &verts, 0x2000);
	ops = *(GOLDTL_BufferVtbl**) ib;
	ops->Lock(ib, 0, w * h * 0xc, &idxs, 0x2000);
	if (verts == 0) {
		goto cleanup;
	}
	if (idxs == 0) {
		goto cleanup;
	}

	fs = step;
	height_scale = map->height_scale;
	sx = fs * map->cell_x;
	sz = fs * map->cell_z;
	uv->du = fs * uv->du;
	uv->dv = fs * uv->dv;
	row_x = (float) rect[0] * sx + map->base_x;
	base_y = map->base_y + 0.5f;
	base_z = (float) rect[2] * sz + map->base_z;
	u2 = uv->v;
	y = rect[2];
	while (y <= rect[3]) {
		x = rect[0];
		base_x = row_x;
		u = uv->u;
		while (x <= rect[1]) {
			height = map->cells[map->stride * y + x];
			verts->x = base_x;
			verts->y = height * height_scale + base_y;
			verts->z = base_z;
			verts->diffuse = diffuse;
			verts->u = u;
			verts->v = u2;
			verts++;
			base_x += sx;
			u += uv->du;
			x += step;
		}
		base_z += sz;
		u2 += uv->dv;
		y += step;
	}

	ops = *(GOLDTL_BufferVtbl**) vb;
	ops->Unlock(vb);
	verts = 0;

	tile = (rect[2] / step * map->stride) / step + map->rows[step >> 1] + rect[0] / step;
	row = 0;
	row0 = 0;
	row1 = w + 1;
	while (row < h) {
		x = 0;
		if (w > 0) {
			do {
				idx = idxs;
				if (tile[x] & 0x80) {
					idx[0] = (x + row0);
					idx[1] = (x + row0 + 1);
					idx[2] = (x + row1);
					idx[3] = (x + row1);
					idx[4] = (x + row0 + 1);
					idx[5] = (x + row1 + 1);
				}
				else {
					idx[0] = (x + row1);
					idx[1] = (x + row0);
					idx[2] = (x + row1 + 1);
					idx[3] = (x + row1 + 1);
					idx[4] = (x + row0);
					idx[5] = (x + row0 + 1);
				}
				idxs = (char*) idxs + 0xc;
				x++;
			} while (x < w);
		}
		tile += map->stride / step;
		row0 = row1;
		row1 += w + 1;
		row++;
	}
	ops = *(GOLDTL_BufferVtbl**) ib;
	ops->Unlock(ib);
	idxs = 0;
cleanup:
	if (verts != 0) {
		ops = *(GOLDTL_BufferVtbl**) vb;
		ops->Unlock(vb);
	}
	if (idxs != 0) {
		ops = *(GOLDTL_BufferVtbl**) ib;
		ops->Unlock(ib);
	}
	return vb;
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#pragma data_seg(".text")

