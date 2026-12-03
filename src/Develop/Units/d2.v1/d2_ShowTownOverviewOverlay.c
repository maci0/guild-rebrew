#include "Develop/Units/d2.v1/d2_gui.h"

typedef struct D2_SURFACE_DIM {
	int pad0;
	int width;
	int height;
} D2_SURFACE_DIM;

int __cdecl d2_ClearSurface(char* surface);
int __cdecl d2_DrawResource(int x, int y, int idx, int surface);
int __cdecl d2_LockSurface(char* s);
void __cdecl d2_RefreshTownView(unsigned char a0, int a1);
void __cdecl d3_UnlockSurfaceHandle(void* s);
void __cdecl d2_BlitSurfaceToSurface(int x, int y, int width, int height, void* src, int sx, int sy, void* dst);
void* __cdecl d2_CreateOverlaySprite(int x, int y, int w, int h, char* textureName, int duration, int flags);
int __cdecl main_RunFrameLoop(void* cb, int mode);
void __cdecl d2_FreeOverlaySprite(void* node);
void __cdecl d2_CenterWindowAxes(int index, unsigned char flags);

/* ADDRESS: GOLD 0x00524050 */
void __cdecl d2_ShowTownOverviewOverlay(void)
{
	void* sprite;
	D2_SURFACE_DIM* dst;

	d2_ClearSurface(*(char**) 0x6ed924);
	d2_DrawResource(0, 0, *(int*) 0x62385c, *(int*) 0x6ed924);
	if (d2_LockSurface(*(char**) 0x6ed924) != 0) {
		d2_RefreshTownView(1, 0);
		d3_UnlockSurfaceHandle(*(void**) 0x6ed924);
	}
	dst = *(D2_SURFACE_DIM**) 0x6ed92c;
	d2_BlitSurfaceToSurface(0, 0, dst->width, dst->height, *(void**) 0x6ed924, 0, 0, dst);
	sprite = d2_CreateOverlaySprite(0, 0, (int) g_00fb9072, (int) g_00fb9070, "BLACK", 0, 1);
	main_RunFrameLoop(0, 0x1c6);
	d2_FreeOverlaySprite(sprite);
	d2_CenterWindowAxes(*(int*) 0x623848, 1);
	d2_BlitSurfaceToSurface(0, 0, (int) g_00fb9072, (int) g_00fb9070, *(void**) 0x6ed92c, 0, 0, *(void**) 0x6ed924);
}
