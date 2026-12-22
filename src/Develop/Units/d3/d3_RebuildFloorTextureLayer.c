#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_floor_material.h"
#include "Develop/Units/d3/d3_floor_spec.h"
#include "Develop/Units/d3/d3_gold_cache_views.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/vfs/vfs.h"
extern unsigned char d3_FogEnabled;
extern float d3_FogInvRange;
extern float d3_FogStart;
extern float d3_FogStartSquared;
extern void* d3_ObjectBasePathDir;
extern void* vfs_RootDir;

void m_FreeTracked(void*);
int d3_LoadFloorTextureMipmaps(char* p, int a, int b);
/* ADDRESS: GOLD 0x00442210 */
/* ADDRESS: GOLDDE 0x00442210 */
int d3_RebuildFloorTextureLayer(char* p, int a, int b)
{
	void** slot;
	int count, result;
	((D3_FLOOR_GOLD*) p)->textureNames[b * 64] = *(char*) 0x631090;
	slot = (void**) (p + 0x30 + b * 4);
	count = 3;
	do {
		if (*slot) {
			m_FreeTracked(*slot);
			*slot = 0;
		}
		slot += 8;
	} while (--count);
	result = d3_LoadFloorTextureMipmaps(p, a, b);
	if (result >= 0) {
		d3_ResetFloorTileCache();
		d3_InvalidateFloorChunks(p);
	}
	return result;
}
#include <string.h>
char* d3_ResolveTexturePath(char* name);

/* Inferred: reload existing Gold floor bitmap planes without allocating storage. */
/* ADDRESS: GOLD 0x00442280 */
/* ADDRESS: GOLDDE 0x00442280 */
void d3_ReloadFloorTextureMipmaps(char* floor)
{
	char path[256];
	char *resolved, *pixels;
	int slot, level;
	if (floor == 0) {
		return;
	}
	d3_InvalidateFloorChunks(floor);
	for (slot = 0; slot < 8; ++slot) {
		for (level = 0; level < 3; ++level) {
			strcpy(path, ((D3_FLOOR_GOLD*) floor)->textureNames + slot * 64);
			strcat(path, (char*) (0x5ebaa8 + level * 11));
			resolved = d3_ResolveTexturePath(path);
			if (resolved != 0) {
				pixels = *(char**) (floor + 0x30 + slot * 4 + level * 32);
				if (pixels != 0) {
					vfs_LoadBmpBuffer(resolved, pixels, 0, 0x11);
				}
			}
		}
	}
}

#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <string.h>
char* vfs_BuildDirPath(void* directory, void* root, char* path);
void d3_InitializeFloorGrid(char* floor);

extern char str_empty;

