/* Textures: the texture bank, its animation groups and, in Gold, the surface cache and the
 * palettes of the software renderer. Attested file name.
 *
 * Block fill: several functions zero ebx bytes at edi, bytewise up to a 4-byte boundary, then
 * dwords, then the tail. The operands are homed locals. Asm because the original likely used an
 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
 * (docs/handwritten-asm.md). */
/* clang-format off */
#include <ctype.h>
#include "Units/d3/d3_storage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Units/d3/d3_texture_formats.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/vfs/vfs.h"
/* clang-format on */

typedef struct TEXTURE_COM TEXTURE_COM;
typedef struct TEXTURE_COM_VTBL {
	void* slots0[2];
	unsigned long(__stdcall* Release)(TEXTURE_COM* self);
	void* slots3[28];
	int(__stdcall* SetPalette)(TEXTURE_COM* self, void* palette);
} TEXTURE_COM_VTBL;
struct TEXTURE_COM {
	TEXTURE_COM_VTBL* vtbl;
};

typedef struct D3_TEXTURE_STYLE {
	unsigned char alpha;
	unsigned char color_byte;
	unsigned char color_key_enabled : 1;
	unsigned char force_full_resolution : 1;
	unsigned char keep_group : 1; /* a later frame of an animation */
	unsigned char bits3 : 5;
	unsigned char d;
} D3_TEXTURE_STYLE;
/* SIZE 0x4 */

/* One slot of the texture bank. An alias shares the texture of slot source; for other textures
 * source is the coordinate mask. The frames of an animation have the same animation_id. */
typedef struct D3_TEXTURE {
	char name[0x40]; /* first character '*': no file */
	int reference_count;
#ifdef REBREW_GOLD
	unsigned char* pixels; /* 8-bit pixels of the software renderer */
	unsigned int palette;
#endif
	int source;
	int animation_id;
#ifdef REBREW_GOLD
	int x54;
	int x58;
#endif
	struct D3_TEXTURE* cloned_from;
#ifdef REBREW_GOLD
	TEXTURE_COM* surface;
#endif
	TEXTURE_COM* handle;
	unsigned char load_flag_bit_0 : 1;
	unsigned char is_alias : 1;
#ifdef REBREW_GOLD
	unsigned char alpha_format : 1;
#endif
	unsigned char no_mip_levels : 1;
	unsigned char load_flag_bit_1 : 1;
	unsigned char style_condition_bit : 1;
	unsigned char disable_mip_skip : 1;
	unsigned char : 0;
	unsigned char high_control_bits : 5;
	unsigned char : 0;
	unsigned char frame_delay_control : 5;
	unsigned char : 0;
	char pad_control;
	union {
		unsigned int key;
		D3_TEXTURE_STYLE bits;
	} style;
	union {
		int all;
		struct {
			unsigned char count;
			unsigned char index;
			unsigned char rate : 4;
		} frame;
	} animation;
#ifndef REBREW_GOLD
	int format;
#endif
	int width;
	int source_width;
#ifdef REBREW_GOLD
	unsigned char bits;
	unsigned char source_bits;
	char pad_bits[2];
#else
	unsigned int repeated_color_byte;
#endif
} D3_TEXTURE;
/* SIZE 0x80 (Gold), 0x70 (T&L) */

int d3_DefaultMipLevels = 8;
static const float d3_TextureScrollSpeeds[15] = {
	0.000033333334f,
	0.00006666667f,
	0.000100000005f,
	0.00013333333f,
	0.00016666668f,
	0.00023333333f,
	0.00029999999f,
	0.00004f,
	0.000050000002f,
	0.00063333334f,
	0.00080000004f,
	0.0009666667f,
	0.0011666667f,
	0.0014f,
	0.0016666666f
};
/* Milliseconds a frame lasts, by animation rate minus one. */
const unsigned int d3_TextureFramePeriods[10] = {15, 13, 11, 9, 8, 7, 5, 3, 2, 1};
static char d3_ResolvedTexturePathBuf[256];
static int d3_TextureReloadResetState = 0;
int d3_TextureUnused = 0; /* 4 bytes no code names */

D3_TEXTURE* d3_TextureBank;
TS_TEXTURE_GLOBALS ts_texture_Globals;
D3_TEX_STATUSDATA d3_tex_StatusData;

extern volatile int gm_GameTicks;
extern unsigned char d3_TextureMipSkip;

int vfs_ResolvePath(int path, int root, int a3, int a4);
struct VFS_DIR* vfs_FindPathNode(char* path, struct VFS_DIR* root);

void d3_ReleaseTexture(D3_TEXTURE* texture);
D3_TEXTURE* d3_LoadOrReuseTexture(char* name, D3_TEXTURE_STYLE style, unsigned int flags, unsigned int control);

#ifdef REBREW_GOLD

extern int dd_ComResult;
#define RELEASE_INTERFACE(object) dd_ComResult = (object)->vtbl->Release(object)

/* A palette of up to 256 colours, its 16-bit shade table and the number of colours still free. */
typedef struct D3_PALETTE {
	unsigned short* shades;
	unsigned char rgb[256][3];
	unsigned int free;
} D3_PALETTE;
/* SIZE 0x308 */

/* A released surface that a new texture of the same size and format can take over. */
typedef struct SURFACE_CACHE_SLOT {
	TEXTURE_COM* surface;
	TEXTURE_COM* handle;
	unsigned int width; /* 0: free */
	unsigned int tick;
	unsigned char alpha_format;
	unsigned char no_mip_levels;
	char pad12[2];
} SURFACE_CACHE_SLOT;
/* SIZE 0x14 */

SURFACE_CACHE_SLOT* d3_SurfaceCacheSlots = 0;
unsigned int d3_HiColorTextureCapacity;
unsigned int d3_SurfaceCacheUsed;
unsigned int d3_SurfaceCacheCapacity;
D3_PALETTE* d3_HiColorTextureBank;
unsigned int d3_HiColorTextureCount;
int d3_SurfaceCacheCursor;

extern unsigned char d3_HardwareRendering; /* hardware rendering */
extern unsigned int d3_CurrentTick;

unsigned int d2_PackColorForPixelFormat(unsigned char r, unsigned char g, unsigned char b);
void d3d_CreateSquareTexture(
	unsigned int size,
	D3D_PIXEL_FORMAT* format,
	TEXTURE_COM** surface,
	TEXTURE_COM** texture,
	unsigned int paletteCount,
	unsigned char* rgb,
	unsigned int requestedLevels
);
void d3d_SetTexturePaletteAndColorKey(unsigned int* desc, TEXTURE_COM* surface, unsigned int count, unsigned char* rgb);
void d3d_LoadTextureResources(
	char* path,
	D3D_PIXEL_FORMAT* format,
	TEXTURE_COM** surface,
	TEXTURE_COM** texture,
	unsigned int mip_levels,
	unsigned int width,
	unsigned int height,
	unsigned int source_bits
);

void d3_AllocTextureSurface(D3_TEXTURE* texture, unsigned int paletteCount, unsigned char* rgb);

/* ADDRESS: GOLD 0x0045f600 */
/* ADDRESS: GOLDDE 0x0045f610 */
void d3_InitSurfaceCache(unsigned int capacity)
{
	unsigned int zero;

	zero = 0;
	d3_SurfaceCacheCapacity = capacity;
	d3_SurfaceCacheCursor = zero;
	d3_SurfaceCacheUsed = zero;
	if (capacity > zero) {
		d3_SurfaceCacheSlots = m_alloc(capacity * sizeof(SURFACE_CACHE_SLOT), "d3_ts:SurfaceCache");
	}
	else {
		d3_SurfaceCacheSlots = (SURFACE_CACHE_SLOT*) zero;
	}
}

/* ADDRESS: GOLD 0x0045f640 */
/* ADDRESS: GOLDDE 0x0045f650 */
void d3_ShutdownSurfaceCache(void)
{
	unsigned int slot_index;
	SURFACE_CACHE_SLOT* slot;

	if (d3_SurfaceCacheSlots == 0) {
		d3_SurfaceCacheCapacity = 0;
		d3_SurfaceCacheUsed = 0;
		return;
	}
	slot = d3_SurfaceCacheSlots;
	for (slot_index = 0; slot_index < d3_SurfaceCacheCapacity; slot_index++, slot++) {
		if (slot->width > 0) {
			if (slot->handle != 0) {
				RELEASE_INTERFACE(slot->handle);
				slot->handle = 0;
			}
			if (slot->surface != 0) {
				RELEASE_INTERFACE(slot->surface);
				slot->surface = 0;
			}
			slot->width = 0;
		}
	}
	m_FreeTracked(d3_SurfaceCacheSlots);
	d3_SurfaceCacheSlots = 0;
	d3_SurfaceCacheCapacity = 0;
	d3_SurfaceCacheUsed = 0;
}

