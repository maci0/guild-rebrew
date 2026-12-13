#include "Develop/Units/d3/d3_object.h"
void* m_alloc(int, int);
void m_FreeTracked(void*);
int d3d_LogResultError(char*, int, char*);

extern unsigned int g_fb9080;
extern int g_fb91b4;
extern int g_fb907c;
extern void* g_633f08;
/* ADDRESS: GOLD 0x0045f600 */
void d3_InitSurfaceCache(unsigned int capacity)
{
	unsigned int zero;

	zero = 0;
	g_fb9080 = capacity;
	g_fb91b4 = zero;
	g_fb907c = zero;
	if (capacity > zero) {
		g_633f08 = m_alloc(capacity * 20, 0x5fd0b4);
	} else {
		g_633f08 = (void*)zero;
	}
}

/* ADDRESS: GOLD 0x0045f640 */
void d3_ShutdownSurfaceCache(void)
{
	unsigned int i;
	unsigned int zero;
	int* slot;
	int* comObj;

	zero = 0;
	if (g_633f08 == (void*)zero) {
		g_fb9080 = zero;
		g_fb907c = zero;
		return;
	}
	slot = (int*) g_633f08;
	for (i = zero; i < g_fb9080; i++, slot += 5) {
		if ((unsigned int) slot[2] > zero) {
			comObj = (int*) slot[1];
			if ((unsigned int) comObj != zero) {
				*(unsigned int*) &dd_ComResult = (*(unsigned int (__stdcall**)(int*)) (*comObj + 8))(comObj);
				slot[1] = zero;
			}
			comObj = (int*) slot[0];
			if ((unsigned int) comObj != zero) {
				*(unsigned int*) &dd_ComResult = (*(unsigned int (__stdcall**)(int*)) (*comObj + 8))(comObj);
				slot[0] = zero;
			}
			slot[2] = zero;
		}
	}
	m_FreeTracked(g_633f08);
	g_633f08 = (void*)zero;
	g_fb9080 = zero;
	g_fb907c = zero;
}

void d3_StoreSurfaceCacheSlot(int* slot, void* tex)
{
	int* comObj;
	unsigned char* t;

	if ((unsigned int)slot[2] > 0) {
		comObj = (int*) slot[1];
		if (comObj != 0) {
			*(unsigned int*) &dd_ComResult = (*(unsigned int (__stdcall**)(int*)) (*comObj + 8))(comObj);
			slot[1] = 0;
		}
		comObj = (int*) slot[0];
		if (comObj != 0) {
			*(unsigned int*) &dd_ComResult = (*(unsigned int (__stdcall**)(int*)) (*comObj + 8))(comObj);
			slot[0] = 0;
		}
	}
	t = tex;
	((unsigned char*) slot)[0x10] = ((t[0x68] >> 2) & 1);
	slot[3] = *(int*) 0x63343c;
	slot[2] = *(int*) (t + 0x74);
	comObj = *(int**) (t + 0x60);
	slot[0] = (int) comObj;
	((unsigned char*) slot)[0x11] = ((t[0x68] >> 3) & 1);
	if (comObj != 0) {
		if (t[0x7c] == 8) {
			d3d_LastResult = (*(int (__stdcall**)(int*, unsigned int)) (*comObj + 0x7c))(comObj, 0);
			if (d3d_LastResult != 0) {
				d3d_LogResultError("D:\\develop\\Units\\d3\\ts_texture.c", 0x85,
				    "sce->surf->lpVtbl->SetPalette(sce->surf, NULL)");
			}
			slot[1] = *(int*) (t + 0x64);
			return;
		}
		slot[1] = *(int*) (t + 0x64);
		return;
	}
	slot[1] = *(int*) (t + 0x64);
}

