#include "Develop/Units/d3/d3_float_to_int.h"
#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_floor_material.h"
#include "Develop/Units/d3/d3_floor_spec.h"
#include "Develop/Units/d3/d3_gold_cache_views.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/vfs/vfs.h"
extern char str_empty[];
extern const char d3_FloorMipmapPrefixes[3][11];
extern unsigned char d3_FloorRenderModeFlags;
extern float d3_FogInvRange;
extern float d3_FogStart;
extern float d3_FogStartSquared;
extern void* d3_ObjectBasePathDir;
extern void* vfs_RootDir;

void m_FreeTracked(void*);
/* ADDRESS: GOLD 0x00442210 */
/* ADDRESS: GOLDDE 0x00442210 */
int d3_ReloadFloorTextureSlot(char* p, int a, int b)
{
	void** slot;
	int count, result;
	((D3_FLOOR_GOLD*) p)->textureNames[b * 64] = str_empty[0];
	slot = (void**) (p + 0x30 + b * 4);
	count = 3;
	do {
		if (*slot) {
			m_FreeTracked(*slot);
			*slot = 0;
		}
		slot += 8;
	} while (--count);
	result = d3_LoadFloorTextureMipmaps(p, (char*) a, b);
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
			strcat(path, (char*) (((int) d3_FloorMipmapPrefixes) + level * 11));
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
		(*(unsigned char*) &((D3_FLOOR_GOLD*) raw)->chunkRenderModeFlags ^ d3_FloorRenderModeFlags) & 0xf ^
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
		strcat(path, "boden/");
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
			strcat(path, "_w.bmp");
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
		*texture_basename_or_layer_cursor = str_empty[0];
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

float d3_FloorOrigin[4];
float d3_FloorAxisX[4];
float d3_FloorAxisY[4];
float d3_FloorAxisZ[4];
D3_FLOOR_BOX_VERTEX d3_FloorBoxVertices[8];
float d3_FloorAmbient[4];
float d3_FloorHighlight[4];
float d3_FloorLight[4];
unsigned char d3_FloorNoise[256][256];
D3_FLOOR_FACE_UV d3_FloorTileUvs[64][4];

/* Inferred Gold layout: eight projected floor-chunk box corners. */
/* ADDRESS: GOLD 0x00442ac0 */
/* ADDRESS: GOLDDE 0x00442ac0 */
float* d3_BuildFloorChunkBounds(char* floor, char* chunk, int gridX, int gridY)
{
	int n;
	float fx0, fx1, fy0, fy1, z;
	float edge[4];
	float base[4];
	n = *(int*) (floor + 4);
	fx0 = (float) (n * gridX);
	fx1 = (float) ((gridX + 1) * n);
	fy0 = (float) (gridY * n);
	fy1 = (float) ((gridY + 1) * n);
	z = (float) *(unsigned char*) (chunk + 0x5c);
	edge[0] = (d3_FloorAxisX[0] * fx0) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx0) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx0) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy0) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy0) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy0) + edge[2];
	d3_FloorBoxVertices[0].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[0].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[0].z = (d3_FloorAxisZ[2] * z) + base[2];
	edge[0] = (d3_FloorAxisX[0] * fx1) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx1) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx1) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy0) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy0) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy0) + edge[2];
	d3_FloorBoxVertices[1].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[1].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[1].z = (d3_FloorAxisZ[2] * z) + base[2];
	edge[0] = (d3_FloorAxisX[0] * fx1) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx1) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx1) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy1) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy1) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy1) + edge[2];
	d3_FloorBoxVertices[2].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[2].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[2].z = (d3_FloorAxisZ[2] * z) + base[2];
	edge[0] = (d3_FloorAxisX[0] * fx0) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx0) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx0) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy1) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy1) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy1) + edge[2];
	d3_FloorBoxVertices[3].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[3].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[3].z = (d3_FloorAxisZ[2] * z) + base[2];
	z = (float) *(unsigned char*) (floor + 0x13d + (gridX + gridY * 8) * 100);
	edge[0] = (d3_FloorAxisX[0] * fx0) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx0) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx0) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy0) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy0) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy0) + edge[2];
	d3_FloorBoxVertices[4].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[4].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[4].z = (d3_FloorAxisZ[2] * z) + base[2];
	edge[0] = (d3_FloorAxisX[0] * fx1) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx1) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx1) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy0) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy0) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy0) + edge[2];
	d3_FloorBoxVertices[5].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[5].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[5].z = (d3_FloorAxisZ[2] * z) + base[2];
	edge[0] = (d3_FloorAxisX[0] * fx1) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx1) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx1) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy1) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy1) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy1) + edge[2];
	d3_FloorBoxVertices[6].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[6].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[6].z = (d3_FloorAxisZ[2] * z) + base[2];
	edge[0] = (d3_FloorAxisX[0] * fx0) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx0) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx0) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy1) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy1) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy1) + edge[2];
	d3_FloorBoxVertices[7].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[7].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[7].z = (d3_FloorAxisZ[2] * z) + base[2];
	return &d3_FloorBoxVertices[0].x;
}

