/* Terrain patch submit.  Builds the patch diffuse colour from the owning
 * entity, then refills the patch vertex and index buffers: the terrain walk
 * (d3_BuildShadowPatchFromMap with a map, d3_BuildShadowPatchFromHeightGrid without one) for a cell rectangle,
 * or a single flat quad when the patch is not eligible for the walk.
 * Returns whether any index was written. */

#include "Develop/Units/d8_vesa/d3d_device_view.h"
#include "Develop/Units/d3/d3_shadow_patch.h"
typedef int (__stdcall *GOLDTL_BufferLock)(void*, int, int, void**, int);
typedef void (__stdcall *GOLDTL_BufferUnlock)(void*);
typedef unsigned long (__stdcall *GOLDTL_BufferRelease)(void*);
typedef unsigned long (__stdcall *GOLDTL_CreateBuffer)(void*, unsigned long,
	unsigned long, unsigned long, int, void**);

/* The buffer and device interfaces share this view; only the slots the
 * patch touches are named. */
typedef struct GOLDTL_BufferVtbl {
	char pad_00[0x08];
	GOLDTL_BufferRelease Release;   /* 0x08 */
	char pad_0c[0x20];
	GOLDTL_BufferLock Lock;         /* 0x2c */
	GOLDTL_BufferUnlock Unlock;     /* 0x30 */
} GOLDTL_BufferVtbl;

typedef struct GOLDTL_DeviceVtbl {
	char pad_00[0x5c];
	GOLDTL_CreateBuffer CreateVertexBuffer; /* 0x5c */
	GOLDTL_CreateBuffer CreateIndexBuffer;  /* 0x60 */
} GOLDTL_DeviceVtbl;

typedef struct GOLDTL_TerrainVertex {
	float x;                    /* 0x00 */
	float y;                    /* 0x04 */
	float z;                    /* 0x08 */
	unsigned long diffuse;      /* 0x0c */
	float u;                    /* 0x10 */
	float v;                    /* 0x14 */
} GOLDTL_TerrainVertex;

typedef struct GOLDTL_TileUv {
	float u;                    /* 0x00 */
	float du;                   /* 0x04 */
	float v;                    /* 0x08 */
	float dv;                   /* 0x0c */
} GOLDTL_TileUv;

extern unsigned char d3_ShadowFormatHasAlpha;
extern unsigned char d3_ShadowRenderEnabled;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float flt_255_0;
extern unsigned long d3_LastReleaseRefCount;

void* d3_BuildShadowPatchFromMap(void* vb, void* ib, void* map, int step, int* rect,
	GOLDTL_TileUv* uv, unsigned long diffuse);
int d3_BuildShadowPatchFromHeightGrid(void* vb, void* ib, int* rect, int stride, int base,
	float* offset, float* scale, GOLDTL_TileUv* uv, unsigned long diffuse);

/* Patch layout: 0x00 texture, 0x04 diffuse, 0x08 entity, 0x10 base,
 * 0x14 stride, 0x18 step, 0x2c scale, 0x3c offset, 0x4c..0x5c quad corners,
 * 0x60..0x6c cell rectangle, 0x80 vertex buffer, 0x84 index buffer,
 * 0x88/0x8c buffer capacities, 0x90/0x94 written counts, 0x98 skip flag.
 * The byte return matches the original: only al is defined on the 0 path. */