/* Inferred: construct a Gold floor patch from supplied maps or bitmap paths. */
/* ADDRESS: GOLD 0x00442390 */
/* ADDRESS: GOLDDE 0x00442390 */
int* d3_LoadFloorPatchFromSpec(D3_FLOOR_SPEC* floorSpec)
{
	int width;
	int height;
	char* dst;
	char* name;
	int count;
	char* texture_basename_or_layer_cursor;
	int* floor_patch;
	char* raw;
	char path[256];
	char msg[256];
	char prefix[256];
	int minv;
	int maxv;
	int value;

	floor_patch = m_alloc(0x1c78, "d3_fl:Floor");
	raw = (char*) floor_patch;
	strcpy(raw + 0x19e4, (char*) floorSpec->height_map_basename);
	texture_basename_or_layer_cursor = (char*) floorSpec->texture_map_basename;
	strcpy(raw + 0x1a24, texture_basename_or_layer_cursor);
	*(unsigned char*) &((D3_FLOOR_GOLD*) raw)->chunkRenderModeFlags =
		(*(unsigned char*) &((D3_FLOOR_GOLD*) raw)->chunkRenderModeFlags ^ *(unsigned char*) 0x63373d) & 0xf ^
		*(unsigned char*) &((D3_FLOOR_GOLD*) raw)->chunkRenderModeFlags;
	if (floorSpec->height_map_data && floorSpec->grid_size > 0) {
		*floor_patch = floorSpec->grid_size;
		dst = (char*) m_alloc(*floor_patch * *floor_patch, "d3_fl:Height");
		floor_patch[4] = (int) dst;
		name = (char*) floorSpec->height_map_data;
		count = *floor_patch * *floor_patch;
		{
			int n;
			char* src;
			char* dst2;
			n = (int) count;
			src = (char*) name;
			dst2 = (char*) dst;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) dst2;
				const char* copy_src_ = (const char*) src;
				int copy_len_ = (int) n;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
			 * destination boundary, then dwords, then the tail. Inputs: edi
			 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
			 * edi. Asm because the original likely used an inline asm copy macro, and
			 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, dst2        ; edi = destination
				mov esi, src         ; esi = source
				mov ebx, n           ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L1         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L1:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
	}
	else {
		vfs_BuildDirPath(d3_ObjectBasePathDir, vfs_RootDir, path);
		strcat(path, "floor\\");
		{
			int j = 0;
			do {
				prefix[j] = path[j];
			} while (path[j++]);
		}
		strcat(path, (char*) floorSpec->height_map_basename);
		strcat(path, ".bmp");
		if (vfs_ReadBmpInfo(path, &width, &height, 0) && width == height) {
			*floor_patch = width;
			dst = (char*) m_alloc(width * width, "d3_fl:Height");
			floor_patch[4] = (int) dst;
			vfs_LoadBmpBuffer(path, dst, 0, 5);
		}
		else {
			sprintf(msg, "Could not open HeightMap-File %s or HeightMap has wrong size!!!", path);
		}
	}
	floor_patch[2] = (*floor_patch * *floor_patch - 1) | (*floor_patch - 1);
	floor_patch[3] = *floor_patch - 1;
	if (floorSpec->water_record_count.s32 > 0 && floorSpec->water_records) {
		if (floorSpec->water_height_map_data && floorSpec->grid_size > 0) {
			dst = (char*) m_alloc(*floor_patch * *floor_patch, "d3_fl:Water(height)");
			floor_patch[6] = (int) dst;
			name = (char*) floorSpec->water_height_map_data;
			count = *floor_patch * *floor_patch;
			{
				int n;
				char* src;
				char* dst2;
				n = (int) count;
				src = (char*) name;
				dst2 = (char*) dst;
#ifdef NOASM
				{
					char* copy_dst_ = (char*) dst2;
					const char* copy_src_ = (const char*) src;
					int copy_len_ = (int) n;

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
				/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
				 * destination boundary, then dwords, then the tail. Inputs: edi
				 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
				 * edi. Asm because the original likely used an inline asm copy macro, and
				 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, dst2        ; edi = destination
					mov esi, src         ; esi = source
					mov ebx, n           ; ebx = byte count
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L2         ; too short for the aligned path: do it all bytewise
					rep movsb            ; copy one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep movsd            ; copy four bytes at a time
				L2:
					add ecx, ebx         ; ecx = remaining bytes
					rep movsb            ; copy one byte at a time
				}
				/* clang-format on */
#endif
			}
		}
		else {
			{
				int j = 0;
				do {
					path[j] = prefix[j];
				} while (prefix[j++]);
			}
			strcat(path, (char*) floorSpec->height_map_basename);
			strcat(path, "_h.bmp");
			if (vfs_ReadBmpInfo(path, &width, &height, 0) && width == height && width == *floor_patch) {
				dst = (char*) m_alloc(*floor_patch * *floor_patch, "d3_fl:Water(height)");
				floor_patch[6] = (int) dst;
				vfs_LoadBmpBuffer(path, dst, 0, 5);
			}
			else {
				sprintf(msg, "Could not open WaterMap-File %s or WaterMap has wrong size!!!", path);
			}
		}
		((D3_FLOOR_GOLD*) raw)->waterRegionCount = floorSpec->water_record_count.u8;
		count = (unsigned int) ((D3_FLOOR_GOLD*) raw)->waterRegionCount * (int) sizeof(D3_FLOOR_MATERIAL);
		dst = (char*) m_alloc(count, "d3_fl:Water(regions)");
		floor_patch[0x678] = (int) dst;
		name = (char*) floorSpec->water_records;
		count = (unsigned int) ((D3_FLOOR_GOLD*) raw)->waterRegionCount * (int) sizeof(D3_FLOOR_MATERIAL);
		{
			int n;
			char* src;
			char* dst2;
			n = (int) count;
			src = (char*) name;
			dst2 = (char*) dst;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) dst2;
				const char* copy_src_ = (const char*) src;
				int copy_len_ = (int) n;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
			 * destination boundary, then dwords, then the tail. Inputs: edi
			 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
			 * edi. Asm because the original likely used an inline asm copy macro, and
			 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, dst2        ; edi = destination
				mov esi, src         ; esi = source
				mov ebx, n           ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L3         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L3:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
	}
	if (floorSpec->texture_map_data && floorSpec->grid_size > 0) {
		dst = (char*) m_alloc(*floor_patch * *floor_patch, "d3_fl:Texture");
		floor_patch[5] = (int) dst;
		name = (char*) floorSpec->texture_map_data;
		count = *floor_patch * *floor_patch;
		{
			int n;
			char* src;
			char* dst2;
			n = (int) count;
			src = (char*) name;
			dst2 = (char*) dst;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) dst2;
				const char* copy_src_ = (const char*) src;
				int copy_len_ = (int) n;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
			 * destination boundary, then dwords, then the tail. Inputs: edi
			 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
			 * edi. Asm because the original likely used an inline asm copy macro, and
			 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, dst2        ; edi = destination
				mov esi, src         ; esi = source
				mov ebx, n           ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L4         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L4:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
	}
	else {
		{
			int j = 0;
			do {
				path[j] = prefix[j];
			} while (prefix[j++]);
		}
		strcat(path, texture_basename_or_layer_cursor);
		strcat(path, ".bmp");
		if (vfs_ReadBmpInfo(path, &width, &height, 0) && width == height && width == *floor_patch) {
			dst = (char*) m_alloc(*floor_patch * *floor_patch, "d3_fl:Texture");
			floor_patch[5] = (int) dst;
			vfs_LoadBmpBuffer(path, dst, 0, 5);
		}
		else {
			sprintf(msg, "Could not open Texture-Information-File %s or Texture-Information has wrong size!!!", path);
		}
	}

	width = 0;
	if (floorSpec->light_offset_data != width && floorSpec->grid_size > width) {
		dst = (char*) m_alloc(*floor_patch * *floor_patch * 4, "d3_fl:LightOffset");
		floor_patch[8] = (int) dst;
		name = (char*) floorSpec->light_offset_data;
		count = *floor_patch * *floor_patch * 4;
		{
			int n;
			char* src;
			char* dst2;
			n = (int) count;
			src = (char*) name;
			dst2 = (char*) dst;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) dst2;
				const char* copy_src_ = (const char*) src;
				int copy_len_ = (int) n;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
			 * destination boundary, then dwords, then the tail. Inputs: edi
			 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
			 * edi. Asm because the original likely used an inline asm copy macro, and
			 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, dst2        ; edi = destination
				mov esi, src         ; esi = source
				mov ebx, n           ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L5         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L5:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
	}
	if (floor_patch[5] == width || floor_patch[4] == width) {
		d3_DestroyFloor((char*) floor_patch);
		return 0;
	}
	*(float*) (raw + 0x90) = (float) (-*floor_patch) * floorSpec->horizontal_cell_size * 0.5f;
	floor_patch[1] = *floor_patch / 8;
	*(float*) (raw + 0x94) = floorSpec->height_unit_scale * (-64.0f);
	*(float*) (raw + 0x98) = (float) *floor_patch * floorSpec->horizontal_cell_size * 0.5f;
	*(int*) (raw + 0xa4) = width;
	((D3_FLOOR_GOLD*) raw)->horizontalCellSize.f32 = floorSpec->horizontal_cell_size;
	*(int*) (raw + 0xa8) = width;
	*(int*) (raw + 0xb0) = width;
	*(int*) (raw + 0xb4) = width;
	((D3_FLOOR_GOLD*) raw)->negativeCellStep = -floorSpec->horizontal_cell_size;
	*(int*) (raw + 0xc0) = width;
	((D3_FLOOR_GOLD*) raw)->renderFlags.u8 &= 0xe1;
	*(int*) (raw + 0xc8) = width;
	((D3_FLOOR_GOLD*) raw)->heightUnitScale.f32 = floorSpec->height_unit_scale;
	((D3_FLOOR_GOLD*) raw)->mediumLodDistance = 20.0f;
	((D3_FLOOR_GOLD*) raw)->coarseLodDistance = 40.0f;
	texture_basename_or_layer_cursor = ((D3_FLOOR_GOLD*) raw)->textureNames;
	name = ((char*) floorSpec) + 0xa4;
	count = 8;
	do {
		*texture_basename_or_layer_cursor = str_empty;
		if (name && *name) {
			d3_LoadFloorTextureMipmaps((char*) floor_patch, name, -1);
		}
		texture_basename_or_layer_cursor += 0x40;
		name += 0x40;
	} while (--count);
	count = *floor_patch * *floor_patch;
	width = 0;
	minv = 0xff;
	maxv = 0;
	if (count > 0) {
		do {
			value = *(unsigned char*) (floor_patch[5] + width);
			if (maxv <= value) {
				maxv = value;
			}
			if (minv >= value) {
				minv = value;
			}
			width++;
		} while (width < count);
	}
	value = 0;
	if (count > 0) {
		do {
			*(char*) (floor_patch[5] + value) = *(char*) (floor_patch[5] + value) - (char) minv;
			value++;
		} while (value < *floor_patch * *floor_patch);
	}
	d3_InitializeFloorGrid((char*) floor_patch);
	return floor_patch;
}