/* ADDRESS: GOLDDE 0x0045f6d0 */
void d3_StoreSurfaceCacheSlot(SURFACE_CACHE_SLOT* slot, D3_TEXTURE* texture)
{
	TEXTURE_COM* surface;

	if (slot->width > 0) {
		if (slot->handle != 0) {
			RELEASE_INTERFACE(slot->handle);
			slot->handle = 0;
		}
		if (slot->surface != 0) {
			RELEASE_INTERFACE(slot->surface);
			slot->surface = 0;
		}
	}
	slot->alpha_format = texture->alpha_format;
	slot->tick = d3_CurrentTick;
	slot->width = texture->width;
	surface = texture->surface;
	slot->surface = surface;
	slot->no_mip_levels = texture->no_mip_levels;
	if (surface != 0) {
		if (texture->bits == 8) {
			d3d_LastResult = surface->vtbl->SetPalette(surface, 0);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\d3\\ts_texture.c",
					0x85,
					"sce->surf->lpVtbl->SetPalette(sce->surf, NULL)"
				);
			}
			slot->handle = texture->handle;
			return;
		}
		slot->handle = texture->handle;
		return;
	}
	slot->handle = texture->handle;
}

/* ADDRESS: GOLDDE 0x0045f790 */
void d3_EvictOrCacheSurface(D3_TEXTURE* texture)
{
	SURFACE_CACHE_SLOT* slot;
	unsigned int slot_index;
	unsigned int oldest_tick;
	SURFACE_CACHE_SLOT* oldest_slot;

	oldest_tick = d3_CurrentTick;
	oldest_slot = 0;
	if (d3_SurfaceCacheUsed == d3_SurfaceCacheCapacity) {
		slot = d3_SurfaceCacheSlots;
		for (slot_index = 0; slot_index < d3_SurfaceCacheCapacity; slot_index++, slot++) {
			if (slot->width > 0 && slot->tick < oldest_tick) {
				oldest_tick = slot->tick;
				oldest_slot = slot;
			}
		}
		if (oldest_slot != 0) {
			d3_StoreSurfaceCacheSlot(oldest_slot, texture);
			return;
		}
	}
	else {
		slot = d3_SurfaceCacheSlots;
		for (slot_index = 0; slot_index < d3_SurfaceCacheCapacity; slot_index++, slot++) {
			if (slot->width == 0) {
				d3_StoreSurfaceCacheSlot(slot, texture);
				d3_SurfaceCacheUsed++;
				return;
			}
		}
		return;
	}
	if (texture->handle != 0) {
		RELEASE_INTERFACE(texture->handle);
		texture->handle = 0;
	}
	if (texture->surface != 0) {
		RELEASE_INTERFACE(texture->surface);
		texture->surface = 0;
	}
}

/* ADDRESS: GOLDDE 0x0045f860 */
void d3_AllocTextureSurface(D3_TEXTURE* texture, unsigned int paletteCount, unsigned char* rgb)
{
	unsigned char mip_levels;

	if (texture->no_mip_levels) {
		mip_levels = 0;
	}
	else {
		mip_levels = d3_DefaultMipLevels;
	}
	if (texture->alpha_format) {
		d3d_CreateSquareTexture(
			texture->width,
			&d3d_UsedTexFormat.alpha_format,
			&texture->surface,
			&texture->handle,
			0,
			0,
			*(unsigned int*) &mip_levels
		);
	}
	else {
		d3d_CreateSquareTexture(
			texture->width,
			&d3d_UsedTexFormat.format,
			&texture->surface,
			&texture->handle,
			paletteCount,
			rgb,
			*(unsigned int*) &mip_levels
		);
	}
}

/* ADDRESS: GOLD 0x0045f8c0 */
/* ADDRESS: GOLDDE 0x0045f8d0 */
void d3_AcquireCachedSurface(D3_TEXTURE* texture, unsigned int paletteCount, unsigned char* rgb)
{
	unsigned int slot_index;
	SURFACE_CACHE_SLOT* slot;

	if (d3_SurfaceCacheUsed > 0) {
		slot = d3_SurfaceCacheSlots;
		for (slot_index = 0; slot_index < d3_SurfaceCacheCapacity; slot_index++, slot++) {
			if (slot->width == (unsigned int) texture->width &&
				(slot->alpha_format == texture->alpha_format || d3d_UsedTexFormat.same_format) &&
				texture->no_mip_levels == slot->no_mip_levels) {
				slot->width = 0;
				d3_SurfaceCacheUsed--;
				texture->surface = slot->surface;
				texture->handle = slot->handle;
				d3d_SetTexturePaletteAndColorKey(0, texture->surface, paletteCount, rgb);
				return;
			}
		}
	}
	d3_AllocTextureSurface(texture, paletteCount, rgb);
}

#else

#define RELEASE_INTERFACE(object) d8_vesa_Storage.d3_LastReleaseRefCount = (object)->vtbl->Release(object)

int d3_CreateDeviceTexture(
	int edge_length,
	int format,
	int usage,
	TEXTURE_COM** texture_out,
	unsigned char additional_mip_levels
);

/* ADDRESS: GOLDTL 0x0045bda0 */
/* ADDRESS: GOLDDETL 0x00450e60 */
void d3_CreateTextureSurface(D3_TEXTURE* texture, int format, int usage)
{
	unsigned char additional_mip_levels;

	additional_mip_levels = texture->no_mip_levels ? 0 : d3_DefaultMipLevels;
	texture->format = format;
	d3_CreateDeviceTexture(texture->width, format, usage, &texture->handle, additional_mip_levels);
}

#endif