#include "Develop/Units/d3/client_scene_resources.h"

#include <math.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern float d3_UnitAxisVectors[3];
extern D3_CLIP_PLANE_SET d3_FrustumPlaneSets[64];
extern volatile float g_fc294c;
extern int* g_fc2dc8;
extern int g_fc2dcc;
extern int g_fc2dc4;
extern int g_fc7b60;
extern int g_fe75b0;
extern int g_fe73f8;

/* Inferred: transform, light and queue the Gold floor chunk's water mesh. */
/* ADDRESS: GOLD 0x004430c0 */
/* ADDRESS: GOLDDE 0x004430c0 */
void d3_PrepareFloorWaterBatch(D3_FLOOR_GOLD* floor, D3_FLOOR_CHUNK* chunk)
{
	float offset[4];
	float position[4];
	float scale;
	float brightness;
	float level;
	float intensity;
	float inverse;
	double fog;
	double along;
	int side;
	int mask;
	int count;
	int face_count;
	int row_cell;
	int cell;
	int row;
	int x;
	int y;
	int first;
	int i;
	int limit;
	int channel;
	unsigned char* heights;
	unsigned char* lights;
	unsigned char light;
	unsigned char alpha;
	char* texture;
	D3_FLOOR_WATER_ROW* water;
	D3_FLOOR_MATERIAL* material;
	D3_FLOOR_VERTEX* vertex;
	D3_FLOOR_FACE* face;
	D3_CLIP_PLANE_SET* clip_planes;

	if (floor == 0 || chunk == 0 || chunk->step == 0 || chunk->has_water == 0) {
		return;
	}
	offset[0] = d3_FloorAxisZ[0];
	offset[1] = d3_FloorAxisZ[1];
	offset[2] = d3_FloorAxisZ[2];
	d3_NormalizeVector(offset);
	side = floor->heightGridSide.s32;
	mask = floor->gridWrapMask;
	heights = floor->waterHeightMap.up;
	lights = floor->lightMask.up;
	count = chunk->water_vertex_count;
	face_count = chunk->water_face_count;
	vertex = chunk->water_vertices;
	brightness = 0.5f - (float) fabs(
							offset[0] * d3_UnitAxisVectors[0] + offset[1] * d3_UnitAxisVectors[1] +
							offset[2] * d3_UnitAxisVectors[2]
						);
	for (water = chunk->water_rows; water->row >= 0; water++) {
		y = water->row;
		row_cell = (y & mask) * side;
		along = y;
		position[0] = (float) (along * d3_FloorAxisY[0]) + d3_FloorOrigin[0];
		position[1] = (float) (along * d3_FloorAxisY[1]) + d3_FloorOrigin[1];
		position[2] = (float) (along * d3_FloorAxisY[2]) + d3_FloorOrigin[2];
		scale = (float) water->first;
		position[0] += scale * d3_FloorAxisX[0];
		position[1] += scale * d3_FloorAxisX[1];
		position[2] += scale * d3_FloorAxisX[2];
		material = (D3_FLOOR_MATERIAL*) floor->waterRegions.p + water->material;
		level = brightness * material->brightness_scale + material->brightness_base;
		row = y & 3;
		for (x = water->first; x <= water->last; x++, vertex++) {
			cell = (x & mask) + row_cell;
			scale = (float) heights[cell];
			offset[0] = scale * d3_FloorAxisZ[0];
			offset[1] = scale * d3_FloorAxisZ[1];
			offset[2] = scale * d3_FloorAxisZ[2];
			offset[0] = offset[0] + material->wave_output[row * 4 + (x & 3)][0];
			offset[1] = offset[1] + material->wave_output[row * 4 + (x & 3)][1];
			offset[2] = offset[2] + material->wave_output[row * 4 + (x & 3)][2];
			vertex->x = position[0] + offset[0];
			vertex->y = position[1] + offset[1];
			vertex->z = position[2] + offset[2];
			alpha = (unsigned char) MIN(255.0f, MAX(0.0f, level + material->wave_output[row * 4 + (x & 3)][3]));
			if (material->water_render_flags & 1) {
				vertex->diffuse.color = (alpha << 16) | (alpha << 8) | alpha;
			}
			else {
				light = lights[cell];
				intensity = (float) (unsigned char) (light & 0x7f) * 2.0f;
				if (light & 0x80) {
					LIGHT_CHANNEL(
						vertex->diffuse.c.red,
						intensity * d3_FloorLight[0] + d3_FloorHighlight[0] + d3_FloorAmbient[0]
					);
					LIGHT_CHANNEL(
						vertex->diffuse.c.green,
						intensity * d3_FloorLight[1] + d3_FloorHighlight[1] + d3_FloorAmbient[1]
					);
					LIGHT_CHANNEL(
						vertex->diffuse.c.blue,
						intensity * d3_FloorLight[2] + d3_FloorHighlight[2] + d3_FloorAmbient[2]
					);
				}
				else {
					LIGHT_CHANNEL(vertex->diffuse.c.red, intensity * d3_FloorLight[0] + d3_FloorAmbient[0]);
					LIGHT_CHANNEL(vertex->diffuse.c.green, intensity * d3_FloorLight[1] + d3_FloorAmbient[1]);
					LIGHT_CHANNEL(vertex->diffuse.c.blue, intensity * d3_FloorLight[2] + d3_FloorAmbient[2]);
				}
				vertex->diffuse.c.alpha = alpha;
				vertex->specular = vertex->diffuse.color;
			}
			position[0] = position[0] + d3_FloorAxisX[0];
			position[1] = position[1] + d3_FloorAxisX[1];
			position[2] = position[2] + d3_FloorAxisX[2];
		}
	}
	d3_ClassifyMeshClipFlags(
		chunk->clip_mask,
		(char*) chunk->water_vertices,
		count,
		(char*) chunk->water_faces,
		face_count
	);
	clip_planes = &d3_FrustumPlaneSets[chunk->clip_mask & 0x3f];
	if (d3_FogEnabled) {
		vertex = chunk->water_vertices;
		for (i = 0; i < count; i++, vertex++) {
			if (vertex->flags & 0x80) {
				inverse = 1.0f / vertex->z;
				vertex->screen_x = inverse * (vertex->x * d3_ProjectionDist) + d3_ViewportCenterX;
				vertex->screen_y = inverse * (vertex->y * d3_ProjectionScaleY) + d3_ViewportCenterY;
				vertex->inverse_z = inverse;
				fog = vertex->z;
				scale = vertex->y;
				intensity = vertex->x;
				g_fc294c = intensity * intensity + scale * scale + fog * fog;
				if (g_fc294c > d3_FogStartSquared) {
					fog = (sqrt(g_fc294c) - d3_FogStart) * d3_FogInvRange;
					if (255.0 < fog) {
						fog = 255.0;
					}
					fog = 255.0 - fog;
				}
				else {
					fog = 255.0;
				}
				vertex->fog = (unsigned char) fog;
			}
		}
	}
	else {
		vertex = chunk->water_vertices;
		for (i = 0; i < count; i++, vertex++) {
			if (vertex->flags & 0x80) {
				inverse = 1.0f / vertex->z;
				vertex->screen_x = inverse * (vertex->x * d3_ProjectionDist) + d3_ViewportCenterX;
				vertex->screen_y = inverse * (vertex->y * d3_ProjectionScaleY) + d3_ViewportCenterY;
				vertex->inverse_z = inverse;
			}
		}
	}
	g_fc7b60 += face_count;
	g_fc2dc4 += count;
	g_fe75b0 += count;
	limit = MIN(face_count, g_fe73f8 - g_fc2dcc);
	face = chunk->water_faces;
	for (i = 0; i < limit; i++, face++) {
		if (face->flags & 0x80) {
			material = (D3_FLOOR_MATERIAL*) floor->waterRegions.p + face->material;
			texture = (char*) material->active_texture;
			g_fc2dc8[1] = (int) face;
			if (texture != 0) {
				g_fc2dc8[0] = ((SCENE_RESOURCE*) texture - d3_TextureBank) + 1;
				*(unsigned int*) (texture + 0x54) = d3_CurrentTick;
			}
			else {
				g_fc2dc8[0] = 0;
			}
			face->texture = texture;
			face->clip_planes = clip_planes;
			face->u_scroll = material->u_scroll;
			face->v_scroll = material->v_scroll;
			g_fc2dc8 += 2;
			g_fc2dcc++;
		}
	}
}