/* Inferred Gold layout: eight projected floor-chunk box corners. */
#define GOLD_FLOOR_CORNER(address, xs, ys)                                                                             \
	qx = *(float*) 0xfc0d50 * (xs) + *(float*) 0xfbbd30;                                                               \
	qy = *(float*) 0xfc0d54 * (xs) + *(float*) 0xfbbd34;                                                               \
	qz = *(float*) 0xfc0d58 * (xs) + *(float*) 0xfbbd38;                                                               \
	tx = *(float*) 0xfbb8e0 * (ys) + qx;                                                                               \
	ty = *(float*) 0xfbb8e4 * (ys) + qy;                                                                               \
	tz = *(float*) 0xfbb8e8 * (ys) + qz;                                                                               \
	*(float*) (address) = *(float*) 0xfbbd00 * z + tx;                                                                 \
	*(float*) ((address) + 4) = *(float*) 0xfbbd04 * z + ty;                                                           \
	*(float*) ((address) + 8) = *(float*) 0xfbbd08 * z + tz
/* ADDRESS: GOLD 0x00442ac0 */
/* ADDRESS: GOLDDE 0x00442ac0 */
float* d3_BuildFloorChunkBounds(char* floor, char* chunk, int gridX, int gridY)
{
	int n, x0, x1, y0, y1, index, zi;
	float fx0, fx1, fy0, fy1, z;
	float q[3], t[3], zv[3];
	n = *(int*) (floor + 4);
	x0 = n * gridX;
	fx0 = (float) x0;
	x1 = (gridX + 1) * n;
	fx1 = (float) x1;
	y0 = n * gridY;
	fy0 = (float) y0;
	y1 = (gridY + 1) * n;
	fy1 = (float) y1;
	zi = *(unsigned char*) (chunk + 0x5c);
	z = (float) zi;
	q[0] = *(float*) 0xfc0d50 * fx0 + *(float*) 0xfbbd30;
	q[1] = *(float*) 0xfc0d54 * fx0 + *(float*) 0xfbbd34;
	q[2] = *(float*) 0xfc0d58 * fx0 + *(float*) 0xfbbd38;
	t[0] = *(float*) 0xfbb8e0 * fy0 + q[0];
	t[1] = *(float*) 0xfbb8e4 * fy0 + q[1];
	t[2] = *(float*) 0xfbb8e8 * fy0 + q[2];
	zv[1] = *(float*) 0xfbbd04 * z;
	zv[0] = *(float*) 0xfbbd00 * z;
	*(float*) 0x6334b8 = zv[0] + t[0];
	zv[2] = *(float*) 0xfbbd08 * z;
	*(float*) 0x6334c0 = zv[2] + t[2];
	*(float*) 0x6334bc = zv[1] + t[1];
	q[0] = *(float*) 0xfc0d50 * fx1 + *(float*) 0xfbbd30;
	q[1] = *(float*) 0xfc0d54 * fx1 + *(float*) 0xfbbd34;
	q[2] = *(float*) 0xfc0d58 * fx1 + *(float*) 0xfbbd38;
	t[0] = *(float*) 0xfbb8e0 * fy0 + q[0];
	t[1] = *(float*) 0xfbb8e4 * fy0 + q[1];
	*(float*) 0x63350c = zv[1] + t[1];
	t[2] = *(float*) 0xfbb8e8 * fy0 + q[2];
	*(float*) 0x633508 = zv[0] + t[0];
	t[0] = *(float*) 0xfbb8e0 * fy1 + q[0];
	*(float*) 0x633510 = zv[2] + t[2];
	t[1] = *(float*) 0xfbb8e4 * fy1 + q[1];
	t[2] = *(float*) 0xfbb8e8 * fy1 + q[2];
	*(float*) 0x633558 = zv[0] + t[0];
	*(float*) 0x63355c = zv[1] + t[1];
	*(float*) 0x633560 = zv[2] + t[2];
	t[0] = *(float*) 0xfbb8e0 * fy1 + q[0];
	t[1] = *(float*) 0xfbb8e4 * fy1 + q[1];
	t[2] = *(float*) 0xfbb8e8 * fy1 + q[2];
	*(float*) 0x6335a8 = zv[0] + t[0];
	*(float*) 0x6335ac = zv[1] + t[1];
	*(float*) 0x6335b0 = zv[2] + t[2];
	index = (gridX + gridY * 8) * 25;
	zi = *(unsigned char*) (floor + 0x13d + index * 4);
	q[1] = *(float*) 0xfc0d54 * fx0 + *(float*) 0xfbbd34;
	z = (float) zi;
	q[0] = *(float*) 0xfc0d50 * fx0 + *(float*) 0xfbbd30;
	t[1] = *(float*) 0xfbb8e4 * fy0 + q[1];
	t[0] = *(float*) 0xfbb8e0 * fy0 + q[0];
	q[2] = *(float*) 0xfc0d58 * fx0 + *(float*) 0xfbbd38;
	t[2] = *(float*) 0xfbb8e8 * fy0 + q[2];
	zv[0] = *(float*) 0xfbbd00 * z;
	zv[1] = *(float*) 0xfbbd04 * z;
	zv[2] = *(float*) 0xfbbd08 * z;
	*(float*) 0x6335f8 = zv[0] + t[0];
	*(float*) 0x6335fc = zv[1] + t[1];
	q[0] = *(float*) 0xfc0d50 * fx1 + *(float*) 0xfbbd30;
	*(float*) 0x633600 = zv[2] + t[2];
	q[2] = *(float*) 0xfc0d58 * fx1 + *(float*) 0xfbbd38;
	q[1] = *(float*) 0xfc0d54 * fx1 + *(float*) 0xfbbd34;
	t[0] = *(float*) 0xfbb8e0 * fy0 + q[0];
	t[1] = *(float*) 0xfbb8e4 * fy0 + q[1];
	t[2] = *(float*) 0xfbb8e8 * fy0 + q[2];
	*(float*) 0x633650 = zv[2] + t[2];
	*(float*) 0x633648 = zv[0] + t[0];
	*(float*) 0x63364c = zv[1] + t[1];
	t[0] = *(float*) 0xfbb8e0 * fy1 + q[0];
	t[1] = *(float*) 0xfbb8e4 * fy1 + q[1];
	t[2] = *(float*) 0xfbb8e8 * fy1 + q[2];
	*(float*) 0x633698 = zv[0] + t[0];
	*(float*) 0x63369c = zv[1] + t[1];
	*(float*) 0x6336a0 = zv[2] + t[2];
	t[0] = *(float*) 0xfbb8e0 * fy1 + q[0];
	t[1] = *(float*) 0xfbb8e4 * fy1 + q[1];
	*(float*) 0x6336e8 = zv[0] + t[0];
	t[2] = *(float*) 0xfbb8e8 * fy1 + q[2];
	*(float*) 0x6336ec = zv[1] + t[1];
	*(float*) 0x6336f0 = zv[2] + t[2];
	return (float*) 0x6334b8;
}
#undef GOLD_FLOOR_CORNER

