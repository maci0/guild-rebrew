/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Units/d3/d3_storage.h"
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_floor.h"
#include "Develop/Units/d3/d3_mesh.h"
#include "Develop/Units/d3/d3_object_view.h"
#include "Develop/Units/d3/d3_texture.h"
/* clang-format on */

#if !defined(REBREW_GOLD)

/* SIZE 0x1 */
typedef struct Bits8 {
	unsigned char b0 : 1;
	unsigned char b1 : 1;
	unsigned char b2 : 1;
	unsigned char b3 : 1;
	unsigned char b4 : 1;
	unsigned char b5 : 1;
	unsigned char b6 : 1;
	unsigned char b7 : 1;
} Bits8;

/* SIZE 0x1 */
typedef struct D3_TEXTURE_MEMORY_FLAGS {
	unsigned char b0 : 1;
	unsigned char is_alias : 1;
	unsigned char b2 : 1;
	unsigned char b3 : 1;
	unsigned char b4 : 1;
	unsigned char b5 : 1;
	unsigned char memory_counted : 1;
	unsigned char b7 : 1;
} D3_TEXTURE_MEMORY_FLAGS;

/* Only the texture reference is needed from this water-region record. */
typedef struct D3_WATER_REGION_MEMORY {
	char* texture;
	unsigned char unbekannt_04[0x154];
} D3_WATER_REGION_MEMORY;

/* SIZE 0x8 */
typedef struct D3_MEMORY_COUNT {
	int bytes;
	int flags;
} D3_MEMORY_COUNT;

void d3_EnumObjectsUniverse(int scene, int node, int flags, void* callback, void* context);

/* --- d3_ResetMemoryCountFlags.c --- */
/* ADDRESS: GOLDTL 0x00459be0 */
void d3_ResetMemoryCountFlags(unsigned int flags)
{
	char* p;
	D3_TEXTURE_TL* texture_bank;
	unsigned int i;

	if ((flags & 4) == 0) {
		for (p = (*(char**) ((char*) d3_ModelListTables.d3_ModelListEndSentinel + 0x1f8));
			 p != d3_ModelListTables.d3_ModelListSentinel;
			 p = *(char**) (p + 0x1f8)) {
			p[0x2a1] &= 0xfe;
		}
	}
	i = 0;
	if ((flags & 0x10) == 0) {
		for (p = (*(char**) ((char*) d3_RootData.d3_AnimListEndSentinel + 0x160));
			 p != d3_SceneCtxData.d3_AnimListSentinel;
			 p = *(char**) (p + 0x160)) {
			p[0x16a] = 0;
		}
	}
	if ((flags & 0x100) == 0) {
		texture_bank = (D3_TEXTURE_TL*) d3_TextureBank;
		for (; i < D3_TEXTURE_BANK_COUNT; i++) {
			texture_bank[i].texture_flags &= 0xbf;
		}
	}
}

/* --- d3_GetMeshMemorySize.c --- */
/* ADDRESS: GOLDTL 0x00459c70 */
int d3_GetMeshMemorySize(char* a)
{
	int r;

	r = 0;
	if (a != 0 && !((Bits8*) (a + 0x2a1))->b0) {
		r = ((D3_MESH*) a)->textureSetCount.s32 * ((D3_MESH*) a)->textureCount + 0x2a4;
		if (((D3_MESH*) a)->vertexCount > 0) {
			r += (((D3_MESH*) a)->vertexCount * 3 + 0x18) * 8;
		}
		r += ((D3_MESH*) a)->triangleCount * 0x38;
		((Bits8*) (a + 0x2a1))->b0 = 1;
	}
	return r;
}

/* --- d3_GetAnimMemorySize.c --- */
/* ADDRESS: GOLDTL 0x00459cd0 */
int d3_GetAnimMemorySize(char* a)
{
	int r;

	r = 0;
	if (a != 0 && a[0x16a] == 0) {
		r = d3a_GetAnimStreamSize(a);
		a[0x16a] = 1;
	}
	return r;
}

/* --- d3_GetTextureMemorySize.c --- */
/* ADDRESS: GOLDTL 0x00459d00 */
int d3_GetTextureMemorySize(char* texture_record, int unused)
{
	int texture_bytes;

	texture_bytes = 0;
	if (texture_record != 0 &&
		!((D3_TEXTURE_MEMORY_FLAGS*) (&((D3_TEXTURE_TL*) texture_record)->texture_flags))->memory_counted) {
		texture_bytes = sizeof(D3_TEXTURE_TL);
		if (((D3_TEXTURE_MEMORY_FLAGS*) (&((D3_TEXTURE_TL*) texture_record)->texture_flags))->is_alias) {
			((D3_TEXTURE_MEMORY_FLAGS*) (&((D3_TEXTURE_TL*) texture_record)->texture_flags))->memory_counted = 1;
			texture_record =
				(char*) d3_TextureBank + ((D3_TEXTURE_TL*) texture_record)->alias_texture_index * sizeof(D3_TEXTURE_TL);
		}
		if (!((D3_TEXTURE_MEMORY_FLAGS*) (&((D3_TEXTURE_TL*) texture_record)->texture_flags))->memory_counted) {
			((D3_TEXTURE_MEMORY_FLAGS*) (&((D3_TEXTURE_TL*) texture_record)->texture_flags))->memory_counted = 1;
		}
	}
	return texture_bytes;
}

