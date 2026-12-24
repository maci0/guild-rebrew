#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_gui.h"
extern char* d2_GoldUiDrawingSurface;
extern int d2_HudThemeResourceId;
extern int d2_HudTopBarWindowId;

typedef struct D2_SURFACE_DIM {
	int pad0;
	int width;
	int height;
} D2_SURFACE_DIM;

int d2_ClearSurface(char* surface);
int d2_LockSurface(char* s);
void d2_UnlockSurface(void* s);
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, int dst);
void* d2_StartScreenFade(int x, int y, int w, int h, char* textureName, int duration, int flags);
int main_RunFrameLoop(void* handler_fn, int flags);

/* ADDRESS: GOLD 0x00524050 */
/* ADDRESS: GOLDDE 0x00524010 */
void d2_RestoreHudPanels(void)
{
	void* sprite;
	D2_SURFACE_DIM* dst;

	d2_ClearSurface(*(char**) &d2_ScreenSurface);
	d2_DrawResource(0, 0, d2_HudThemeResourceId, d2_ScreenSurface);
	if (d2_LockSurface(*(char**) &d2_ScreenSurface) != 0) {
		d2_RefreshTownView(1, 0);
		d2_UnlockSurface(*(void**) &d2_ScreenSurface);
	}
	dst = *(D2_SURFACE_DIM**) &d2_GoldUiDrawingSurface;
	d2_BlitSurfaceToSurface(0, 0, dst->width, dst->height, *(int*) &d2_ScreenSurface, 0, 0, (int) dst);
	sprite = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0, 1);
	main_RunFrameLoop(0, 0x1c6);
	d2_ReleaseOverlaySprite(sprite);
	d2_CenterWindowAxes(d2_HudTopBarWindowId, 1);
	d2_BlitSurfaceToSurface(
		0,
		0,
		d2_ViewportWidth,
		d2_ScreenHeight,
		*(int*) &d2_GoldUiDrawingSurface,
		0,
		0,
		*(int*) &d2_ScreenSurface
	);
}
#else
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

void d2_ClearSurface(int);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
void d2_PositionWindow(int, int);

/* ADDRESS: GOLDDETL 0x005121e0 */
void d2_RestoreHudPanels(void)
{
	d2_ClearSurface(d2_ScreenSurface);
	d2_RefreshTownView(1, 0);
	d2_UpdateViewportCenter(0x140);
	d2_PositionWindow(d2_HudTopBarWindowId, 1);
}
#endif
