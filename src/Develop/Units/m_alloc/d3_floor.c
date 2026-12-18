#include "Develop/DieGildeAddOn/command/command_status_queue.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/Units/m_alloc/d3_floor_spec.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <string.h>

typedef struct {
	unsigned int n;
	int x4;
	char p8[0x14];
	void* light;
	void* uvs;
	void* div0;
	void* div1;
	void* div2;
	char p30[0x70];
	char cells[8][8][0x1f4];
	char p7da0[0x294];
	unsigned char x8034;
	char p8035;
	unsigned char x8036;
	unsigned char x8037;
} Grid;

extern char str_empty[];
extern int vfs_RootDir;
extern char str_d3_fl_Floor[12];
extern char str_d3_fl_Height[13];
extern char str_d3_fl_Texture[14];
extern char str_d3_fl_Water_height[20];

void d3_InitializeGridCell(char* cell, int a, unsigned char b);
void d3_BuildFloorGeometry(void* g);

void vfs_BuildDirPath(int, int, char*);
unsigned char vfs_ReadBmpInfo(char*, int*, int*, int);
char vfs_LoadBmpBuffer(char*, unsigned char*, unsigned char*, int);
void d3_LoadFloorTexture(int*, char*, int);
void d3_InitFloorGrid(Grid*);
void d3_ReleaseRenderDeviceContext(int*);

#pragma optimize("y", off)

__inline static void fill0(char* dst, int size)
{
	char* d;
	int n;

	d = dst;
	n = size;
	/*
	 * TODO: replace this inline-asm fill with proper C once a spelling is
	 * found; no msvc6 C memset form emits the prelude
	 * (archived docs/codegen-walls.md section 6b).
	 */
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (d);
		int fill_len_ = (int) (n);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: zero (or, for the value variant, fill with the low byte of
	 * eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
	 * dwords, then the tail. Inputs: edi destination, ebx byte count. Clobbers
	 * eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees used.
	 * Asm because the original likely used an inline asm fill macro, and no
	 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, d           ; edi = destination
		mov ebx, n           ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L1         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L1:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
	/* clang-format on */
#endif
}

/* ADDRESS: GOLDTL 0x0043f6b0 */
/* ADDRESS: GOLDDETL 0x00438260 */
void d3_InitFloorGrid(Grid* g)
{
	int i;
	int j;

	g->x8034 = 0xff;
	g->div0 = m_alloc(g->n * g->n, "d3_fl:Divide0");
	g->div1 = m_alloc(g->n * g->n >> 2, "d3_fl:Divide1");
	g->div2 = m_alloc(g->n * g->n >> 4, "d3_fl:Divide2");
	g->light = m_alloc(g->n * g->n, "d3_fl:Light");
	if (g->uvs == 0) {
		g->uvs = m_alloc(g->n * g->n * 8, "d3fl:TexUVs");
	}
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			fill0(g->cells[i][j], 0x1f4);
			d3_InitializeGridCell(g->cells[i][j], g->x4, g->x8037 & 0xf);
		}
	}
	d3_BuildFloorGeometry(g);
	g->x8036 |= 1;
}

/* Load one terrain patch: derive the two file names under boden/, read the
 * height and texture maps, clone or load the water maps and build the patch
 * object the renderer indexes. */
__inline static void copy_43fa10(void* dst, const void* src, int size)
{
	void* d;
	const void* s;
	int n;
	n = size;
	s = src;
	d = dst;
#ifdef NOASM
	{
		char* copy_dst_ = (char*) (d);
		const char* copy_src_ = (const char*) (s);
		int copy_len_ = (int) (n);

		while (copy_len_-- > 0) {
			*copy_dst_++ = *copy_src_++;
		}
	}
#else
	/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
	 * destination boundary, then dwords, then the tail. Inputs: edi
	 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and edi;
	 * the compiler saves the ebx, esi and edi it sees used. Asm because the
	 * original likely used an inline asm copy macro, and no MSVC 6 memcpy
	 * spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, d           ; edi = destination
		mov esi, s           ; esi = source
		mov ebx, n           ; ebx = byte count
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L_copy     ; too short for the aligned path: do it all bytewise
		rep movsb            ; copy one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep movsd            ; copy four bytes at a time
	L_copy:
		add ecx, ebx         ; ecx = remaining bytes
		rep movsb            ; copy one byte at a time
	}
	/* clang-format on */