/* --- d3sm_GetMemorySize.c --- */
/* ADDRESS: GOLDTL 0x00459d50 */
int d3sm_GetMemorySize(int ptr)
{
	char* p;
	int r;
	int n;

	p = (char*) ptr;
	r = 0;
	if (p != 0) {
		r = 0x34;
		if (*(int*) (p + 0x28) != 0) {
			n = *(int*) (p + 0x20);
			r += n * n;
		}
		if (*(int*) (p + 0x24) != 0) {
			n = *(int*) (p + 0x20);
			r += n * n * 7 * 4;
		}
	}
	return r;
}

/* --- d3_GetTerrainMemorySize.c --- */
/* ADDRESS: GOLDTL 0x00459d90 */
int d3_GetTerrainMemorySize(D3_TERRAIN_TEX* terrain, char reset_counts)
{
	D3_FLOOR_TL* floor = (D3_FLOOR_TL*) terrain;
	int r;
	int sq;
	int i;
	int j;
	int s;

	r = 0;
	if (floor != 0) {
		sq = floor->heightGridSide * floor->heightGridSide;
		if (reset_counts) {
			d3_ResetMemoryCountFlags(0x14);
		}
		r = sizeof(D3_FLOOR_TL);
		if (floor->heightMap.vp != 0) {
			r = sq + sizeof(D3_FLOOR_TL);
		}
		if (floor->textureMap.vp != 0) {
			r += sq;
		}
		if (floor->waterHeightMap.vp != 0) {
			r += sq;
		}
		if (floor->lightMask != 0) {
			r += sq;
		}
		for (i = 0; i < 3; i++) {
			/* The native counter reads three slots starting at +0x24.
			 * Only the first slot has a named field in the shared layout. */
			if (*(const int*) ((const char*) floor + 0x24 + i * sizeof(int)) != 0) {
				s = floor->heightGridSide >> i;
				r += s * s;
			}
		}
		if (((D3_WATER_REGION_MEMORY*) floor->waterRegions) != 0) {
			r += floor->waterRegionCount * sizeof(D3_WATER_REGION_MEMORY);
			for (i = 0; i < floor->waterRegionCount; i++) {
				if (((D3_WATER_REGION_MEMORY*) floor->waterRegions)[i].texture != 0) {
					r += d3_GetTextureMemorySize(((D3_WATER_REGION_MEMORY*) floor->waterRegions)[i].texture, 1);
				}
			}
		}
		for (i = 0; i < 8; i++) {
			for (j = 0; j < 8; j++) {
				if (floor->cells[i][j].waterSpanMap != 0) {
					r += floor->floorCellSpan * floor->floorCellSpan / 2 * 20;
				}
			}
		}
	}
	return r;
}

/* --- d3_CalculateObjectMemorySize.c --- */
/* Sums into *size the bytes the parts of o selected by flags occupy. */
/* ADDRESS: GOLDTL 0x00459ea0 */
unsigned char d3_CalculateObjectMemorySize(D3_OBJECT_VIEW_TL* o, unsigned int flags, int* size)
{
	unsigned char r;
	int i;
	int j;
	int n;
	char* p;

	r = 0;
	if (o != 0 && size != 0) {
		d3_ResetMemoryCountFlags(flags);
		*size = 0;
		if (flags & 1) {
			*size = 0x228;
			if (o->lightInfo.s32 != 0) {
				*size = 0x3d4;
			}
		}
		if (o->zeichendaten.p != 0) {
			if (flags & 1) {
				*size += 0x1640;
				for (i = 0; i < *(unsigned char*) (o->zeichendaten.p + 0x163c); i++) {
					if (*(int*) (o->zeichendaten.p + i * 0x4a4 + 0x410) != 0 &&
						(p = *(char**) (o->zeichendaten.p + i * 0x4a4 + 0x40c)) != 0) {
						*size += ((D3_MESH*) p)->textureCount * 4;
					}
				}
			}
			if (flags & 2) {
				for (i = 0; i < *(unsigned char*) (o->zeichendaten.p + 0x163c); i++) {
					p = *(char**) (o->zeichendaten.p + i * 0x4a4 + 0x40c);
					if (p != 0) {
						*size += d3_GetMeshMemorySize(p);
					}
				}
				p = *(char**) (o->zeichendaten.p + 0x11f8);
				if (p != 0) {
					*size += d3_GetMeshMemorySize(p);
				}
			}
			if (flags & 8) {
				for (i = 0; i < *(unsigned char*) (o->zeichendaten.p + 0x163c); i++) {
					if (*(o->zeichendaten.p + i * 0x4a4 + 0x594) != 0) {
						for (j = 0; j < 3; j++) {
							p = *(char**) (o->zeichendaten.p + i * 0x4a4 + j * 0x7c + 0x484);
							if (p != 0) {
								*size += d3_GetAnimMemorySize(p);
							}
						}
					}
				}
			}
			if (flags & 0x80) {
				for (i = 0; i < *(unsigned char*) (o->zeichendaten.p + 0x163c); i++) {
					n = 0;
					if ((p = *(char**) (o->zeichendaten.p + i * 0x4a4 + 0x40c)) != 0 &&
						*(int*) (o->zeichendaten.p + i * 0x4a4 + 0x410) != 0) {
						n = ((D3_MESH*) p)->textureCount;
					}
					for (j = 0; j < n; j++) {
						*size += d3_GetTextureMemorySize((*(char***) (o->zeichendaten.p + i * 0x4a4 + 0x410))[j], 1);
					}
				}
			}
		}
		if ((flags & 0x20) && o->pathAnimation.ip != 0) {
			*size += 0x44;
			*size += *o->pathAnimation.ip * 0x58;
		}
		if ((flags & 0x40) && o->eventTable.s32 != 0) {
			*size += 0x39c;
		}
		r = 1;
	}
	return r;
}