#include <float.h>
#include <math.h>

/* Native water lighting converts a stored float with the current FISTP mode. */
static int d3_RoundWaterChannel(float value)
{
	unsigned int mode;
	double base, fraction;
	int result;
	if (!(value >= -2147483648.0 && value < 2147483648.0)) {
		return (-2147483647 - 1);
	}
	mode = _controlfp(0, 0) & _MCW_RC;
	if (mode == _RC_DOWN) {
		return floor(value);
	}
	if (mode == _RC_UP) {
		return ceil(value);
	}
	if (mode == _RC_CHOP) {
		return value;
	}
	base = floor(value);
	result = base;
	fraction = (double) value - base;
	if (fraction > 0.5 || (fraction == 0.5 && (result & 1))) {
		++result;
	}
	return result;
}

extern float d3_ProjectionDist;
extern float d3_ViewportCenterY;

extern float d3_UnitAxisVectors[];
/* Inferred: transform, light and queue the Gold floor chunk's water mesh. */
/* ADDRESS: GOLD 0x004430c0 */
/* ADDRESS: GOLDDE 0x004430c0 */
void d3_PrepareFloorWaterBatch(char* floor, char* chunk)
{
	float base[3];
	float level, direction, alphaValue, channel, inverse;
	volatile float shade;
	double fog;
	unsigned int packed;
	char *vertex, *material, *face, *texture, *state, *heightBase, *lightBase;
	int* span;
	int* volatile cursor;
	int count, faces, n, mask, row, x, i, offset, sample, limit, rowOffset;
	volatile int conv;
	unsigned int temp;
	unsigned char light, alpha;
	unsigned int masked;
	int* convp;
	volatile float point[3];
	float height;

	if (!floor || !chunk || chunk[0x5e] == 0 || chunk[0x60] == 0) {
		return;
	}

	base[0] = *(float*) 0xfbbd00;
	base[1] = *(float*) 0xfbbd04;
	base[2] = *(float*) 0xfbbd08;
	d3_NormalizeVector(base);

	count = *(int*) (chunk + 0x14);
	vertex = *(char**) (chunk + 0x1c);
	n = *(int*) floor;
	heightBase = *(char**) (floor + 0x18);
	faces = *(int*) (chunk + 0x24);
	lightBase = *(char**) (floor + 0x1c);
	mask = *(int*) (floor + 0xc);
	span = *(int**) (chunk + 0x34);

	direction = *(float*) 0x5eb7ac - (float) fabs(
										 base[2] * *(float*) 0x5ebb7c + base[1] * *(float*) 0x5ebb78 +
										 base[0] * (*(float*) d3_UnitAxisVectors)
									 );

	cursor = span + 2;
	if (cursor[-1] >= 0) {
		do {
			temp = *(unsigned char*) (cursor + 2);
			material = ((D3_FLOOR_GOLD*) floor)->waterRegions.p + temp * (int) sizeof(D3_FLOOR_MATERIAL);
			row = cursor[-1];
			x = cursor[0];
			rowOffset = (row & mask) * n;

			base[0] = (float) row * *(float*) 0xfbb8e0 + *(float*) 0xfbbd30;
			base[1] = (float) row * *(float*) 0xfbb8e4 + *(float*) 0xfbbd34;
			base[2] = (float) row * *(float*) 0xfbb8e8 + *(float*) 0xfbbd38;

			base[0] = (float) x * *(float*) 0xfc0d50 + base[0];
			base[1] = (float) x * *(float*) 0xfc0d54 + base[1];
			base[2] = (float) x * *(float*) 0xfc0d58 + base[2];

			temp = ((D3_FLOOR_MATERIAL*) material)->brightness_base;
			level = direction * ((D3_FLOOR_MATERIAL*) material)->brightness_scale + (float) temp;

			if (x <= cursor[1]) {

				do {
					sample = (x & mask) + rowOffset;
					height = (float) (unsigned char) heightBase[sample];

					point[0] = height * *(float*) 0xfbbd00;
					point[1] = height * *(float*) 0xfbbd04;
					point[2] = height * *(float*) 0xfbbd08;
					point[0] = (((D3_FLOOR_MATERIAL*) material)->wave_output[(x & 3) + (row & 3) * 4][0]) + point[0];
					point[1] += ((D3_FLOOR_MATERIAL*) material)->wave_output[(x & 3) + (row & 3) * 4][1];
					point[2] += ((D3_FLOOR_MATERIAL*) material)->wave_output[(x & 3) + (row & 3) * 4][2];

					*(float*) (vertex) = base[0] + point[0];
					*(float*) (vertex + 4) = base[1] + point[1];
					*(float*) (vertex + 8) = base[2] + point[2];

					alphaValue = level + ((D3_FLOOR_MATERIAL*) material)->wave_output[(x & 3) + (row & 3) * 4][3];

					if (0.0f > alphaValue) {
						alphaValue = 0.0f;
					}
					else if (alphaValue > 255.0f) {
						alphaValue = 255.0f;
					}

					alpha = (unsigned char) (int) alphaValue;

					if ((material[0xa] & 1) != 0) {
						temp = alpha;
						packed = temp;
						packed |= temp << 8;
						packed |= temp << 16;
						*(unsigned int*) (vertex + 0x40) = packed;
					}
					else {
						light = (unsigned char) lightBase[sample];
						masked = light & 0x7f;
						shade = (float) (masked & 0xff) * 2.0f;

						if ((char) light < 0) {
							convp = &conv;
							channel = *(float*) 0xfbb860 * shade + *(float*) 0xfbbd20 + *(float*) 0xfbb880;
							*convp = channel;
							if (255 <= (*convp) - 1) {
								*convp = 255;
							}
							*(unsigned char*) (vertex + 0x42) = (unsigned char) *convp;

							channel = *(float*) 0xfbb864 * shade + *(float*) 0xfbbd24 + *(float*) 0xfbb884;
							*convp = channel;
							if (*convp > 255) {
								*convp = 255;
							}
							*(unsigned char*) (vertex + 0x41) = (unsigned char) *convp;

							channel = *(float*) 0xfbb868 * shade + *(float*) 0xfbbd28 + *(float*) 0xfbb888;
							*convp = channel;
							if (*convp > 255) {
								*convp = 255;
							}
							*(unsigned char*) (vertex + 0x40) = (unsigned char) *convp;
						}
						else {
							convp = &conv;
							channel = *(float*) 0xfbb860 * shade + *(float*) 0xfbbd20;
							*convp = channel;
							if (*convp > 255) {
								*convp = 255;
							}
							*(unsigned char*) (vertex + 0x42) = (unsigned char) *convp;

							channel = *(float*) 0xfbb864 * shade + *(float*) 0xfbbd24;
							*convp = channel;
							if (*convp > 255) {
								*convp = 255;
							}
							*(unsigned char*) (vertex + 0x41) = (unsigned char) *convp;

							channel = *(float*) 0xfbb868 * shade + *(float*) 0xfbbd28;
							*convp = channel;
							if (*convp > 255) {
								*convp = 255;
							}
							*(unsigned char*) (vertex + 0x40) = (unsigned char) *convp;
						}

						*(unsigned char*) (vertex + 0x43) = alpha;

						temp = *(unsigned int*) (vertex + 0x40);
						*(unsigned int*) (vertex + 0x44) = temp;
					}

					base[0] = *(float*) 0xfc0d50 + base[0];
					base[1] = *(float*) 0xfc0d54 + base[1];
					base[2] = *(float*) 0xfc0d58 + base[2];

					++x;
					vertex += 0x50;
				} while (x <= cursor[1]);
			}
			cursor += 5;
		} while (cursor[-1] >= 0);
	}

	d3_ClassifyMeshClipFlags(chunk[0x62], *(char**) (chunk + 0x1c), count, *(char**) (chunk + 0x2c), faces);

	state = (char*) 0xfc3020 + ((unsigned char) chunk[0x62] & 0x3f) * 0x68;

	if (d3_FogEnabled) {
		vertex = *(char**) (chunk + 0x1c);
		for (i = 0; i < count; ++i) {
			if ((unsigned char) vertex[0x4c] & 0x80) {
				inverse = *(float*) 0x5eb780 / *(float*) (vertex + 8);
				*(float*) (vertex + 0x10) = *(float*) vertex * d3_ProjectionDist * inverse + *(float*) 0xfe75fc;
				*(float*) (vertex + 0x14) = *(float*) (vertex + 4) * *(float*) 0xfc2944 * inverse + d3_ViewportCenterY;
				*(float*) (vertex + 0x1c) = inverse;

				*(volatile float*) 0xfc294c = *(float*) vertex * *(float*) vertex +
											  *(float*) (vertex + 4) * *(float*) (vertex + 4) +
											  *(float*) (vertex + 8) * *(float*) (vertex + 8);

				if (*(volatile float*) 0xfc294c > d3_FogStartSquared) {
					fog = (sqrt(*(volatile float*) 0xfc294c) - d3_FogStart) * d3_FogInvRange;
					if (fog > *(double*) 0x5eb978) {
						fog = 0.0;
					}
					else {
						fog = *(double*) 0x5eb978 - fog;
					}
				}
				else {
					fog = *(double*) 0x5eb978;
				}
				vertex[0x4f] = (unsigned char) (int) fog;
			}
			vertex += 0x50;
		}
	}
	else {
		vertex = *(char**) (chunk + 0x1c);
		for (i = 0; i < count; ++i) {
			if ((unsigned char) vertex[0x4c] & 0x80) {
				inverse = *(float*) 0x5eb780 / *(float*) (vertex + 8);
				*(float*) (vertex + 0x10) = *(float*) vertex * d3_ProjectionDist * inverse + *(float*) 0xfe75fc;
				*(float*) (vertex + 0x14) = *(float*) (vertex + 4) * *(float*) 0xfc2944 * inverse + d3_ViewportCenterY;
				*(float*) (vertex + 0x1c) = inverse;
			}
			vertex += 0x50;
		}
	}

	*(int*) 0xfc7b60 += faces;
	*(int*) 0xfe75b0 += count;
	*(int*) 0xfc2dc4 += count;

	limit = *(int*) 0xfe73f8 - *(int*) 0xfc2dcc;
	if (faces >= limit) {
		faces = limit;
	}

	face = *(char**) (chunk + 0x2c);

	for (i = 0; i < faces; ++i) {
		if ((unsigned char) face[0x24] & 0x80) {
			material =
				((D3_FLOOR_GOLD*) floor)->waterRegions.p + (unsigned char) face[0x25] * (int) sizeof(D3_FLOOR_MATERIAL);
			texture = (char*) ((D3_FLOOR_MATERIAL*) material)->active_texture;
			(*(int**) 0xfc2dc8)[1] = (int) face;

			if (texture) {
				(*(int**) 0xfc2dc8)[0] = ((int) (texture - *(char**) 0xfb9074) >> 7) + 1;
				*(int*) (texture + 0x54) = *(int*) GOLD_D3_TICK_ADDRESS;
			}
			else {
				(*(int**) 0xfc2dc8)[0] = 0;
			}

			*(char**) (face + 0x14) = texture;
			*(char**) (face + 0xc) = state;
			*(int*) (face + 0x1c) = *(int*) &((D3_FLOOR_MATERIAL*) material)->u_scroll;
			*(int*) (face + 0x20) = *(int*) &((D3_FLOOR_MATERIAL*) material)->v_scroll;
			offset = *(int*) 0xfc2dcc;
			cursor = *(int**) 0xfc2dc8;
			*(int**) 0xfc2dc8 = cursor + 2;
			*(int*) 0xfc2dcc = offset + 1;
		}
		face += 0x28;
	}
}
