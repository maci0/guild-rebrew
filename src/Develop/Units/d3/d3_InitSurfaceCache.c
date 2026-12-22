#include "Develop/Units/d3/d3_gold_cache_views.h"
#include "Develop/Units/d3/d3_object.h"
void* m_alloc(int, int);
void m_FreeTracked(void*);

extern unsigned int g_fb9080;
extern int g_fb91b4;
extern int g_fb907c;
extern void* g_633f08;
#define SURFACE_CACHE_CAPACITY g_fb9080
#define SURFACE_CACHE_USED g_fb907c
#define SURFACE_CACHE_SLOTS g_633f08
#define SURFACE_FORMATS_COMPATIBLE (*(unsigned char*) 0xfe7a0d)

extern unsigned char g_fe7a0d;
void d3_AllocTextureSurface(void* tex, unsigned int paletteCount, unsigned char* rgb);
void d3d_SetTexturePaletteAndColorKey(unsigned int* desc, void* surface, unsigned int count, unsigned char* rgb);
/* ADDRESS: GOLD 0x0045f600 */
/* ADDRESS: GOLDDE 0x0045f610 */
void d3_InitSurfaceCache(unsigned int capacity)
{
	unsigned int zero;

	zero = 0;
	SURFACE_CACHE_CAPACITY = capacity;
	g_fb91b4 = zero;
	SURFACE_CACHE_USED = zero;
	if (capacity > zero) {
		SURFACE_CACHE_SLOTS = m_alloc(capacity * 20, 0x5fd0b4);
	}
	else {
		SURFACE_CACHE_SLOTS = (void*) zero;
	}
}

/* ADDRESS: GOLD 0x0045f640 */
/* ADDRESS: GOLDDE 0x0045f650 */
void d3_ShutdownSurfaceCache(void)
{
	unsigned int slot_index;
	unsigned int zero;
	int* slot;
	int* interface_ptr;

	zero = 0;
	if (SURFACE_CACHE_SLOTS == (void*) zero) {
		SURFACE_CACHE_CAPACITY = zero;
		SURFACE_CACHE_USED = zero;
		return;
	}
	slot = (int*) SURFACE_CACHE_SLOTS;
	for (slot_index = zero; slot_index < SURFACE_CACHE_CAPACITY; slot_index++, slot += 5) {
		if ((unsigned int) slot[2] > zero) {
			interface_ptr = (int*) slot[1];
			if ((unsigned int) interface_ptr != zero) {
				*(unsigned int*) &dd_ComResult =
					(*(unsigned int(__stdcall**)(int*))(*interface_ptr + 8))(interface_ptr);
				slot[1] = zero;
			}
			interface_ptr = (int*) slot[0];
			if ((unsigned int) interface_ptr != zero) {
				*(unsigned int*) &dd_ComResult =
					(*(unsigned int(__stdcall**)(int*))(*interface_ptr + 8))(interface_ptr);
				slot[0] = zero;
			}
			slot[2] = zero;
		}
	}
	m_FreeTracked(SURFACE_CACHE_SLOTS);
	SURFACE_CACHE_SLOTS = (void*) zero;
	SURFACE_CACHE_CAPACITY = zero;
	SURFACE_CACHE_USED = zero;
}

/* ADDRESS: GOLDDE 0x0045f6d0 */
void d3_StoreSurfaceCacheSlot(int* slot, void* tex)
{
	int* interface_ptr;
	unsigned char* texture_bytes;

	if ((unsigned int) slot[2] > 0) {
		interface_ptr = (int*) slot[1];
		if (interface_ptr != 0) {
			*(unsigned int*) &dd_ComResult = (*(unsigned int(__stdcall**)(int*))(*interface_ptr + 8))(interface_ptr);
			slot[1] = 0;
		}
		interface_ptr = (int*) slot[0];
		if (interface_ptr != 0) {
			*(unsigned int*) &dd_ComResult = (*(unsigned int(__stdcall**)(int*))(*interface_ptr + 8))(interface_ptr);
			slot[0] = 0;
		}
	}
	texture_bytes = tex;
	((unsigned char*) slot)[0x10] = ((texture_bytes[0x68] >> 2) & 1);
	slot[3] = *(int*) GOLD_D3_TICK_ADDRESS;
	slot[2] = *(int*) (texture_bytes + 0x74);
	interface_ptr = *(int**) (texture_bytes + 0x60);
	slot[0] = (int) interface_ptr;
	((unsigned char*) slot)[0x11] = ((texture_bytes[0x68] >> 3) & 1);
	if (interface_ptr != 0) {
		if (texture_bytes[0x7c] == 8) {
			d3d_LastResult = (*(int(__stdcall**)(int*, unsigned int))(*interface_ptr + 0x7c))(interface_ptr, 0);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\d3\\ts_texture.c",
					0x85,
					"sce->surf->lpVtbl->SetPalette(sce->surf, NULL)"
				);
			}
			slot[1] = *(int*) (texture_bytes + 0x64);
			return;
		}
		slot[1] = *(int*) (texture_bytes + 0x64);
		return;
	}
	slot[1] = *(int*) (texture_bytes + 0x64);
}