/* ADDRESS: GOLDTL 0x0045bde0 */
/* ADDRESS: GOLDDETL 0x00450ea0 */
/* ADDRESS: GOLDDE 0x0045f980 */
D3_TEXTURE* d3_FindTextureByName(const char* name)
{
	char texture_name[0x40];
	unsigned int texture_index;
	D3_TEXTURE* candidate;

	strcpy(texture_name, name);
	candidate = d3_TextureBank;
	for (texture_index = 0; texture_index < ts_texture_Globals.d3_TextureBankCount; texture_index++, candidate++) {
		if (candidate->reference_count > 0 && strcmpi(texture_name, candidate->name) == 0) {
			return candidate;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x00450f00 */
/* ADDRESS: GOLDDE 0x0045f9f0 */
char* d3_ResolveTexturePath(char* name)
{
	char buf[0x100];

	strcpy(buf, "*");
	strcat(buf, name);
	strcat(buf, ".BMP");
	return (char*) vfs_ResolvePath(
		(int) buf,
		d3_tex_StatusData.d3_TextureRootDir,
		(int) vfs_RootDir,
		(int) d3_ResolvedTexturePathBuf
	);
}

#ifdef REBREW_GOLD

/* ADDRESS: GOLD 0x0045fa70 */
/* ADDRESS: GOLDDE 0x0045fa80 */
void d3_InitTextures(int textures, int hicol, int flags, int mode)
{
	int zero;

	ts_texture_Globals.d3_TextureBankCount = textures;
	zero = 0;
	d3_tex_StatusData.d3_TextureRootDir = zero;
	d3_HiColorTextureCapacity = hicol;
	d3_DefaultMipLevels = flags;
	d3_HiColorTextureCount = zero;
	d3_tex_StatusData.d3_TextureCount = zero;
	d3_TextureBank = m_alloc(textures * sizeof(D3_TEXTURE), "d3_ts:InitTextures(tex)");
	if (hicol > zero) {
		d3_HiColorTextureBank = m_alloc(hicol * sizeof(D3_PALETTE), "d3_ts:InitTextures(hicol)");
	}
	else {
		d3_HiColorTextureBank = (D3_PALETTE*) zero;
	}
	memset(ts_texture_Globals.d3_TextureScrollUOffsets, 0, sizeof(ts_texture_Globals.d3_TextureScrollUOffsets));
	d3_tex_StatusData.d3_NextTextureId = zero;
	memset(ts_texture_Globals.d3_TextureScrollVOffsets, 0, sizeof(ts_texture_Globals.d3_TextureScrollVOffsets));
	d3_tex_StatusData.d3_TextureScrollLastTick = gm_GameTicks;
	d3_InitSurfaceCache(mode);
}

#else

/* ADDRESS: GOLDDETL 0x00450f90 */
void d3_InitTextures(unsigned int texture_slot_count, int default_mip_levels)
{
	d3_tex_StatusData.d3_TextureRootDir = 0;
	ts_texture_Globals.d3_TextureBankCount = texture_slot_count;
	d3_DefaultMipLevels = default_mip_levels;
	d3_tex_StatusData.d3_TextureCount = 0;
	d3_TextureBank = m_alloc(texture_slot_count * sizeof(D3_TEXTURE), "d3_ts:InitTextures(tex)");
	memset(ts_texture_Globals.d3_TextureScrollUOffsets, 0, sizeof(ts_texture_Globals.d3_TextureScrollUOffsets));
	d3_tex_StatusData.d3_NextTextureId = 0;
	memset(ts_texture_Globals.d3_TextureScrollVOffsets, 0, sizeof(ts_texture_Globals.d3_TextureScrollVOffsets));
	d3_tex_StatusData.d3_TextureScrollLastTick = gm_GameTicks;
}

#endif

/* ADDRESS: GOLDDE 0x0045fb30 */
/* ADDRESS: GOLDDETL 0x00451010 */
void d3_SetTextureRootPath(char* path)
{
	d3_tex_StatusData.d3_TextureRootDir = (int) vfs_FindPathNode(path, vfs_RootDir);
}

#ifdef REBREW_GOLD

/* ADDRESS: GOLD 0x0045fb40 */
/* ADDRESS: GOLDDE 0x0045fb50 */
void d3_ReleaseTextureData(D3_TEXTURE* texture)
{
	if (d3_HardwareRendering && texture->name[0] == '*' && texture->surface && texture->handle) {
		d3_EvictOrCacheSurface(texture);
		texture->handle = 0;
		texture->surface = 0;
	}
	else {
		if (texture->handle) {
			RELEASE_INTERFACE(texture->handle);
			texture->handle = 0;
		}
		if (texture->surface) {
			RELEASE_INTERFACE(texture->surface);
			texture->surface = 0;
		}
	}
	if (texture->pixels) {
		m_FreeTracked(texture->pixels);
		texture->pixels = 0;
	}
}

#else

/* ADDRESS: GOLDDETL 0x00451030 */
void d3_ReleaseTextureInterface(D3_TEXTURE* texture)
{
	if (texture->name[0] == '*') {
		if (texture->handle != 0) {
			RELEASE_INTERFACE(texture->handle);
			texture->handle = 0;
		}
		return;
	}
	if (texture->handle != 0) {
		RELEASE_INTERFACE(texture->handle);
		texture->handle = 0;
	}
}

#endif

/* ADDRESS: GOLDTL 0x0045bfb0 */
/* ADDRESS: GOLD 0x0045fbb0 */
/* ADDRESS: GOLDDETL 0x00451070 */
/* ADDRESS: GOLDDE 0x0045fbc0 */
void d3_ReleaseTexture(D3_TEXTURE* texture)
{
	D3_TEXTURE* candidate;
	unsigned int candidate_index;
	unsigned int alias_index;
	int source_index;
	int replacement_index;

	if (texture == 0 || texture->reference_count <= 0) {
		return;
	}
	if (texture->animation.all > 0 && texture->animation.frame.index == 0) {
		candidate = d3_TextureBank;
		for (candidate_index = 0; candidate_index < ts_texture_Globals.d3_TextureBankCount;
			 candidate_index++, candidate++) {
			if (candidate->reference_count > 0 && candidate->animation_id == texture->animation_id &&
				candidate->animation.frame.index > 0) {
				d3_ReleaseTexture(candidate);
			}
		}
	}
	texture->reference_count--;
	if (texture->reference_count > 0) {
		return;
	}
	if (texture->is_alias) {
#ifdef REBREW_GOLD
		texture->surface = 0;
		texture->handle = 0;
		texture->pixels = 0;
#else
		texture->handle = 0;
#endif
	}
	else {
		source_index = texture - d3_TextureBank;
		candidate = d3_TextureBank;
		for (candidate_index = 0; candidate_index < ts_texture_Globals.d3_TextureBankCount;
			 candidate_index++, candidate++) {
			if (candidate->reference_count > 0 && candidate->is_alias && candidate->source == source_index) {
				candidate->is_alias = 0;
				candidate->source = texture->source;
				replacement_index = candidate - d3_TextureBank;
				for (alias_index = candidate_index + 1, candidate++;
					 alias_index < ts_texture_Globals.d3_TextureBankCount;
					 alias_index++, candidate++) {
					if (candidate->reference_count > 0 && candidate->is_alias && candidate->source == source_index) {
						candidate->source = replacement_index;
					}
				}
				break;
			}
		}
		if (candidate_index == ts_texture_Globals.d3_TextureBankCount) {
#ifdef REBREW_GOLD
			d3_ReleaseTextureData(texture);
#else
			d3_ReleaseTextureInterface(texture);
#endif
		}
	}
	texture->reference_count = 0;
	d3_tex_StatusData.d3_TextureCount--;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)

/* ADDRESS: GOLDTL 0x0045c110 */
void d3_ShutdownTextures(void)
{
	unsigned int texture_index;
	unsigned int fill_size;
	D3_TEXTURE* texture;

	texture = d3_TextureBank;
	for (texture_index = 0; texture_index < ts_texture_Globals.d3_TextureBankCount; texture_index++, texture++) {
		while (texture->reference_count > 0) {
			d3_ReleaseTexture(texture);
		}
	}
	fill_size = ts_texture_Globals.d3_TextureBankCount * sizeof(D3_TEXTURE);
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (d3_TextureBank);
		int fill_len_ = (int) (fill_size);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill, see the top of the file. */
	/* clang-format off */
	__asm {
		mov edi, d3_TextureBank
		mov ebx, fill_size
		xor eax, eax
		lea ecx, [edi+edi*2] ; low 2 bits of 3 * edi: bytes up to the next 4-byte boundary
		and ecx, 3
		sub ebx, ecx
		jle short FillTail
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	FillTail:
		add ecx, ebx
		rep stosb
	}
	/* clang-format on */
#endif
	d3_tex_StatusData.d3_TextureCount = 0;
	ts_texture_Globals.d3_TextureScrollUOffsets[3] = 0.0f;
	ts_texture_Globals.d3_TextureScrollUOffsets[2] = 0.0f;
	ts_texture_Globals.d3_TextureScrollUOffsets[1] = 0.0f;
	ts_texture_Globals.d3_TextureScrollUOffsets[0] = 0.0f;
	d3_tex_StatusData.d3_NextTextureId = 0;
	d3_tex_StatusData.d3_TextureScrollLastTick = gm_GameTicks;
	d3_TextureReloadResetState = 0;
}

#endif

/* ADDRESS: GOLDTL 0x0045c1e0 */
/* ADDRESS: GOLD 0x0045fcf0 */
/* ADDRESS: GOLDDETL 0x004511d0 */
/* ADDRESS: GOLDDE 0x0045fd00 */
void d3_ReleaseAllRenderTextures(void)
{
	unsigned int texture_index;
	D3_TEXTURE* texture;

	texture = d3_TextureBank;
	for (texture_index = 0; texture_index < ts_texture_Globals.d3_TextureBankCount; texture_index++, texture++) {
		while (texture->reference_count > 0) {
			d3_ReleaseTexture(texture);
		}
	}
	m_FreeTracked(d3_TextureBank);
	d3_TextureBank = 0;
#ifdef REBREW_GOLD
	for (texture_index = 0; texture_index < d3_HiColorTextureCount; texture_index++) {
		m_FreeTracked(d3_HiColorTextureBank[texture_index].shades);
		d3_HiColorTextureBank[texture_index].shades = 0;
	}
#endif
	d3_tex_StatusData.d3_TextureRootDir = 0;
#ifdef REBREW_GOLD
	if (d3_HiColorTextureCapacity > 0) {
		m_FreeTracked(d3_HiColorTextureBank);
		d3_HiColorTextureBank = 0;
	}
	d3_HiColorTextureCount = 0;
#endif
	d3_tex_StatusData.d3_TextureCount = 0;
	d3_DefaultMipLevels = 0;
#ifdef REBREW_GOLD
	d3_ShutdownSurfaceCache();
#endif
}

#ifndef REBREW_GOLDDETL
/* ADDRESS: GOLDTL 0x0045c250 */
/* ADDRESS: GOLDDE 0x0045fdd0 */
int d3_LerpRangeInt(float a, float b, float c, float d)
{
	float t;

	if (a > b) {
		t = a;
		a = b;
		b = t;
	}
	return ((b - a) / c * d + a + 0.5);
}
#endif

#ifdef REBREW_GOLD

/* ADDRESS: GOLDDE 0x0045fe10 */
unsigned char d3_AddPaletteColor(unsigned char r, unsigned char g, unsigned char b, D3_PALETTE* palette)
{
	unsigned int index;
	unsigned int used;
	unsigned int level;

	index = 0;
	used = 256 - palette->free;
	for (; index < used; index++) {
		if (palette->rgb[index][0] == r && palette->rgb[index][1] == g && palette->rgb[index][2] == b) {
			break;
		}
	}
	if (index == used) {
		palette->shades[0x3f * 256 + index] = d2_PackColorForPixelFormat(r, g, b);
		palette->rgb[index][0] = r;
		palette->rgb[index][1] = g;
		palette->rgb[index][2] = b;
		for (level = 0; level < 0x3f; level++) {
			palette->shades[level * 256 + index] = d2_PackColorForPixelFormat(
				d3_LerpRangeInt(0.0f, r, 62.0f, level),
				d3_LerpRangeInt(0.0f, g, 62.0f, level),
				d3_LerpRangeInt(0.0f, b, 62.0f, level)
			);
		}
		palette->free--;
	}
	return index;
}

/* ADDRESS: GOLDDE 0x0045ff70 */
unsigned int d3_AllocateTexturePalette(unsigned char* colors, unsigned int colorCount, unsigned char* remap)
{
	unsigned int i;
	unsigned int c;
	unsigned int j;
	unsigned int matches;
	D3_PALETTE* entry;

	entry = 0;
	if (d3_HiColorTextureCount > 0) {
		if (colorCount > d3_HiColorTextureBank[d3_HiColorTextureCount].free &&
			d3_HiColorTextureCount == d3_HiColorTextureCapacity) {
			return 0;
		}
		for (i = 0; i < d3_HiColorTextureCount; i++) {
			matches = 0;
			for (c = 0; c < colorCount; c++) {
				for (j = 0; j < 256 - d3_HiColorTextureBank[i].free; j++) {
					if (d3_HiColorTextureBank[i].rgb[j][0] == colors[c * 3] &&
						d3_HiColorTextureBank[i].rgb[j][1] == colors[c * 3 + 1] &&
						d3_HiColorTextureBank[i].rgb[j][2] == colors[c * 3 + 2]) {
						matches++;
					}
				}
			}
			if (colorCount - matches <= d3_HiColorTextureBank[i].free) {
				entry = &d3_HiColorTextureBank[i];
				break;
			}
		}
	}
	if (entry == 0) {
		d3_HiColorTextureBank[d3_HiColorTextureCount].shades = m_alloc(0x8200, "d3_ts:HiColTab");
		d3_HiColorTextureBank[d3_HiColorTextureCount].free = 256;
		entry = &d3_HiColorTextureBank[d3_HiColorTextureCount];
		if (colorCount < 256) {
			d3_AddPaletteColor(0, 0, 0, entry);
		}
		d3_HiColorTextureCount++;
	}
	for (c = 0; c < colorCount; c++) {
		remap[c] = d3_AddPaletteColor(colors[c * 3], colors[c * 3 + 1], colors[c * 3 + 2], entry);
	}
	return (unsigned int) entry->shades;
}

#endif

/* ADDRESS: GOLDTL 0x0045c290 */
/* ADDRESS: GOLD 0x00460120 */
/* ADDRESS: GOLDDETL 0x00451240 */
/* ADDRESS: GOLDDE 0x00460130 */
D3_TEXTURE* d3_AllocTextureSlot(D3_TEXTURE_STYLE style, int* out_slot_index)
{
	D3_TEXTURE* slot;
	int slot_index;

	if (d3_tex_StatusData.d3_TextureCount == ts_texture_Globals.d3_TextureBankCount) {
		if (out_slot_index != 0) {
			*out_slot_index = -1;
		}
		return 0;
	}
	if (style.alpha >= 0xff && !style.color_key_enabled) {
		for (slot_index = 0, slot = d3_TextureBank; slot->reference_count > 0; slot_index++, slot++) {
		}
	}
	else {
		for (slot_index = ts_texture_Globals.d3_TextureBankCount - 1, slot = &d3_TextureBank[slot_index];
			 slot->reference_count > 0;
			 slot_index--, slot--) {
		}
	}
	if (out_slot_index != 0) {
		*out_slot_index = slot_index;
	}
	return slot;
}

/* ADDRESS: GOLDDETL 0x004512c0 */
/* ADDRESS: GOLDDE 0x004601b0 */
void d3_AddRefTexture(D3_TEXTURE* texture, char include_animation_frames)
{
	unsigned int texture_index;
	D3_TEXTURE* texture_bank;

	if (texture == 0) {
		return;
	}
	if (include_animation_frames != 0 && texture->animation.all > 0 && texture->animation.frame.index == 0 &&
		texture->animation_id != -1) {
		texture_bank = d3_TextureBank;
		for (texture_index = 0; texture_index < ts_texture_Globals.d3_TextureBankCount; texture_index++) {
			if (texture_bank[texture_index].reference_count > 0 &&
				texture_bank[texture_index].animation_id == texture->animation_id) {
				texture_bank[texture_index].reference_count++;
			}
		}
		return;
	}
	texture->reference_count++;
}

#ifdef REBREW_GOLD

/* ADDRESS: GOLDDE 0x00460220 */
void d3_LoadTexturePaletteBmp(const char* name, void* tex)
{
	D3_TEXTURE* texture;
	unsigned char remap[256];
	unsigned char used[256];
	unsigned char pal[768];
	unsigned char* tempPixels;
	unsigned int totalPixels;
	unsigned int i;
	unsigned int compactCount;

	if (d3_HiColorTextureCapacity == 0) {
		return;
	}
	texture = tex;
	tempPixels = m_alloc(texture->width * texture->width, "d3_ts:tLoadTextureSoft");
	vfs_LoadBmpBuffer(name, (char*) tempPixels, (char*) pal, 7);
	totalPixels = texture->width * texture->width;
	for (i = 0; i < totalPixels; i++) {
		used[tempPixels[i]] = 1;
	}
	compactCount = 0;
	for (i = 0; i < 256; i++) {
		if (used[i] != 0) {
			pal[compactCount * 3] = pal[i * 3];
			pal[compactCount * 3 + 1] = pal[i * 3 + 1];
			pal[compactCount * 3 + 2] = pal[i * 3 + 2];
			remap[i] = compactCount;
			compactCount++;
		}
	}
	for (i = 0; i < (unsigned int) (texture->width * texture->width); i++) {
		tempPixels[i] = remap[tempPixels[i]];
	}
	texture->palette = d3_AllocateTexturePalette(pal, compactCount, remap);
	texture->pixels = m_alloc(texture->width * texture->width, "d3_ts:LoadTextureSoft(data)");
	for (i = 0; i < (unsigned int) texture->width; i++) {
		for (compactCount = 0; compactCount < (unsigned int) texture->width; compactCount++) {
			texture->pixels[texture->width * i + compactCount] = remap[tempPixels[texture->width * i + compactCount]];
		}
	}
	m_FreeTracked(tempPixels);
}

#endif

/* ADDRESS: GOLDTL 0x0045c380 */
/* ADDRESS: GOLD 0x00460370 */
/* ADDRESS: GOLDDETL 0x00451330 */
/* ADDRESS: GOLDDE 0x00460380 */
void d3_LoadAnimatedTextureFrames(D3_TEXTURE* texture, D3_TEXTURE_STYLE style, unsigned int flags, unsigned int control)
{
	char next_frame_path[0x100];
	char upper_texture_name[0x40];
	char frame_name_prefix[0x40];
	char texture_name[0x40];
	D3_TEXTURE_STYLE frame_style;
	char has_frame_suffix;
	char* resolved_path;
	char* directory_separator;
	unsigned int name_length;
	unsigned int suffix_boundary;
	int frame_index;
	D3_TEXTURE* candidate;
	unsigned int texture_index;

	has_frame_suffix = 0;
	strcpy(texture_name, texture->name);
	strcpy(frame_name_prefix, texture_name);
	strcpy(upper_texture_name, texture_name);
	strupr(upper_texture_name);
	suffix_boundary = strlen(texture_name);
	while (isdigit(texture_name[--suffix_boundary]) && suffix_boundary > 0) {
		has_frame_suffix = 1;
	}
	name_length = strlen(texture_name);
	if (suffix_boundary < name_length - 1 && suffix_boundary > 1 && upper_texture_name[suffix_boundary - 1] == 'A' &&
		upper_texture_name[suffix_boundary - 2] == '_' && has_frame_suffix != 0) {
		frame_index = atoi(&texture_name[suffix_boundary + 1]);
		if (frame_index == 0 || style.keep_group) {
			frame_style = style;
			frame_style.keep_group = 1;
			texture->animation_id = d3_tex_StatusData.d3_NextTextureId;
			texture->animation.frame.index = frame_index;
			frame_name_prefix[suffix_boundary + 1] = 0;
			resolved_path = d3_ResolveTexturePath(texture_name);
			if (resolved_path != 0) {
				directory_separator = strrchr(resolved_path, '/');
				if (directory_separator != 0) {
					*directory_separator = 0;
				}
				sprintf(next_frame_path, "%s/%s%i.bmp", resolved_path, frame_name_prefix, frame_index + 1);
				/* The native caller tests the low byte of the boolean result. */
				if ((char) vfs_FileExists(next_frame_path) != 0) {
					sprintf(next_frame_path, "%s%i", frame_name_prefix, frame_index + 1);
					d3_LoadOrReuseTexture(next_frame_path, frame_style, flags, control);
				}
				else {
					candidate = d3_TextureBank;
					texture_index = 0;
					while (texture_index < ts_texture_Globals.d3_TextureBankCount) {
						if (candidate->reference_count > 0 &&
							candidate->animation_id == d3_tex_StatusData.d3_NextTextureId) {
							if (strstr(candidate->name, frame_name_prefix) != 0) {
								candidate->animation.frame.count = frame_index + 1;
							}
						}
						texture_index++;
						candidate++;
					}
					d3_tex_StatusData.d3_NextTextureId++;
				}
			}
		}
	}
}

/* ADDRESS: GOLDTL 0x0045c5b0 */
/* ADDRESS: GOLD 0x004605b0 */
/* ADDRESS: GOLDDETL 0x00451560 */
/* ADDRESS: GOLDDE 0x004605c0 */
D3_TEXTURE* d3_LoadOrReuseTexture(char* name, D3_TEXTURE_STYLE style, unsigned int flags, unsigned int control)
{
	unsigned int texture_index = 0;
	unsigned char style_condition_met;
	unsigned char control_high_nibble;
	unsigned char control_low_nibble;
	unsigned char flag_bit_1;
	unsigned char flag_bit_0;
	unsigned char flag_bits_2_to_5;
	int width;
	int height;
	D3_TEXTURE* new_texture;
	int source_bits;
	int avail;
	char* src;
	D3_TEXTURE* candidate;
	char upper_name[0x40];
	char original_name[0x40];

	control_high_nibble = (unsigned char) control >> 4;
	control_low_nibble = (unsigned char) control & 0xf;
	if (((unsigned char) flags & 0x40) != 0 && (style.alpha < 0xff || style.color_key_enabled)) {
		style_condition_met = 1;
	}
	else {
		style_condition_met = 0;
	}
	flag_bits_2_to_5 = ((unsigned char) flags >> 2) & 0xf;
	flag_bit_1 = ((unsigned char) flags >> 1) & 1;
	flag_bit_0 = (unsigned char) flags & 1;
	new_texture = d3_FindTextureByName(name);
	if (new_texture != 0) {
		texture_index = new_texture - d3_TextureBank;
		candidate = new_texture;
		for (; texture_index < ts_texture_Globals.d3_TextureBankCount; texture_index++, candidate++) {
			if (candidate->reference_count > 0) {
				if (strcmp(name, candidate->name) == 0 && candidate->style.key == *(unsigned int*) &style &&
					candidate->load_flag_bit_0 == flag_bit_0 && candidate->style_condition_bit == style_condition_met &&
					candidate->frame_delay_control == control_low_nibble &&
					candidate->high_control_bits == control_high_nibble && candidate->load_flag_bit_1 == flag_bit_1 &&
					candidate->animation.frame.rate == flag_bits_2_to_5) {
					new_texture = candidate;
					break;
				}
			}
		}
		if (new_texture == candidate) {
			d3_AddRefTexture(new_texture, 1);
			return new_texture;
		}
		{
			D3_TEXTURE* existing_texture = new_texture;
			int clear_size;
			D3_TEXTURE* new_texture;

			new_texture = d3_AllocTextureSlot(style, 0);
			clear_size = sizeof(D3_TEXTURE);
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (new_texture);
				int fill_len_ = (int) (clear_size);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill, see the top of the file. */
			/* clang-format off */
	__asm {
		mov edi, new_texture
		mov ebx, clear_size
		xor eax, eax
		lea ecx, [edi+edi*2] ; low 2 bits of 3 * edi: bytes up to the next 4-byte boundary
		and ecx, 3
		sub ebx, ecx
		jle short FillTail1
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	FillTail1:
		add ecx, ebx
		rep stosb
	}
			/* clang-format on */
#endif
			strncpy(new_texture->name, name, 0x3f);
			new_texture->width = existing_texture->width;
			new_texture->source_width = existing_texture->source_width;
#ifdef REBREW_GOLD
			new_texture->source_bits = existing_texture->source_bits;
			new_texture->pixels = existing_texture->pixels;
			new_texture->surface = existing_texture->surface;
#endif
			new_texture->handle = existing_texture->handle;
			if (existing_texture->is_alias) {
				new_texture->source = existing_texture->source;
			}
			else {
				new_texture->source = existing_texture - d3_TextureBank;
			}
#ifdef REBREW_GOLD
			new_texture->x58 = 0;
			new_texture->x54 = 0;
			new_texture->style.key = *(unsigned int*) &style;
#else
			new_texture->style.key = *(unsigned int*) &style;
			new_texture->repeated_color_byte =
				((unsigned int) (style.color_byte) << 8 | style.color_byte) << 8 | style.color_byte;
#endif
			new_texture->load_flag_bit_0 = flag_bit_0;
			new_texture->style_condition_bit = style_condition_met;
			new_texture->frame_delay_control = control_low_nibble;
			new_texture->high_control_bits = control_high_nibble;
			new_texture->load_flag_bit_1 = flag_bit_1;
			new_texture->is_alias = 1;
#ifdef REBREW_GOLD
			new_texture->alpha_format = existing_texture->alpha_format;
#endif
			new_texture->no_mip_levels = existing_texture->no_mip_levels;
			new_texture->disable_mip_skip = existing_texture->disable_mip_skip;
#ifdef REBREW_GOLD
			new_texture->bits = existing_texture->bits;
#else
			new_texture->format = existing_texture->format;
#endif
			new_texture->animation.all = 0;
			new_texture->animation.frame.rate = flag_bits_2_to_5;
			new_texture->reference_count = 1;
			new_texture->animation_id = -1;
			d3_tex_StatusData.d3_TextureCount++;
			d3_LoadAnimatedTextureFrames(new_texture, style, flags, control);
			return new_texture;
		}
	}
	src = d3_ResolveTexturePath(name);
	if (src != 0) {
		avail = (unsigned char) vfs_ReadBmpInfo(src, &width, &height, &source_bits);
	}
	else {
		avail = 1;
		source_bits = 0;
		height = 0;
		width = 0;
	}
	new_texture = d3_AllocTextureSlot(style, 0);
#ifdef REBREW_GOLD
	strcpy(upper_name, name);
	strcpy(original_name, name);
#else
	{
		char* dst;

		src = name;
		dst = upper_name;
		while ((*dst++ = *src++) != 0) {
		}
		src = name;
		dst = original_name;
		while ((*dst++ = *src++) != 0) {
		}
	}
#endif

	strupr(upper_name);
	if (avail != 0 && new_texture != 0 && width == height) {
		int clear_size;

		clear_size = sizeof(D3_TEXTURE);
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (new_texture);
			int fill_len_ = (int) (clear_size);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill, see the top of the file. */
		/* clang-format off */
	__asm {
		mov edi, new_texture
		mov ebx, clear_size
		xor eax, eax
		lea ecx, [edi+edi*2] ; low 2 bits of 3 * edi: bytes up to the next 4-byte boundary
		and ecx, 3
		sub ebx, ecx
		jle short FillTail2
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	FillTail2:
		add ecx, ebx
		rep stosb
	}
		/* clang-format on */
#endif
		strncpy(new_texture->name, name, 0x3f);
#ifdef REBREW_GOLD
		new_texture->pixels = 0;
#endif
		new_texture->width = width;
		new_texture->source_width = width;
		new_texture->source = (new_texture->width * new_texture->width - 1) | (new_texture->width - 1);
#ifdef REBREW_GOLD
		new_texture->source_bits = source_bits;
		new_texture->x58 = 0;
		new_texture->x54 = 0;
		new_texture->style.key = *(unsigned int*) &style;
#else
		new_texture->style.key = *(unsigned int*) &style;
		new_texture->repeated_color_byte =
			((unsigned int) (style.color_byte) << 8 | style.color_byte) << 8 | style.color_byte;
#endif
		new_texture->style_condition_bit = style_condition_met;
		new_texture->load_flag_bit_0 = flag_bit_0;
		new_texture->high_control_bits = control_high_nibble;
		new_texture->frame_delay_control = control_low_nibble;
		new_texture->load_flag_bit_1 = flag_bit_1;
		new_texture->is_alias = 0;
#ifdef REBREW_GOLD
		new_texture->alpha_format = d3d_UsedTexFormat.fourcc == 0 && source_bits > 8;
#endif
		new_texture->no_mip_levels = (strstr(upper_name, "_NM") != 0);
#ifndef REBREW_GOLD
		new_texture->format = (new_texture->no_mip_levels * 0x02000000) | 0x31545844; /* DXT1 or DXT3 */
#endif
		if (new_texture->style.bits.force_full_resolution) {
			new_texture->disable_mip_skip = 1;
		}
		else {
			new_texture->disable_mip_skip = (strstr(upper_name, "_NS") != 0);
		}
		new_texture->animation.all = 0;
		new_texture->animation.frame.rate = flag_bits_2_to_5;
		new_texture->reference_count = 1;
		new_texture->animation_id = -1;
		d3_tex_StatusData.d3_TextureCount++;
		d3_LoadAnimatedTextureFrames(new_texture, style, flags, control);
		return new_texture;
	}
	return 0;
}

/* ADDRESS: GOLD 0x00460a90 */
/* ADDRESS: GOLDDE 0x00460aa0 */
/* ADDRESS: GOLDTL 0x0045cab0 */
/* ADDRESS: GOLDDETL 0x00451a60 */
void d3_PackTextureFlags(D3_TEXTURE* texture, unsigned char* flags, unsigned char* control)
{
	if (texture != 0 && flags != 0 && control != 0) {
		*flags = ((texture->animation.frame.rate | (texture->style_condition_bit << 4)) << 2) |
				 (texture->load_flag_bit_1 << 1) | texture->load_flag_bit_0;
		*control = texture->frame_delay_control | (texture->high_control_bits << 4);
	}
}

/* ADDRESS: GOLDDETL 0x00451ac0 */
/* ADDRESS: GOLDDE 0x00460b00 */
D3_TEXTURE* d3_FindTextureVariant(int texture_index, unsigned char frame_index)
{
	D3_TEXTURE* candidate;
	int animation_id;

	if (frame_index == 0) {
		return &d3_TextureBank[texture_index];
	}
	animation_id = d3_TextureBank[texture_index].animation_id;
	if (d3_TextureBank[texture_index].style.bits.alpha < 0xff ||
		d3_TextureBank[texture_index].style.bits.color_key_enabled) {
		for (candidate = &d3_TextureBank[ts_texture_Globals.d3_TextureBankCount - 1]; candidate >= d3_TextureBank;
			 candidate--) {
			if (candidate->reference_count > 0 && candidate->animation_id == animation_id &&
				candidate->animation.frame.index == frame_index) {
				return candidate;
			}
		}
		return 0;
	}
	for (candidate = d3_TextureBank; candidate <= &d3_TextureBank[ts_texture_Globals.d3_TextureBankCount - 1];
		 candidate++) {
		if (candidate->reference_count > 0 && candidate->animation_id == animation_id &&
			candidate->animation.frame.index == frame_index) {
			return candidate;
		}
	}
	return 0;
}

/* The parts of an object that hold its textures. */
typedef struct TEXTURED_MODEL {
#ifdef REBREW_GOLD
	char pad000[0x1e0];
#else
	char pad000[0x1e4];
#endif
	int texture_count;
} TEXTURED_MODEL;

#ifdef REBREW_GOLD
typedef struct TEXTURED_MATERIAL {
	char pad00[0x14];
	D3_TEXTURE* texture;
	char pad18[0x10];
} TEXTURED_MATERIAL;
/* SIZE 0x28 */
#endif

typedef struct TEXTURED_CONTEXT {
#ifdef REBREW_GOLD
	int x00;
	TEXTURED_MATERIAL* materials;
	int x08;
	int material_count;
#else
	char pad000[0x310];
	int x310;
	int x314;
#endif
	TEXTURED_MODEL* model;
	D3_TEXTURE** textures;
} TEXTURED_CONTEXT;

typedef struct TEXTURED_OBJECT {
	char pad000[0x1cc];
	TEXTURED_CONTEXT* context;
} TEXTURED_OBJECT;

#ifdef REBREW_GOLD
#define TEXTURED_CONTEXT_COUNT(context) ((context)->x08)
/* The periods follow the 15 scroll speeds; rate 0 is not animated. */
#else
#define TEXTURED_CONTEXT_COUNT(context) ((context)->x310)
#endif

/* ADDRESS: GOLDTL 0x0045cbe0 */
/* ADDRESS: GOLDDETL 0x00451b90 */
/* ADDRESS: GOLDDE 0x00460b90 */
char d3_UpdateAnimatedTextures(TEXTURED_OBJECT* object, unsigned int animation_time)
{
	TEXTURED_CONTEXT* context;
	D3_TEXTURE** textures;
	D3_TEXTURE* base_frame;
	unsigned int object_phase;
	int texture_index;
	int texture_count;
#ifdef REBREW_GOLD
	D3_TEXTURE* active_frame;
	TEXTURED_MATERIAL* materials;
	int material_index;
	int material_count;
	int animation_id;
#endif

	context = object->context;
	if (context != 0 && context->model != 0 && TEXTURED_CONTEXT_COUNT(context) > 0) {
		textures = context->textures;
		object_phase = vfs_CalcCrc32((unsigned char*) &object, 4);
#ifdef REBREW_GOLD
		context = object->context;
		material_count = context->material_count;
		texture_count = context->model->texture_count;
#else
		texture_count = object->context->model->texture_count;
#endif
		for (texture_index = 0; texture_index < texture_count; texture_index++) {
			base_frame = textures[texture_index];
			if (base_frame != 0 && base_frame->animation.frame.count > 0 && base_frame->animation.frame.index == 0 &&
				base_frame->animation.frame.rate > 0 && base_frame->reference_count > 0) {
#ifdef REBREW_GOLD
				animation_id = base_frame->animation_id;
				active_frame = d3_FindTextureVariant(
					base_frame - d3_TextureBank,
					(animation_time / d3_TextureFramePeriods[base_frame->animation.frame.rate - 1] + object_phase) %
						base_frame->animation.frame.count
				);
				materials = object->context->materials;
				for (material_index = 0; material_index < material_count; material_index++) {
					if (materials[material_index].texture != 0 &&
						materials[material_index].texture->animation_id == animation_id) {
						materials[material_index].texture = active_frame;
					}
				}
#else
				textures[texture_count + texture_index] = d3_FindTextureVariant(
					base_frame - d3_TextureBank,
					(animation_time / d3_TextureFramePeriods[base_frame->animation.frame.rate - 1] + object_phase) %
						base_frame->animation.frame.count
				);
#endif
			}
		}
	}
	return 1;
}

typedef void (*SCENE_PROGRESS)(int stage, int done, int total);

/* ADDRESS: GOLDTL 0x0045ccf0 */
/* ADDRESS: GOLDDETL 0x00451ca0 */
/* ADDRESS: GOLDDE 0x00460cb0 */
void d3_UpdateTextureScrollOffsets(unsigned int now)
{
	float dt;
	float d;
	int i;

	if (now - d3_tex_StatusData.d3_TextureScrollLastTick == 0) {
		return;
	}
	dt = now - d3_tex_StatusData.d3_TextureScrollLastTick;
	d3_tex_StatusData.d3_TextureScrollLastTick = now;
	for (i = 0; i < 15; i++) {
		d = dt * d3_TextureScrollSpeeds[i];
		ts_texture_Globals.d3_TextureScrollVOffsets[i + 1] += d;
		if (ts_texture_Globals.d3_TextureScrollVOffsets[i + 1] > 1.0f) {
			ts_texture_Globals.d3_TextureScrollVOffsets[i + 1] -= 1.0f;
		}
		ts_texture_Globals.d3_TextureScrollUOffsets[i + 1] += d;
		if (ts_texture_Globals.d3_TextureScrollUOffsets[i + 1] > 1.0f) {
			ts_texture_Globals.d3_TextureScrollUOffsets[i + 1] -= 1.0f;
		}
	}
	for (i = 0; i < 15; i++) {
		d = dt * d3_TextureScrollSpeeds[i];
		ts_texture_Globals.d3_TextureScrollVOffsets[i + 17] -= d;
		if (ts_texture_Globals.d3_TextureScrollVOffsets[i + 17] < 0.0f) {
			ts_texture_Globals.d3_TextureScrollVOffsets[i + 17] += 1.0f;
		}
		ts_texture_Globals.d3_TextureScrollUOffsets[i + 17] -= d;
		if (ts_texture_Globals.d3_TextureScrollUOffsets[i + 17] < 0.0f) {
			ts_texture_Globals.d3_TextureScrollUOffsets[i + 17] += 1.0f;
		}
	}
}

#ifdef REBREW_GOLD

/* ADDRESS: GOLD 0x00460dd0 */
/* ADDRESS: GOLDDE 0x00460de0 */
void d3_SyncClonedTextureHandles(D3_TEXTURE* texture)
{
	int source_index;
	unsigned int texture_index;
	D3_TEXTURE* candidate;

	if (!texture->is_alias && texture->name[0] != '*') {
		source_index = texture - d3_TextureBank;
		candidate = d3_TextureBank;
		for (texture_index = 0; texture_index < ts_texture_Globals.d3_TextureBankCount; texture_index++, candidate++) {
			if (candidate->reference_count > 0 && candidate->is_alias && candidate->source == source_index) {
				candidate->surface = texture->surface;
				candidate->handle = texture->handle;
				candidate->pixels = texture->pixels;
				candidate->width = texture->width;
				candidate->source_width = texture->source_width;
			}
		}
	}
}

/* ADDRESS: GOLD 0x00460e40 */
/* ADDRESS: GOLDDE 0x00460e50 */
void d3_LoadTextureSurface(D3_TEXTURE* texture, unsigned char reload)
{
	D3_TEXTURE* candidate;
	char* path;
	unsigned int i;
	unsigned char saved_mip_skip;

	if (texture != 0 && texture->reference_count > 0) {
		if (texture->is_alias) {
			texture = d3_TextureBank + texture->source;
		}
		saved_mip_skip = d3_TextureMipSkip;
		if (d3_HardwareRendering) {
			if (texture->surface == 0 || reload) {
				if (texture->surface != 0) {
					RELEASE_INTERFACE(texture->surface);
					texture->surface = 0;
				}
				if (texture->handle != 0) {
					RELEASE_INTERFACE(texture->handle);
					texture->handle = 0;
				}
				if (reload && texture->pixels != 0) {
					m_FreeTracked(texture->pixels);
					texture->pixels = 0;
				}
				if (texture->source != 0 && texture->name[0] != '*') {
					path = d3_ResolveTexturePath(texture->name);
					if (path != 0) {
						int mip_levels = texture->no_mip_levels ? 0 : d3_DefaultMipLevels;

						d3_TextureMipSkip = texture->disable_mip_skip ? 0 : saved_mip_skip;
						if (texture->alpha_format) {
							d3d_LoadTextureResources(
								path,
								&d3d_UsedTexFormat.alpha_format,
								&texture->surface,
								&texture->handle,
								mip_levels,
								texture->source_width,
								texture->source_width,
								texture->source_bits
							);
							texture->bits = d3d_UsedTexFormat.alpha_bits;
						}
						else {
							d3d_LoadTextureResources(
								path,
								&d3d_UsedTexFormat.format,
								&texture->surface,
								&texture->handle,
								mip_levels,
								texture->source_width,
								texture->source_width,
								texture->source_bits
							);
							texture->bits = d3d_UsedTexFormat.bits;
						}
						texture->width = (unsigned int) texture->source_width >> d3_TextureMipSkip;
					}
				}
			}
		}
		else if (texture->surface != 0 || texture->handle != 0 || texture->pixels == 0 || reload) {
			if (texture->surface != 0) {
				RELEASE_INTERFACE(texture->surface);
				texture->surface = 0;
			}
			if (texture->handle != 0) {
				RELEASE_INTERFACE(texture->handle);
				texture->handle = 0;
			}
			if (!reload && texture->pixels != 0) {
				m_FreeTracked(texture->pixels);
			}
			texture->pixels = 0;
			if (texture->name[0] == '*') {
				d3_ReleaseTexture(texture);
			}
			else if (texture->source != 0) {
				d3_LoadTexturePaletteBmp(d3_ResolveTexturePath(texture->name), texture);
				texture->bits = 8;
			}
		}
		d3_SyncClonedTextureHandles(texture);
		d3_TextureMipSkip = saved_mip_skip;
		if (texture->animation.frame.count > 1 && texture->animation.frame.index == 0) {
			for (i = 0, candidate = d3_TextureBank; i < ts_texture_Globals.d3_TextureBankCount; i++, candidate++) {
				if (candidate->reference_count > 0 && candidate->animation_id == texture->animation_id &&
					candidate->animation.frame.index > 0) {
					d3_LoadTextureSurface(candidate, reload);
				}
			}
		}
	}
}

/* ADDRESS: GOLD 0x00461080 */
/* ADDRESS: GOLDDE 0x00461090 */
void d3_ReloadAllTextures(int reload, SCENE_PROGRESS progress)
{
	D3_TEXTURE* texture;
	unsigned int i;
	int done;
	int total;

	total = 0;
	if (progress != 0) {
		total = 0;
		for (i = 0; i < ts_texture_Globals.d3_TextureBankCount; i++) {
			if (d3_TextureBank[i].reference_count > 0 && !d3_TextureBank[i].is_alias) {
				total++;
			}
		}
	}
	done = 0;
	texture = d3_TextureBank;
	for (i = 0; i < ts_texture_Globals.d3_TextureBankCount; i++, texture++) {
		if (texture->reference_count > 0 && !texture->is_alias) {
			d3_LoadTextureSurface(texture, reload);
			if (progress != 0) {
				progress(1, done, total);
			}
			done++;
		}
	}
	d3_TextureReloadResetState = 0;
}

/* ADDRESS: GOLD 0x00461130 */
/* ADDRESS: GOLDDE 0x00461140 */
char d3_ReloadTexture(D3_TEXTURE* texture)
{
	if (texture && d3_HardwareRendering && !texture->is_alias) {
		if (texture->surface) {
			RELEASE_INTERFACE(texture->surface);
			texture->surface = 0;
		}
		if (texture->handle) {
			RELEASE_INTERFACE(texture->handle);
			texture->handle = 0;
		}
		if (texture->source && texture->name[0] != '*') {
			d3_LoadTextureSurface(texture, 0);
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x004611a0 */
/* ADDRESS: GOLDDE 0x004611b0 */
unsigned char d3_SetTextureColorKey(D3_TEXTURE* texture, unsigned char enabled)
{
	if (texture == 0 || d3_HardwareRendering == 0) {
		return 0;
	}
	if (texture->is_alias) {
		texture = &d3_TextureBank[texture->source];
	}
	if (d3d_UsedTexFormat.format.red_mask == d3d_UsedTexFormat.alpha_format.red_mask &&
		d3d_UsedTexFormat.format.green_mask == d3d_UsedTexFormat.alpha_format.green_mask &&
		d3d_UsedTexFormat.format.blue_mask == d3d_UsedTexFormat.alpha_format.blue_mask) {
		return 0;
	}
	if (texture->alpha_format == enabled) {
		return 0;
	}
	texture->alpha_format = enabled;
	return d3_ReloadTexture(texture);
}

/* ADDRESS: GOLDDE 0x00461230 */
D3_TEXTURE* d3_CreateSceneTexture(
	char* name,
	int texSize,
	char mipFlag,
	D3_TEXTURE_STYLE style,
	unsigned char flagBit0,
	unsigned char frameDelay,
	unsigned int colorCount,
	unsigned char* colors,
	char noMipmaps
)
{
	D3_TEXTURE* texture;
	D3_TEXTURE* fill;
	int bits;
	unsigned char remap[256];

	/* The slot index lands in fill and is overwritten unread. */
	texture = d3_AllocTextureSlot(style, (int*) &fill);
	fill = texture;
	if (texture == 0) {
		return 0;
	}
	{
		int len = sizeof(texture);

#ifdef NOASM
		{
			char* fill_dst_ = (char*) (fill);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill, see the top of the file. */
		/* clang-format off */
	__asm {
		mov edi, fill
		mov ebx, len
		xor eax, eax
		lea ecx, [edi+edi*2] ; low 2 bits of 3 * edi: bytes up to the next 4-byte boundary
		and ecx, 3
		sub ebx, ecx
		jle short FillTail
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	FillTail:
		add ecx, ebx
		rep stosb
	}
		/* clang-format on */
#endif
	}
	strncpy(texture->name, name, 0x3f);
	texture->width = texSize;
	texture->source_width = texSize;
	texture->pixels = 0;
	texture->source = (texSize * texSize - 1) | (texSize - 1);
	texture->surface = 0;
	texture->style.bits = style;
	texture->handle = 0;
	texture->cloned_from = 0;
	texture->x58 = 0;
	texture->x54 = 0;
	texture->load_flag_bit_0 = flagBit0;
	texture->frame_delay_control = frameDelay;
	texture->is_alias = 0;
	texture->alpha_format = (mipFlag != 0 && d3d_UsedTexFormat.fourcc == 0) ? 0 : 1;
	texture->no_mip_levels = noMipmaps == 0;
	bits = texture->alpha_format ? d3d_UsedTexFormat.alpha_bits : d3d_UsedTexFormat.bits;
	bits &= 0xff;
	texture->reference_count = 1;
	texture->bits = (char) bits;
	texture->source_bits = (char) bits;
	texture->animation.all = 0;
	texture->animation_id = -1;
	d3_tex_StatusData.d3_TextureCount++;
	if (d3_HardwareRendering != 0) {
		d3_AcquireCachedSurface(texture, colorCount, colors);
		return texture;
	}
	texture->palette = d3_AllocateTexturePalette(colors, colorCount, remap);
	texture->pixels = m_alloc(texture->width * texture->width, "d3_ts:LoadTextureSoft(data)");
	return texture;
}

/* Operands of the block fill. Inferred: one object holds both, which places
 * them at [ebp-8] and [ebp-4]. */
typedef struct {
	char* dst;
	int len;
} FILL_RANGE;
/* SIZE 0x08 */

/* ADDRESS: GOLDDE 0x004613b0 */
D3_TEXTURE* d3_CreateHardwareTexture(
	char* name,
	int texSize,
	D3_TEXTURE_STYLE style,
	unsigned char flagBit0,
	unsigned char frameDelay,
	char noMipmaps
)
{
	D3_TEXTURE* texture;
	FILL_RANGE fill;

	/* The slot index lands in fill.dst and is overwritten unread. */
	texture = d3_AllocTextureSlot(style, (int*) &fill.dst);
	fill.dst = (char*) texture;
	if (texture != 0 && d3_HardwareRendering != 0) {
		fill.len = sizeof(texture);
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (fill.dst);
			int fill_len_ = (int) (fill.len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill, see the top of the file. */
		/* clang-format off */
	__asm {
		mov edi, fill.dst
		mov ebx, fill.len
		xor eax, eax
		lea ecx, [edi+edi*2] ; low 2 bits of 3 * edi: bytes up to the next 4-byte boundary
		and ecx, 3
		sub ebx, ecx
		jle short FillTail
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	FillTail:
		add ecx, ebx
		rep stosb
	}
		/* clang-format on */
#endif
		strncpy(texture->name, name, 0x3f);
		texture->width = texSize;
		texture->source_width = texSize;
		texture->pixels = 0;
		texture->source = (texSize * texSize - 1) | (texSize - 1);
		texture->style.bits = style;
		texture->surface = 0;
		texture->handle = 0;
		texture->cloned_from = 0;
		texture->x58 = 0;
		texture->load_flag_bit_0 = flagBit0;
		texture->x54 = 0;
		texture->is_alias = 0;
		texture->frame_delay_control = frameDelay;
		texture->alpha_format = 1;
		texture->no_mip_levels = noMipmaps == 0;
		texture->reference_count = 1;
		texture->animation.all = 0;
		texture->animation_id = -1;
		texture->bits = d3d_UsedTexFormat.alpha_bits;
		d3_tex_StatusData.d3_TextureCount++;
		return texture;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004614b0 */
/* ADDRESS: GOLDDE 0x004614c0 */
D3_TEXTURE* d3_EnsureTextureSurface(D3_TEXTURE* texture)
{
	if (d3_HardwareRendering != 0 && texture->alpha_format) {
		d3_AcquireCachedSurface(texture, 0, 0);
	}
	return texture;
}

#else

/* ADDRESS: GOLDDETL 0x00451dd0 */
void d3_SyncClonedTextureHandles(D3_TEXTURE* texture)
{
	D3_TEXTURE* texture_bank;
	int source_index;
	unsigned int texture_index;

	if (!texture->is_alias && texture->name[0] != '*') {
		source_index = texture - d3_TextureBank;
		texture_bank = d3_TextureBank;
		for (texture_index = 0; texture_index < ts_texture_Globals.d3_TextureBankCount; texture_index++) {
			if (texture_bank[texture_index].reference_count > 0 && texture_bank[texture_index].is_alias &&
				texture_bank[texture_index].source == source_index) {
				texture_bank[texture_index].handle = texture->handle;
				texture_bank[texture_index].width = texture->width;
				texture_bank[texture_index].source_width = texture->source_width;
			}
		}
	}
}

/* ADDRESS: GOLDTL 0x0045ce90 */
/* ADDRESS: GOLDDETL 0x00451e40 */
void d3_LoadTextureSurface(D3_TEXTURE* texture)
{
	D3_TEXTURE* candidate;
	char* path;
	unsigned int texture_index;
	unsigned char saved_mip_skip;

	if (texture != 0 && texture->reference_count > 0) {
		if (texture->is_alias) {
			texture = d3_TextureBank + texture->source;
		}
		saved_mip_skip = d3_TextureMipSkip;
		if (texture->handle == 0 && texture->source != 0 && texture->name[0] != '*') {
			path = d3_ResolveTexturePath(texture->name);
			if (path != 0) {
				int mip_levels = d3_DefaultMipLevels;

				d3_TextureMipSkip = texture->disable_mip_skip ? 0 : saved_mip_skip;
				d3_LoadTextureFromFile(
					path,
					texture->format,
					(struct D3DTexture8Com**) &texture->handle,
					mip_levels,
					texture->source_width,
					texture->source_width
				);
				texture->width = (unsigned int) texture->source_width >> d3_TextureMipSkip;
			}
		}
		d3_SyncClonedTextureHandles(texture);
		d3_TextureMipSkip = saved_mip_skip;
		if (texture->animation.frame.count > 1 && texture->animation.frame.index == 0) {
			candidate = d3_TextureBank;
			for (texture_index = 0; texture_index < ts_texture_Globals.d3_TextureBankCount;
				 texture_index++, candidate++) {
				if (candidate->reference_count > 0 && candidate->animation_id == texture->animation_id &&
					candidate->animation.frame.index > 0) {
					d3_LoadTextureSurface(candidate);
				}
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x00451f50 */
void d3_ReloadAllTextures(SCENE_PROGRESS progress)
{
	D3_TEXTURE* texture;
	unsigned int i;
	int done;
	int total;

	total = 0;
	if (progress != 0) {
		total = 0;
		for (i = 0; i < ts_texture_Globals.d3_TextureBankCount; i++) {
			if (d3_TextureBank[i].reference_count > 0 && !d3_TextureBank[i].is_alias) {
				total++;
			}
		}
	}
	done = 0;
	texture = d3_TextureBank;
	for (i = 0; i < ts_texture_Globals.d3_TextureBankCount; i++, texture++) {
		if (texture->reference_count > 0 && !texture->is_alias) {
			d3_LoadTextureSurface(texture);
			if (progress != 0) {
				progress(1, done, total);
			}
			done++;
		}
	}
	d3_TextureReloadResetState = 0;
}

/* ADDRESS: GOLDTL 0x0045d040 */
/* ADDRESS: GOLDDETL 0x00451ff0 */
char d3_ReloadTexture(D3_TEXTURE* texture)
{
	if (texture != 0 && !texture->is_alias) {
		if (texture->handle != 0) {
			RELEASE_INTERFACE(texture->handle);
			texture->handle = 0;
		}
		if (texture->source != 0 && texture->name[0] != '*') {
			d3_LoadTextureSurface(texture);
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0045d090 */
/* ADDRESS: GOLDDETL 0x00452040 */
char d3_SetTextureFormatAndReload(D3_TEXTURE* texture, int format)
{
	if (texture != 0) {
		if (texture->is_alias) {
			texture = &d3_TextureBank[texture->source];
		}
		if (texture->format != format) {
			texture->format = format;
			return d3_ReloadTexture(texture);
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0045d0d0 */
/* ADDRESS: GOLDDETL 0x00452080 */
D3_TEXTURE* d3_CreateTexture(
	char* name,
	int texSize,
	int format,
	int usage,
	D3_TEXTURE_STYLE style,
	unsigned char flagBit0,
	unsigned char frameDelay,
	char noMipmaps
)
{
	D3_TEXTURE* texture;
	struct {
		char* dst;
		int len;
	} fill;
	int color_byte;

	/* The unused out index goes to the fill operands, which are set below. */
	texture = d3_AllocTextureSlot(style, (int*) &fill);
	fill.dst = (char*) texture;
	if (texture == 0) {
		return 0;
	}
	fill.len = sizeof(texture);
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (fill.dst);
		int fill_len_ = (int) (fill.len);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill, see the top of the file. */
	/* clang-format off */
	__asm {
		mov edi, fill.dst
		mov ebx, fill.len
		xor eax, eax
		lea ecx, [edi+edi*2] ; low 2 bits of 3 * edi: bytes up to the next 4-byte boundary
		and ecx, 3
		sub ebx, ecx
		jle short FillTail
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	FillTail:
		add ecx, ebx
		rep stosb
	}
	/* clang-format on */
#endif
	strncpy(texture->name, name, 0x3f);
	texture->handle = 0;
	texture->width = texSize;
	texture->source_width = texSize;
	texture->source = (texSize * texSize - 1) | (texSize - 1);
	texture->cloned_from = 0;
	texture->style.bits = style;
	color_byte = style.color_byte;
	texture->repeated_color_byte = (color_byte << 8 | color_byte) << 8 | color_byte;
	texture->format = format;
	texture->reference_count = 1;
	texture->animation_id = -1;
	texture->load_flag_bit_0 = flagBit0;
	texture->frame_delay_control = frameDelay;
	texture->is_alias = 0;
	texture->no_mip_levels = noMipmaps == 0;
	texture->animation.all = 0;
	d3_tex_StatusData.d3_TextureCount++;
	d3_CreateTextureSurface(texture, format, usage);
	return texture;
}

#endif

/* ADDRESS: GOLDTL 0x0045d1e0 */
/* ADDRESS: GOLDDETL 0x00452190 */
/* ADDRESS: GOLDDE 0x004614f0 */
D3_TEXTURE* d3_CloneTexture(D3_TEXTURE* source, D3_TEXTURE_STYLE style, char clone_animation_frames)
{
	D3_TEXTURE* clone;
	int record_bytes;
	unsigned int texture_index;
#ifndef REBREW_GOLD
	int color_byte;
#endif

	if (source == 0) {
		return 0;
	}
	clone = d3_AllocTextureSlot(style, 0);
	if (clone != 0) {
		record_bytes = sizeof(D3_TEXTURE);
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (clone);
			const char* copy_src_ = (const char*) (source);
			int copy_len_ = (int) (record_bytes);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy, the counterpart of the block fill: ebx bytes from esi to edi. */
		/* clang-format off */
		__asm {
			mov edi, clone
			mov esi, source
			mov ebx, record_bytes
			lea ecx, [edi+edi*2] ; low 2 bits of 3 * edi: bytes up to the next 4-byte boundary
			and ecx, 3
			sub ebx, ecx
			jle short CopyTail
			rep movsb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep movsd
		CopyTail:
			add ecx, ebx
			rep movsb
		}
		/* clang-format on */
#endif
		clone->style.bits = style;
#ifndef REBREW_GOLD
		color_byte = style.color_byte;
#endif
		clone->reference_count = 1;
		clone->cloned_from = source;
#ifndef REBREW_GOLD
		clone->repeated_color_byte = (((color_byte << 8) | color_byte) << 8) | color_byte;
#endif
		clone->is_alias = 1;
		if (source->is_alias) {
			clone->source = source->source;
		}
		else {
			clone->source = source - d3_TextureBank;
		}
		d3_tex_StatusData.d3_TextureCount++;
		if (clone->animation_id != -1 && clone->animation.frame.count > 0 && clone_animation_frames) {
			clone->animation_id = d3_tex_StatusData.d3_NextTextureId;
			for (texture_index = 0; texture_index < ts_texture_Globals.d3_TextureBankCount; texture_index++) {
				if (d3_TextureBank[texture_index].reference_count > 0 &&
					d3_TextureBank[texture_index].animation_id == source->animation_id) {
					d3_CloneTexture(&d3_TextureBank[texture_index], style, 0);
				}
			}
			d3_tex_StatusData.d3_NextTextureId++;
		}
	}
	return clone;
}

/* ADDRESS: GOLDDETL 0x004522d0 */
/* ADDRESS: GOLDDE 0x00461610 */
D3_TEXTURE* d3_DetachAndReleaseTexture(D3_TEXTURE* texture, char include_animation_frames)
{
	D3_TEXTURE* detached_texture;
	unsigned int texture_index;

	if (texture == 0) {
		return 0;
	}
	if (texture->cloned_from == 0) {
		detached_texture = texture;
	}
	else {
		detached_texture = texture->cloned_from;
		texture->cloned_from = 0;
		if (texture->animation_id != -1 && texture->animation.frame.count > 0 && include_animation_frames != 0) {
			for (texture_index = 0; texture_index < ts_texture_Globals.d3_TextureBankCount; texture_index++) {
				if (d3_TextureBank[texture_index].reference_count > 0 &&
					d3_TextureBank[texture_index].animation_id == texture->animation_id) {
					d3_DetachAndReleaseTexture(&d3_TextureBank[texture_index], 0);
				}
			}
		}
		d3_ReleaseTexture(texture);
	}
	return detached_texture;
}

#ifdef REBREW_GOLD

/* ADDRESS: GOLD 0x00461690 */
/* ADDRESS: GOLDDE 0x004616a0 */
void d3_CloneTextureIfOpaque(D3_TEXTURE* source, char style_lo, char clone_animation_frames)
{
	/* The char parameters match the measured object. */
	if (source->style.bits.alpha >= 0xff && !source->style.bits.color_key_enabled && style_lo != -1) {
		((void (*)(D3_TEXTURE*, char, char)) d3_CloneTexture)(source, style_lo, clone_animation_frames);
	}
}

#else

/* ADDRESS: GOLDTL 0x0045d3b0 */
/* ADDRESS: GOLDDETL 0x00452360 */
void d3_CloneTextureIfOpaque(D3_TEXTURE* source, D3_TEXTURE_STYLE style, char clone_animation_frames)
{
	if (source->style.bits.alpha >= 0xff && !source->style.bits.color_key_enabled &&
		(style.alpha != 0xff || style.color_key_enabled)) {
		d3_CloneTexture(source, style, clone_animation_frames);
	}
}

#endif
