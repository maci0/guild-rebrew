#include "Develop/DieGildeAddOn/command/command_status_queue.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_floor_spec.h"
#include "Develop/Units/d3/d3_floor_tl.h"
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

extern unsigned char d3_FloorMipmapEnabled;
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
int * d3_LoadFloorPatch(void* floorSpecArg)
{
#if defined(REBREW_GOLDDETL)
#define FLOOR_PATCH_VALUE(tl, de) (de)
#else
#define FLOOR_PATCH_VALUE(tl, de) (tl)
#endif
	typedef struct {
		int x;
		int y;
	} FloorMask;
	char path[256];
	char prefix[256];
	char msg[256];
	int width;
	int height;
	int n;
	int i;
	int minv;
	int maxv;
	int value;
	int* floor_patch;
	char* raw;
	void* dst;
	char* name;
	char* slot;
	FloorMask* mask;

	floor_patch = (int*) m_alloc(0x8038, str_d3_fl_Floor);
	raw = (char*) floor_patch;
	strcpy(raw + 0x7da4, (char*) ((D3_FLOOR_SPEC*) floorSpecArg)->height_map_basename);
	strcpy(raw + 0x7de4, (char*) ((D3_FLOOR_SPEC*) floorSpecArg)->texture_map_basename);
	((struct {
		unsigned char lo : 4;
		unsigned char hi : 4;
	}*) (raw + 0x8037))
		->lo = FLOOR_PATCH_VALUE((&d3_FloorMipmapEnabled)[1], *(unsigned char*) 0x661625);
	if (((D3_FLOOR_SPEC*) floorSpecArg)->height_map_data && ((D3_FLOOR_SPEC*) floorSpecArg)->grid_size > 0) {
		n = ((D3_FLOOR_SPEC*) floorSpecArg)->grid_size;
		*floor_patch = n;
		dst = m_alloc(n * n, str_d3_fl_Height);
		floor_patch[4] = (int) dst;
		copy_43fa10(dst, ((D3_FLOOR_SPEC*) floorSpecArg)->height_map_data, *floor_patch * *floor_patch);
	}
	else {
		vfs_BuildDirPath(
			FLOOR_PATCH_VALUE(d3_ObjectBasePathDir, *(int*) ((char*) cm_CommandStatusQueue + 0x319e8)),
			FLOOR_PATCH_VALUE(vfs_RootDir, *(int*) &vfs_RootDir),
			path
		);
		strcat(path, "boden/");
		{
			n = 0;
			do {
				prefix[n] = path[n];
			} while (path[n++]);
		}
		strcat(path, (char*) ((D3_FLOOR_SPEC*) floorSpecArg)->height_map_basename);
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
	mask = (FloorMask*) (raw + 8);
	mask->x = (*floor_patch * *floor_patch - 1) | (*floor_patch - 1);
	mask->y = mask[-1].x - 1;
	if (((D3_FLOOR_SPEC*) floorSpecArg)->water_record_count.s32 > 0 && ((D3_FLOOR_SPEC*) floorSpecArg)->water_records) {
		if (((D3_FLOOR_SPEC*) floorSpecArg)->water_height_map_data && ((D3_FLOOR_SPEC*) floorSpecArg)->grid_size > 0) {
			dst = m_alloc(*floor_patch * *floor_patch, str_d3_fl_Water_height);
			floor_patch[6] = (int) dst;
			copy_43fa10(dst, ((D3_FLOOR_SPEC*) floorSpecArg)->water_height_map_data, *floor_patch * *floor_patch);
		}
		else {
			{
				n = 0;
				do {
					path[n] = prefix[n];
				} while (prefix[n++]);
			}
			strcat(path, (char*) ((D3_FLOOR_SPEC*) floorSpecArg)->height_map_basename);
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
		*(unsigned char*) (raw + 0x8035) = ((D3_FLOOR_SPEC*) floorSpecArg)->water_record_count.u8;
		dst = m_alloc(
			(unsigned int) *(unsigned char*) (raw + 0x8035) * 0x158,
			(char*) FLOOR_PATCH_VALUE(0x67a88c, 0x62546c)
		);
		floor_patch[0x1f68] = (int) dst;
		copy_43fa10(dst, ((D3_FLOOR_SPEC*) floorSpecArg)->water_records, (unsigned int) *(unsigned char*) (raw + 0x8035) * 0x158);
	}
	if (((D3_FLOOR_SPEC*) floorSpecArg)->texture_map_data && ((D3_FLOOR_SPEC*) floorSpecArg)->grid_size > 0) {
		dst = m_alloc(*floor_patch * *floor_patch, str_d3_fl_Texture);
		floor_patch[5] = (int) dst;
		copy_43fa10(dst, ((D3_FLOOR_SPEC*) floorSpecArg)->texture_map_data, *floor_patch * *floor_patch);
	}
	else {
		{
			n = 0;
			do {
				path[n] = prefix[n];
			} while (prefix[n++]);
		}
		strcat(path, (char*) ((D3_FLOOR_SPEC*) floorSpecArg)->texture_map_basename);
		strcat(path, ".bmp");
		if (vfs_ReadBmpInfo(path, &width, &height, 0)&& width == height && width == *floor_patch) {
			dst = m_alloc(*floor_patch * *floor_patch, str_d3_fl_Texture);
			floor_patch[5] = (int) dst;
			vfs_LoadBmpBuffer(path, dst, 0, 5);
		}
		else {
			sprintf(msg, "Could not open Texture-Information-File %s or Texture-Information has wrong size!!!", path);
		}
	}
	if (floor_patch[5] == 0 || floor_patch[4] == 0) {
		d3_ReleaseRenderDeviceContext(floor_patch);
		return 0;
	}
	i = 0;
#define m ((float(*)[4])((float*) floor_patch + 0x14 + i))
	m[0][0] =
		(float) (-*floor_patch) * ((D3_FLOOR_SPEC*) floorSpecArg)->horizontal_cell_size * FLOOR_PATCH_VALUE(0.5f, *(float*) &flt_0_5);
	m[0][1] = ((D3_FLOOR_SPEC*) floorSpecArg)->height_unit_scale * -64.0f;
	m[0][2] =
		(float) *floor_patch * ((D3_FLOOR_SPEC*) floorSpecArg)->horizontal_cell_size * FLOOR_PATCH_VALUE(0.5f, *(float*) &flt_0_5);
	{
		float cell = ((D3_FLOOR_SPEC*) floorSpecArg)->horizontal_cell_size;
		m[1][0] = cell;
	}
	m[1][1] = 0.0f;
	m[1][2] = 0.0f;
	m[2][0] = 0.0f;
	m[2][1] = 0.0f;
	m[2][2] = -((D3_FLOOR_SPEC*) floorSpecArg)->horizontal_cell_size;
	m[3][0] = 0.0f;
	{
		float scale = ((D3_FLOOR_SPEC*) floorSpecArg)->height_unit_scale;
		m[3][1] = scale;
	}
	m[3][2] = 0.0f;
#undef m
	floor_patch[i + 1] = floor_patch[i] / 8;
	*(float*) ((char*) (floor_patch + i) + 0x8024) = 20.0f;
	*(float*) ((char*) (floor_patch + i) + 0x8028) = 40.0f;
	((D3_FLOOR_TL*) (floor_patch + i))->renderFlags &= 0xe1;
	name = (char*) ((D3_FLOOR_SPEC*) floorSpecArg) + 0xa4;
	for (i = 0; i < 8; i++, name += 0x40) {
		slot = ((D3_FLOOR_TL*) raw)->textureNames + i * 0x40;
		*slot = FLOOR_PATCH_VALUE(str_empty[0], *(char*) str_empty);
		if (name && *name) {
			d3_LoadFloorTexture(floor_patch, name, -1);
		}
	}
	minv = 0xff;
	maxv = 0;
	for (i = 0; i < *floor_patch * *floor_patch; i++) {
		value = ((unsigned char*) floor_patch[5])[i];
		if (maxv <= value) {
			maxv = value;
		}
		if (minv >= value) {
			minv = value;
		}
	}
	for (n = 0; n < *floor_patch * *floor_patch; n++) {
		((unsigned char*) n)[floor_patch[5]] = ((unsigned char*) n)[floor_patch[5]] - (char) minv;
	}
	d3_InitFloorGrid((Grid*) floor_patch);
	return floor_patch;
#undef FLOOR_PATCH_VALUE
}