/* --- d3_GetAllMeshesMemorySize.c --- */
/* ADDRESS: GOLDTL 0x0045a130 */
int d3_GetAllMeshesMemorySize(void)
{
	int n;
	char* p;

	n = 0;
	d3_ResetMemoryCountFlags(0x110);
	for (p = (*(char**) ((char*) d3_ModelListTables.d3_ModelListEndSentinel + 0x1f8));
		 p != d3_ModelListTables.d3_ModelListSentinel;
		 p = *(char**) (p + 0x1f8)) {
		n += d3_GetMeshMemorySize(p);
	}
	return n;
}

/* --- d3_GetAllTexturesMemorySize.c --- */
/* ADDRESS: GOLDTL 0x0045a170 */
int d3_GetAllTexturesMemorySize(void)
{
	int texture_bytes;
	unsigned int texture_index;
	D3_TEXTURE_TL* texture;

	texture_bytes = 0;
	d3_ResetMemoryCountFlags(0x14);
	texture = (D3_TEXTURE_TL*) d3_TextureBank;
	for (texture_index = 0; texture_index < D3_TEXTURE_BANK_COUNT; texture_index++, texture++) {
		if (texture->reference_count > 0) {
			texture_bytes += d3_GetTextureMemorySize((char*) texture, 0);
		}
	}
	return texture_bytes;
}

/* --- d3_GetAllAnimsMemorySize.c --- */
/* ADDRESS: GOLDTL 0x0045a1c0 */
int d3_GetAllAnimsMemorySize(void)
{
	int n;
	char* p;

	n = 0;
	d3_ResetMemoryCountFlags(0x104);
	for (p = (*(char**) ((char*) d3_RootData.d3_AnimListEndSentinel + 0x160)); p != d3_SceneCtxData.d3_AnimListSentinel;
		 p = *(char**) (p + 0x160)) {
		n += d3_GetAnimMemorySize(p);
	}
	return n;
}

/* --- d3_AccumulateObjectMemorySize.c --- */
/* ADDRESS: GOLDTL 0x0045a200 */
char d3_AccumulateObjectMemorySize(int object, int* state)
{
	int v;

	if (d3_CalculateObjectMemorySize((D3_OBJECT_VIEW_TL*) object, (unsigned int) state[1], &v)) {
		*state += v;
	}
	return 1;
}

/* --- d3_GetSceneMemorySize.c --- */
/* ADDRESS: GOLDTL 0x0045a230 */
int d3_GetSceneMemorySize(int mask, int flags, char keep)
{
	D3_MEMORY_COUNT count;

	if (keep == 0) {
		d3_ResetMemoryCountFlags(0);
	}
	count.flags = flags | 0x114;
	count.bytes = 0;
	d3_EnumObjectsUniverse(d3_ActiveScene, 0, mask, d3_AccumulateObjectMemorySize, &count);
	if ((flags & 0x200) != 0 && d3_CurrentFloor != 0) {
		count.bytes += d3_GetTerrainMemorySize((D3_TERRAIN_TEX*) d3_CurrentFloor, 1);
	}
	if ((flags & 0x400) != 0 && *(int*) (d3_ActiveScene + 0xb0) != 0) {
		count.bytes += d3sm_GetMemorySize(*(int*) (d3_ActiveScene + 0xb0));
	}
	return count.bytes;
}
#endif