#endif
}

/* ADDRESS: GOLDTL 0x0043fa10 */
/* ADDRESS: GOLDDETL 0x00438580 */
int* d3_LoadFloorPatch(D3_FLOOR_SPEC* floorSpec)
{
#if defined(REBREW_GOLDDETL)
#define FLOOR_PATCH_VALUE(tl, de) (de)
#else
#define FLOOR_PATCH_VALUE(tl, de) (tl)
#endif
	char path[256];
	char prefix[256];
	char msg[256];
	int width;
	int height;
	int n;
	int i;
	int count;
	int minv;
	int maxv;
	int value;
	int* floor_patch;
	char* raw;
	void* dst;
	char* name;
	char* slot;
	int* cell;

	floor_patch = (int*) m_alloc(0x8038, str_d3_fl_Floor);
	raw = (char*) floor_patch;
	strcpy(raw + 0x7da4, (char*) floorSpec->height_map_basename);
	name = (char*) floorSpec->texture_map_basename;
	strcpy(raw + 0x7de4, name);
	*(unsigned char*) (raw + 0x8037) =
		(*(unsigned char*) (raw + 0x8037) ^ *(unsigned char*) FLOOR_PATCH_VALUE(0x6b8305, 0x661625)) & 0xf ^
		*(unsigned char*) (raw + 0x8037);
	if (floorSpec->height_map_data && floorSpec->grid_size > 0) {
		n = floorSpec->grid_size;
		*floor_patch = n;
		dst = m_alloc(n * n, str_d3_fl_Height);
		floor_patch[4] = (int) dst;
		copy_43fa10(dst, floorSpec->height_map_data, *floor_patch * *floor_patch);
	}
	else {
		vfs_BuildDirPath(
			FLOOR_PATCH_VALUE(d3_ObjectBasePathDir, *(int*) ((char*) cm_CommandStatusQueue + 0x319e8)),
			FLOOR_PATCH_VALUE(vfs_RootDir, *(int*) &vfs_RootDir),
			path
		);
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
			dst = m_alloc(width * width, str_d3_fl_Height);
			floor_patch[4] = (int) dst;
			vfs_LoadBmpBuffer(path, dst, 0, 5);
		}
		else {
			sprintf(msg, "Could not open HeightMap-File %s or HeightMap has wrong size!!!", path);
		}
	}
	n = *floor_patch;
	value = n - 1;
	floor_patch[2] = (n * n - 1) | value;
	((D3_FLOOR_TL*) floor_patch)->gridWrapMask = value;
	if (floorSpec->water_record_count.s32 > 0 && floorSpec->water_records) {
		if (floorSpec->water_height_map_data && floorSpec->grid_size > 0) {
			dst = m_alloc(*floor_patch * *floor_patch, str_d3_fl_Water_height);
			floor_patch[6] = (int) dst;
			copy_43fa10(dst, floorSpec->water_height_map_data, *floor_patch * *floor_patch);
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
				dst = m_alloc(*floor_patch * *floor_patch, str_d3_fl_Water_height);
				floor_patch[6] = (int) dst;
				vfs_LoadBmpBuffer(path, dst, 0, 5);
			}
			else {
				sprintf(msg, "Could not open WaterMap-File %s or WaterMap has wrong size!!!", path);
			}
		}
		*(unsigned char*) (raw + 0x8035) = floorSpec->water_record_count.u8;
		dst = m_alloc(
			(unsigned int) *(unsigned char*) (raw + 0x8035) * 0x158,
			(char*) FLOOR_PATCH_VALUE(0x67a88c, 0x62546c)
		);
		floor_patch[0x1f68] = (int) dst;
		copy_43fa10(dst, floorSpec->water_records, (unsigned int) *(unsigned char*) (raw + 0x8035) * 0x158);
	}
	cell = (int*) floorSpec;
	if (((D3_FLOOR_SPEC*) cell)->texture_map_data && ((D3_FLOOR_SPEC*) cell)->grid_size > 0) {
		dst = m_alloc(*floor_patch * *floor_patch, str_d3_fl_Texture);
		floor_patch[5] = (int) dst;
		copy_43fa10(dst, ((D3_FLOOR_SPEC*) cell)->texture_map_data, *floor_patch * *floor_patch);
		i = 0;
	}
	else {
		{
			int j = 0;
			do {
				path[j] = prefix[j];
			} while (prefix[j++]);
		}
		strcat(path, name);
		strcat(path, ".bmp");
		if (vfs_ReadBmpInfo(path, &width, &height, i) && width == height && width == *floor_patch) {
			dst = m_alloc(*floor_patch * *floor_patch, str_d3_fl_Texture);
			floor_patch[5] = (int) dst;
			vfs_LoadBmpBuffer(path, dst, (unsigned char*) i, 5);
		}
		else {
			sprintf(msg, "Could not open Texture-Information-File %s or Texture-Information has wrong size!!!", path);
		}
	}
	if (floor_patch[5] == i || floor_patch[4] == i) {
		d3_ReleaseRenderDeviceContext(floor_patch);
		return 0;
	}
	slot = ((D3_FLOOR_TL*) raw)->textureNames;
	count = 8;
	*(float*) (raw + 0x50) =
		(float) (-*floor_patch) * floorSpec->horizontal_cell_size * FLOOR_PATCH_VALUE(flt_0_5, *(float*) &flt_0_5);
	*(float*) (raw + 0x54) = floorSpec->height_unit_scale * -64.0f;
	*(float*) (raw + 0x58) =
		(float) *floor_patch * floorSpec->horizontal_cell_size * FLOOR_PATCH_VALUE(flt_0_5, *(float*) &flt_0_5);
	*(float*) (raw + 0x60) = floorSpec->horizontal_cell_size;
	*(int*) (raw + 0x64) = i;
	*(int*) (raw + 0x68) = i;
	*(int*) (raw + 0x70) = i;
	*(int*) (raw + 0x74) = i;
	*(float*) (raw + 0x78) = -floorSpec->horizontal_cell_size;
	*(int*) (raw + 0x80) = i;
	floor_patch[1] = *floor_patch / 8;
	value = ((D3_FLOOR_TL*) raw)->renderFlags & 0xe1;
	*(int*) (raw + 0x88) = i;
	*(float*) (raw + 0x84) = floorSpec->height_unit_scale;
	*(float*) (raw + 0x8024) = 20.0f;
	*(float*) (raw + 0x8028) = 40.0f;
	((D3_FLOOR_TL*) raw)->renderFlags = value;
	name = ((char*) floorSpec) + 0xa4;
	do {
		*slot = FLOOR_PATCH_VALUE(str_empty[0], *(char*) str_empty);
		if (name && *name) {
			d3_LoadFloorTexture(floor_patch, name, -1);
		}
		slot += 0x40;
		name += 0x40;
		count--;
	} while (count);
	count = *floor_patch * *floor_patch;
	minv = 0xff;
	maxv = 0;
	i = 0;
	if (count > 0) {
		do {
			value = *(unsigned char*) (floor_patch[5] + i);
			if (maxv <= value) {
				maxv = value;
			}
			if (minv >= value) {
				minv = value;
			}
			i++;
		} while (i < count);
	}
	n = 0;
	if (count > 0) {
		do {
			*(unsigned char*) (floor_patch[5] + n) = *(unsigned char*) (floor_patch[5] + n) - (char) minv;
			n++;
		} while (n < *floor_patch * *floor_patch);
	}
	d3_InitFloorGrid((Grid*) floor_patch);
	return floor_patch;
#undef FLOOR_PATCH_VALUE
}