void d3_EvictOrCacheSurface(void* tex)
{
	unsigned int* t;
	unsigned int* slot;
	unsigned int* comObj;
	unsigned int oldestTime;
	unsigned int bestSlot;
	unsigned int remaining;
	unsigned int index;

	t = (unsigned int*) tex;
	bestSlot = 0;
	oldestTime = *(unsigned int*) 0x63343c;
	if (g_fb907c == g_fb9080) {
		slot = (unsigned int*) g_633f08;
		if (g_fb9080 > 0) {
			remaining = g_fb9080;
			do {
				if (slot[2] > 0 && slot[3] < oldestTime) {
					oldestTime = slot[3];
					bestSlot = (unsigned int) slot;
				}
				slot += 5;
			} while (--remaining > 0);
			if (bestSlot != 0) {
				d3_StoreSurfaceCacheSlot((int*) bestSlot, tex);
				return;
			}
		}
		comObj = (unsigned int*) t[0x64 / 4];
		if (comObj != 0) {
			*(unsigned int*) &dd_ComResult = (*(unsigned int(__stdcall**)(unsigned int*))(*comObj + 8))(comObj);
			t[0x64 / 4] = 0;
		}
		comObj = (unsigned int*) t[0x60 / 4];
		if (comObj != 0) {
			*(unsigned int*) &dd_ComResult = (*(unsigned int(__stdcall**)(unsigned int*))(*comObj + 8))(comObj);
			t[0x60 / 4] = 0;
		}
		return;
	}
	slot = (unsigned int*) g_633f08;
	index = 0;
	if (g_fb9080 > 0) {
		do {
			if (slot[2] == 0) {
				d3_StoreSurfaceCacheSlot((int*) slot, tex);
				g_fb907c = g_fb907c + 1;
				return;
			}
			index++;
			slot += 5;
		} while (index < g_fb9080);
	}
	return;
}

void d3_AllocTextureSurface(void* tex, unsigned int paletteCount, unsigned char* rgb)
{
	unsigned char* t;
	unsigned int levels;
	unsigned int* p60;
	unsigned int* p64;
	unsigned int width;

	t = tex;
	*(unsigned char*) &levels = *(unsigned int*) 0x5fd0b0 & ~((t[0x68] & 8) ? -1 : 0);
	if (t[0x68] & 4) {
		width = *(unsigned int*) (t + 0x74);
		p60 = (unsigned int*) (t + 0x60);
		p64 = (unsigned int*) (t + 0x64);
		d3d_CreateSquareTexture(width, (unsigned int*) 0xfe79ec, p60, p64, 0, 0, levels);
	}
	else {
		width = *(unsigned int*) (t + 0x74);
		p60 = (unsigned int*) (t + 0x60);
		p64 = (unsigned int*) (t + 0x64);
		d3d_CreateSquareTexture(width, (unsigned int*) 0xfe79c8, p60, p64, paletteCount, rgb, levels);
	}
}

void d3_AcquireCachedSurface(void* tex, unsigned int paletteCount, unsigned char* rgb)
{
	unsigned int i;
	unsigned int* slot;
	unsigned char* t;
	unsigned char flags;
	unsigned char mask;
	unsigned int width;

	i = 0;
	t = (unsigned char*) tex;
	if (g_fb907c > 0) {
		slot = (unsigned int*) g_633f08;
		if (g_fb9080 > 0) {
			width = *(unsigned int*) (t + 0x74);
			do {
				if (slot[2] == width) {
					flags = t[0x68];
					mask = (unsigned char) ((flags >> 2) & 1);
					if (((unsigned char*) slot)[0x10] == mask) {
						goto found;
					}
					if (*(unsigned char*) 0xfe7a0d != 0) {
						goto found;
					}
				}
				goto next;
			found:
				if (((flags >> 3) & 1) == ((unsigned char*) slot)[0x11]) {
					goto match;
				}
			next:
				i++;
				slot += 5;
			} while (i < g_fb9080);
		}
	}
	d3_AllocTextureSurface(tex, paletteCount, rgb);
	return;
match:
	slot[2] = 0;
	g_fb907c--;
	*(unsigned int*) (t + 0x60) = slot[0];
	*(unsigned int*) (t + 0x64) = slot[1];
	d3d_SetTexturePaletteAndColorKey(0, (void*) *(unsigned int*) (t + 0x60), paletteCount, rgb);
}