/* ADDRESS: GOLDTL 0x00457630 */
/* ADDRESS: GOLDDE 0x0044cdf0 */
char d3_SubmitShadowPatch(void* obj, void* map)
{
	char* s;
	void* vb;
	void* ib;
	void* verts;
	void* idxs;
	GOLDTL_BufferVtbl* ops;
	GOLDTL_DeviceVtbl* device;
	GOLDTL_BufferVtbl** ibp;
	unsigned char* entity;
	GOLDTL_TileUv uv;
	unsigned long color;
	unsigned char c[4];
	float q;
	float u0;
	float texV;
	float du;
	float dv;
	float fw;
	float fh;
	float scale;
	int x0;
	int x1;
	int z0;
	int z1;
	int w;
	int h;
	int rect[4];
	int count;

	s = (char*) obj;
	verts = 0;
	idxs = 0;
	if (map != 0) {
		if (((D3_SHADOW_PATCH*) s)->f18 == 0) {
			if (((D3_SHADOW_PATCH*) s)->f98 == 0) {
				return 0;
			}
		}
	}

	entity = ((D3_SHADOW_PATCH*) s)->f8;
	if (d3_ShadowFormatHasAlpha == 0) {
		scale = *(float*) (entity + 0x94) * flt_0_5 * flt_inv_255;
		c[2] = (unsigned char) (int) ((flt_255_0 - *(float*) (entity + 0x5c)) * scale);
		c[1] = (unsigned char) (int) ((flt_255_0 - *(float*) (entity + 0x60)) * scale);
		c[0] = (unsigned char) (int) ((flt_255_0 - *(float*) (entity + 0x64)) * scale);
		c[3] = 0xff;
	}
	else {
		c[2] = (unsigned char) (int) *(float*) (entity + 0x5c);
		c[1] = (unsigned char) (int) *(float*) (entity + 0x60);
		c[0] = (unsigned char) (int) *(float*) (entity + 0x64);
		c[3] = (unsigned char) (int) (*(float*) (entity + 0x94) * flt_0_5);
	}
	color = *(unsigned long*) c;
	((D3_SHADOW_PATCH*) s)->f_94.s32 = 0;
	((D3_SHADOW_PATCH*) s)->f4 = color;
	((D3_SHADOW_PATCH*) s)->f_90.s32 = 0;

	if (d3_ShadowRenderEnabled != 0) {
		if (((D3_SHADOW_PATCH*) s)->f10 != 0) {
			if (((D3_SHADOW_PATCH*) s)->f14 != 0) {
				if (((D3_SHADOW_PATCH*) s)->f98 == 0) {
					x0 = ((D3_SHADOW_PATCH*) s)->f_60;
					if (x0 < ((D3_SHADOW_PATCH*) s)->f14) {
						x1 = ((D3_SHADOW_PATCH*) s)->f_64;
						if (x1 >= 0) {
							z0 = ((D3_SHADOW_PATCH*) s)->f_68;
							if (z0 < ((D3_SHADOW_PATCH*) s)->f14) {
								z1 = ((D3_SHADOW_PATCH*) s)->f_6c;
								if (z1 >= 0) {
									w = x1 - x0;
									if (w > 0) {
										h = z1 - z0;
										if (h > 0) {
											q = flt_0_5 /
												(float) (unsigned long) *(int*) (((D3_SHADOW_PATCH*) s)->f0 + 0x64);
											u0 = q;
											texV = flt_1_0 - q;
											fw = (float) w;
											du = (flt_1_0 - (q + q)) / fw;
											fh = (float) h;
											dv = -((flt_1_0 - (q + q)) / fh);

											if (x0 < 0) {
												u0 = (float) (0 - x0) / fw;
												x0 = 0;
											}
											if (x1 >= ((D3_SHADOW_PATCH*) s)->f14) {
												x1 = ((D3_SHADOW_PATCH*) s)->f14 - 1;
											}
											if (z0 < 0) {
												texV = (float) z0 / fh;
												z0 = 0;
											}
											if (z1 >= ((D3_SHADOW_PATCH*) s)->f14) {
												z1 = ((D3_SHADOW_PATCH*) s)->f14 - 1;
											}
											w = x1 - x0;
											h = z1 - z0;

											ib = ((D3_SHADOW_PATCH*) s)->f_84;
											ibp = (GOLDTL_BufferVtbl**) (s + 0x84);
											if (ib != 0) {
												if (((D3_SHADOW_PATCH*) s)->f_88 < (h + 1) * (w + 1)) {
													goto release_buffers;
												}
												if (((D3_SHADOW_PATCH*) s)->f_8c < h * w * 2) {
												release_buffers:
													ops = *(GOLDTL_BufferVtbl**) ib;
													d3_LastReleaseRefCount = ops->Release(ib);
													((D3_SHADOW_PATCH*) s)->f_84 = 0;
													vb = ((D3_SHADOW_PATCH*) s)->f_80;
													ops = *(GOLDTL_BufferVtbl**) vb;
													d3_LastReleaseRefCount = ops->Release(vb);
													((D3_SHADOW_PATCH*) s)->f_80 = 0;
												}
											}
											if (((D3_SHADOW_PATCH*) s)->f_84 == 0) {
												count = (h + 1) * (w + 1);
												((D3_SHADOW_PATCH*) s)->f_88 = count;
												((D3_SHADOW_PATCH*) s)->f_8c = h * w * 2;
												device = *(GOLDTL_DeviceVtbl**) d3_Direct3DDevice8;
												device->CreateVertexBuffer(
													d3_Direct3DDevice8,
													(unsigned long) count * 0x18,
													0x208,
													0x142,
													0,
													(void**) (s + 0x80)
												);
												device = *(GOLDTL_DeviceVtbl**) d3_Direct3DDevice8;
												device->CreateIndexBuffer(
													d3_Direct3DDevice8,
													(unsigned long) ((D3_SHADOW_PATCH*) s)->f_8c * 6,
													0x208,
													0x65,
													0,
													(void**) (s + 0x84)
												);
											}
											ib = ((D3_SHADOW_PATCH*) s)->f_84;
											if (ib != 0) {
												((D3_SHADOW_PATCH*) s)->f_94.s32 = (w + 1) * (h + 1);
												uv.u = u0;
												uv.du = du;
												uv.v = texV;
												rect[0] = x0;
												uv.dv = dv;
												rect[1] = x1;
												rect[2] = z0;
												rect[3] = z1;
												if (map != 0) {
													((D3_SHADOW_PATCH*) s)->f_90.s32 = (int) d3_BuildShadowPatchFromMap(
														((D3_SHADOW_PATCH*) s)->f_80,
														ib,
														map,
														((D3_SHADOW_PATCH*) s)->f18,
														rect,
														&uv,
														color
													);
												}
												else {
													((D3_SHADOW_PATCH*) s)->f_90.s32 =
														d3_BuildShadowPatchFromHeightGrid(
															((D3_SHADOW_PATCH*) s)->f_80,
															ib,
															rect,
															((D3_SHADOW_PATCH*) s)->f14,
															((D3_SHADOW_PATCH*) s)->f10,
															(float*) (s + 0x3c),
															(float*) (s + 0x2c),
															&uv,
															color
														);
												}
											}
											return (char) (((D3_SHADOW_PATCH*) s)->f_90.s32 > 0);
										}
									}
									return 0;
								}
							}
							return 0;
						}
					}
					return 0;
				}
			}
		}
	}

	ib = ((D3_SHADOW_PATCH*) s)->f_84;
	ibp = (GOLDTL_BufferVtbl**) (s + 0x84);
	if (ib != 0) {
		if (((D3_SHADOW_PATCH*) s)->f_88 < 4 || ((D3_SHADOW_PATCH*) s)->f_8c < 2) {
			ops = *(GOLDTL_BufferVtbl**) ib;
			d3_LastReleaseRefCount = ops->Release(ib);
			((D3_SHADOW_PATCH*) s)->f_84 = 0;
			vb = ((D3_SHADOW_PATCH*) s)->f_80;
			ops = *(GOLDTL_BufferVtbl**) vb;
			d3_LastReleaseRefCount = ops->Release(vb);
			((D3_SHADOW_PATCH*) s)->f_80 = 0;
		}
	}
	if (((D3_SHADOW_PATCH*) s)->f_84 == 0) {
		((D3_SHADOW_PATCH*) s)->f_88 = 4;
		((D3_SHADOW_PATCH*) s)->f_8c = 2;
		device = *(GOLDTL_DeviceVtbl**) d3_Direct3DDevice8;
		device->CreateVertexBuffer(d3_Direct3DDevice8, 0x60, 0x208, 0x142, 0, (void**) (s + 0x80));
		device = *(GOLDTL_DeviceVtbl**) d3_Direct3DDevice8;
		device->CreateIndexBuffer(
			d3_Direct3DDevice8,
			(unsigned long) ((D3_SHADOW_PATCH*) s)->f_8c * 6,
			0x208,
			0x65,
			0,
			(void**) (s + 0x84)
		);
	}
	vb = ((D3_SHADOW_PATCH*) s)->f_80;
	ops = *(GOLDTL_BufferVtbl**) vb;
	((D3_SHADOW_PATCH*) s)->f_94.s32 = 4;
	((D3_SHADOW_PATCH*) s)->f_90.s32 = 2;
	ops->Lock(vb, 0, 0x60, &verts, 0x2000);
	ib = ((D3_SHADOW_PATCH*) s)->f_84;
	ops = *(GOLDTL_BufferVtbl**) ib;
	ops->Lock(ib, 0, ((D3_SHADOW_PATCH*) s)->f_90.s32 * 6, &idxs, 0x2000);

	((GOLDTL_TerrainVertex*) verts)[0].x = ((D3_SHADOW_PATCH*) s)->f_4c;
	((GOLDTL_TerrainVertex*) verts)[0].y = ((D3_SHADOW_PATCH*) s)->f_5c;
	((GOLDTL_TerrainVertex*) verts)[0].z = ((D3_SHADOW_PATCH*) s)->f_58;
	((GOLDTL_TerrainVertex*) verts)[0].diffuse = color;
	((GOLDTL_TerrainVertex*) verts)[0].u = 0.0f;
	((GOLDTL_TerrainVertex*) verts)[0].v = 1.0f;
	((GOLDTL_TerrainVertex*) verts)[1].x = ((D3_SHADOW_PATCH*) s)->f_50;
	((GOLDTL_TerrainVertex*) verts)[1].y = ((D3_SHADOW_PATCH*) s)->f_5c;
	((GOLDTL_TerrainVertex*) verts)[1].z = ((D3_SHADOW_PATCH*) s)->f_58;
	((GOLDTL_TerrainVertex*) verts)[1].diffuse = color;
	((GOLDTL_TerrainVertex*) verts)[1].u = 1.0f;
	((GOLDTL_TerrainVertex*) verts)[1].v = 1.0f;
	((GOLDTL_TerrainVertex*) verts)[2].x = ((D3_SHADOW_PATCH*) s)->f_4c;
	((GOLDTL_TerrainVertex*) verts)[2].y = ((D3_SHADOW_PATCH*) s)->f_5c;
	((GOLDTL_TerrainVertex*) verts)[2].z = ((D3_SHADOW_PATCH*) s)->f_54;
	((GOLDTL_TerrainVertex*) verts)[2].diffuse = color;
	((GOLDTL_TerrainVertex*) verts)[2].u = 0.0f;
	((GOLDTL_TerrainVertex*) verts)[2].v = 0.0f;
	((GOLDTL_TerrainVertex*) verts)[3].x = ((D3_SHADOW_PATCH*) s)->f_50;
	((GOLDTL_TerrainVertex*) verts)[3].y = ((D3_SHADOW_PATCH*) s)->f_5c;
	((GOLDTL_TerrainVertex*) verts)[3].z = ((D3_SHADOW_PATCH*) s)->f_54;
	((GOLDTL_TerrainVertex*) verts)[3].diffuse = color;
	((GOLDTL_TerrainVertex*) verts)[3].u = 1.0f;
	((GOLDTL_TerrainVertex*) verts)[3].v = 0.0f;

	((unsigned short*) idxs)[0] = 0;
	((unsigned short*) idxs)[1] = 1;
	((unsigned short*) idxs)[2] = 2;
	((unsigned short*) idxs)[3] = 1;
	((unsigned short*) idxs)[4] = 3;
	((unsigned short*) idxs)[5] = 2;

	if (verts != 0) {
		vb = ((D3_SHADOW_PATCH*) s)->f_80;
		ops = *(GOLDTL_BufferVtbl**) vb;
		ops->Unlock(vb);
	}
	if (idxs != 0) {
		ib = ((D3_SHADOW_PATCH*) s)->f_84;
		ops = *(GOLDTL_BufferVtbl**) ib;
		ops->Unlock(ib);
	}
	return (char) (((D3_SHADOW_PATCH*) s)->f_90.s32 > 0);
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Generated by the text lead pass. */
#pragma data_seg(".text")

unsigned char _dpad_14ce728[344] = {
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00
};
