void* __cdecl m_alloc(int, int);
void __cdecl m_FreeTracked(void*);
int __cdecl d3d_LogResultError(char*, int, char*);
void __cdecl d3d_CreateSquareTexture(unsigned int, unsigned int*, void**, void**, unsigned int, unsigned char*, unsigned int);
void __cdecl d3d_SetTexturePaletteAndColorKey(unsigned int*, void*, unsigned int, unsigned char*);

extern int d3d_LastResult;
extern int dd_ComResult;
/* ADDRESS: GOLD 0x0045f600 */
void __cdecl d3_InitSurfaceCache(unsigned int capacity)
{
	*(unsigned int*) 0xfb9080 = capacity;
	*(int*) 0xfb91b4 = 0;
	*(int*) 0xfb907c = 0;
	if (capacity > 0) {
		*(void**) 0x633f08 = m_alloc(capacity * 20, 0x5fd0b4);
	} else {
		*(void**) 0x633f08 = 0;
	}
}

void __cdecl d3_ShutdownSurfaceCache(void)
{
	unsigned int i;
	int* slot;
	int* comObj;

	if (*(void**) 0x633f08 == 0) {
		*(unsigned int*) 0xfb9080 = 0;
		*(unsigned int*) 0xfb907c = 0;
		return;
	}
	slot = *(int**) 0x633f08;
	for (i = 0; i < *(unsigned int*) 0xfb9080; i++, slot += 5) {
		if (slot[2] != 0) {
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
			slot[2] = 0;
		}
	}
	m_FreeTracked(*(void**) 0x633f08);
	*(void**) 0x633f08 = 0;
	*(unsigned int*) 0xfb9080 = 0;
	*(unsigned int*) 0xfb907c = 0;
}

void __cdecl d3_StoreSurfaceCacheSlot(int* slot, void* tex)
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
	t = (unsigned char*) tex;
	((unsigned char*) slot)[0x10] = (unsigned char) ((t[0x68] >> 2) & 1);
	slot[3] = *(int*) 0x63343c;
	slot[2] = *(int*) (t + 0x74);
	comObj = *(int**) (t + 0x60);
	slot[0] = (int) comObj;
	((unsigned char*) slot)[0x11] = (unsigned char) ((t[0x68] >> 3) & 1);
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

void __cdecl d3_EvictOrCacheSurface(void* tex)
{
	unsigned int i;
	unsigned int count;
	unsigned int oldestTime;
	int* slot;
	int* bestSlot;
	int* comObj;
	unsigned char* t;

	t = (unsigned char*) tex;
	bestSlot = 0;
	if (*(unsigned int*) 0xfb907c != *(unsigned int*) 0xfb9080) {
		slot = *(int**) 0x633f08;
		for (i = 0; i < *(unsigned int*) 0xfb9080; i++, slot += 5) {
			if (slot[2] == 0) {
				d3_StoreSurfaceCacheSlot(slot, tex);
				(*(unsigned int*) 0xfb907c)++;
				return;
			}
		}
		return;
	}
	count = *(unsigned int*) 0xfb9080;
	if (count != 0) {
		slot = *(int**) 0x633f08;
		oldestTime = *(unsigned int*) 0x63343c;
		for (i = 0; i < count; i++, slot += 5) {
			if (slot[2] != 0 && (unsigned int) slot[3] < oldestTime) {
				oldestTime = (unsigned int) slot[3];
				bestSlot = slot;
			}
		}
		if (bestSlot != 0) {
			d3_StoreSurfaceCacheSlot(bestSlot, tex);
			return;
		}
	}
	comObj = *(int**) (t + 0x64);
	if (comObj != 0) {
		*(unsigned int*) &dd_ComResult = (*(unsigned int (__stdcall**)(int*)) (*comObj + 8))(comObj);
		*(int**) (t + 0x64) = 0;
	}
	comObj = *(int**) (t + 0x60);
	if (comObj != 0) {
		*(unsigned int*) &dd_ComResult = (*(unsigned int (__stdcall**)(int*)) (*comObj + 8))(comObj);
		*(int**) (t + 0x60) = 0;
	}
}

void __cdecl d3_AllocTextureSurface(void* tex, unsigned int paletteCount, unsigned char* rgb)
{
	unsigned char* t;
	unsigned char levels;

	t = (unsigned char*) tex;
	levels = (t[0x68] & 8) ? 0 : *(unsigned char*) 0x5fd0b0;
	if (t[0x68] & 4) {
		d3d_CreateSquareTexture(*(unsigned int*) (t + 0x74), (unsigned int*) 0xfe79ec,
		    (void**) (t + 0x60), (void**) (t + 0x64), 0, 0, levels);
	} else {
		d3d_CreateSquareTexture(*(unsigned int*) (t + 0x74), (unsigned int*) 0xfe79c8,
		    (void**) (t + 0x60), (void**) (t + 0x64), paletteCount, rgb, levels);
	}
}

void __cdecl d3_AcquireCachedSurface(void* tex, unsigned int paletteCount, unsigned char* rgb)
{
	unsigned int i;
	unsigned int* slot;
	unsigned char* t;

	t = (unsigned char*) tex;
	if (*(unsigned int*) 0xfb907c != 0) {
		slot = *(unsigned int**) 0x633f08;
		for (i = 0; i < *(unsigned int*) 0xfb9080; i++, slot += 5) {
			if (slot[2] == *(unsigned int*) (t + 0x74)
			    && (((unsigned char*) slot)[0x10] == ((t[0x68] >> 2) & 1) || *(unsigned char*) 0xfe7a0d != 0)
			    && ((t[0x68] >> 3) & 1) == ((unsigned char*) slot)[0x11]) {
				slot[2] = 0;
				(*(unsigned int*) 0xfb907c)--;
				*(unsigned int*) (t + 0x60) = slot[0];
				*(unsigned int*) (t + 0x64) = slot[1];
				d3d_SetTexturePaletteAndColorKey(0, *(void**) (t + 0x60), paletteCount, rgb);
				return;
			}
		}
	}
	d3_AllocTextureSurface(tex, paletteCount, rgb);
}