/* ADDRESS: GOLDDE 0x0045f790 */
void d3_EvictOrCacheSurface(void* tex)
{
	unsigned int* texture_words;
	unsigned int* slot;
	unsigned int* interface_ptr;
	unsigned int slot_capacity;
	unsigned int slot_index;
	unsigned int oldest_tick;
	unsigned int* oldest_slot;

	slot_capacity = SURFACE_CACHE_CAPACITY;
	if (SURFACE_CACHE_USED == slot_capacity) {
		oldest_tick = *(unsigned int*) GOLD_D3_TICK_ADDRESS;
		oldest_slot = 0;
		slot = (unsigned int*) SURFACE_CACHE_SLOTS;
		if (slot_capacity > 0) {
			unsigned int remaining;

			remaining = slot_capacity;
			do {
				if (slot[2] > 0 && slot[3] < oldest_tick) {
					oldest_tick = slot[3];
					oldest_slot = slot;
				}
				slot += 5;
			} while (--remaining > 0);
		}
		if (oldest_slot != 0) {
			d3_StoreSurfaceCacheSlot((int*) oldest_slot, tex);
			return;
		}
	}
	else {
		slot = (unsigned int*) SURFACE_CACHE_SLOTS;
		slot_index = 0;
		if (slot_capacity > 0) {
			do {
				if (slot[2] == 0) {
					d3_StoreSurfaceCacheSlot((int*) slot, tex);
					SURFACE_CACHE_USED = SURFACE_CACHE_USED + 1;
					return;
				}
				slot_index++;
				slot += 5;
			} while (slot_index < slot_capacity);
		}
		return;
	}
	texture_words = (unsigned int*) tex;
	interface_ptr = (unsigned int*) texture_words[0x64 / 4];
	if (interface_ptr != 0) {
		*(unsigned int*) &dd_ComResult =
			(*(unsigned int(__stdcall**)(unsigned int*))(*interface_ptr + 8))(interface_ptr);
		texture_words[0x64 / 4] = 0;
	}
	interface_ptr = (unsigned int*) texture_words[0x60 / 4];
	if (interface_ptr != 0) {
		*(unsigned int*) &dd_ComResult =
			(*(unsigned int(__stdcall**)(unsigned int*))(*interface_ptr + 8))(interface_ptr);
		texture_words[0x60 / 4] = 0;
	}
	return;
}

/* ADDRESS: GOLDDE 0x0045f860 */
void d3_AllocTextureSurface(void* tex, unsigned int paletteCount, unsigned char* rgb)
{
	unsigned char* texture_bytes;
	unsigned char mip_levels;

	texture_bytes = tex;
	if (texture_bytes[0x68] & 8) {
		mip_levels = 0;
	}
	else {
		mip_levels = d3_DefaultMipLevels;
	}
	if (texture_bytes[0x68] & 4) {
		d3d_CreateSquareTexture(
			*(unsigned int*) (texture_bytes + 0x74),
			(unsigned int*) 0xfe79ec,
			(void**) (texture_bytes + 0x60),
			(void**) (texture_bytes + 0x64),
			0,
			0,
			*(unsigned int*) &mip_levels
		);
	}
	else {
		d3d_CreateSquareTexture(
			*(unsigned int*) (texture_bytes + 0x74),
			(unsigned int*) 0xfe79c8,
			(void**) (texture_bytes + 0x60),
			(void**) (texture_bytes + 0x64),
			paletteCount,
			rgb,
			*(unsigned int*) &mip_levels
		);
	}
}

/* ADDRESS: GOLD 0x0045f8c0 */
/* ADDRESS: GOLDDE 0x0045f8d0 */
void d3_AcquireCachedSurface(void* tex, unsigned int paletteCount, unsigned char* rgb)
{
	unsigned char* texture_bytes;
	unsigned int cache_count;
	unsigned int slot_index;
	unsigned int* slot;
	unsigned int width;
	unsigned char texture_flags;
	unsigned char format_bit;

	texture_bytes = (unsigned char*) tex;
	cache_count = g_fb907c;
	if (cache_count > 0U) {
		cache_count = g_fb9080;
		slot = g_633f08;
		slot_index = 0U;
		if (cache_count > 0U) {
			width = *(unsigned int*) (texture_bytes + 0x74);
			do {
				if (slot[2] == width) {
					texture_flags = texture_bytes[0x68];
					format_bit = (unsigned char) ((texture_flags >> 2) & 1U);
					if (((unsigned char*) slot)[0x10] == format_bit) {
						goto found;
					}
					if (g_fe7a0d != 0) {
						goto found;
					}
				}
				goto next;
			found:
				if (((texture_flags >> 3) & 1U) == ((unsigned char*) slot)[0x11]) {
					goto match;
				}
			next:
				slot_index++;
				slot += 5;
			} while (slot_index < cache_count);
		}
	}
	d3_AllocTextureSurface(tex, paletteCount, rgb);
	return;
match:
	slot[2] = 0;
	cache_count = g_fb907c - 1U;
	g_fb907c = cache_count;
	*(unsigned int*) (texture_bytes + 0x60) = slot[0];
	*(unsigned int*) (texture_bytes + 0x64) = slot[1];
	d3d_SetTexturePaletteAndColorKey(
		(unsigned int*) 0,
		(void*) *(unsigned int*) (texture_bytes + 0x60),
		paletteCount,
		rgb
	);
}
