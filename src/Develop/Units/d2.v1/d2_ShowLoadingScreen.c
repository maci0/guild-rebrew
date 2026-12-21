/* SIZE 0x2bc */
struct dlgslot {
	int ctl;
	char pad[0x2b8];
};

/* SIZE 0x3cc */
struct ctlinfo {
	int y;
	char pad4[0x268];
	int h;
	char pad270[0x15c];
};

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
extern char str_Misc_Loading_net[];
extern char str_Misc_Loading_game[];
extern int d2_LoadingScreenFormId;
#include "Develop/client_types.h"
extern Page_1038144 d2_FormPageWindows[];
extern struct ctlinfo g_1015f50[];

void d2_ClearScreen(void);
void d2_UpdateViewportCenter(int);
unsigned short gm_RandomMod(int);
void d2_SetBackdropResource(int);
void d3_SetViewport(float, float, float, float, int, int, int, int, int);
int d2_LoadForm(int, int, char*);
void d2_PositionControl(int, int, int);
void d2_PositionWindow(int, int);
void d2_SetForm(int, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
void d2_RenderAndPresentFrame(void);
#include "Develop/DieGildeAddOn/game/client_timer.h"
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
void d2_LoadingScreenTimerCallback(void);

#if defined(REBREW_GOLD)
void d2_MoveElement(short, short, int);
void d2_CenterWindowAxes(int, unsigned char);
void d2_ResetDisplaySurface(void);
#define d2_ClearScreen d2_ResetDisplaySurface
void d2_DrawSpritesWithSurfaceRestore(int);
#define d2_SetBackdropResource d2_DrawSpritesWithSurfaceRestore
int d2_AddWindowSlider(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int windowId);
#define d2_AddWindowValueGauge d2_AddWindowSlider
void d2_UpdateUiAndPresent(void);
#define d2_RenderAndPresentFrame d2_UpdateUiAndPresent
void d2_NoOp(int, int, int, char*); /* GOLD 0x00541cb0 */
#define d2_LoadingScreenTimerCallback d2_NoOp
extern int d2_GoldDirtyMaxX;
extern int d2_GoldDirtyMinX;
extern int d2_GoldDirtyMaxY;
extern int d2_GoldDirtyMinY;
#define d2_DirtyMaxX d2_GoldDirtyMaxX
#define d2_DirtyMinX d2_GoldDirtyMinX
#define d2_DirtyMaxY d2_GoldDirtyMaxY
#define d2_DirtyMinY d2_GoldDirtyMinY
extern char g_625288[];
extern char g_625274[];
extern int d2_GoldLoadingScreenFormId;
typedef struct {
	int image;
	int window;
	char pad8[0x2ac - 8];
} LoadingScreen;
extern LoadingScreen g_fb1024[];
extern char g_f8f12a[];
extern char g_f8f38c[];
#define str_Misc_Loading_net g_625288
#define str_Misc_Loading_game g_625274
#define d2_LoadingScreenFormId d2_GoldLoadingScreenFormId
#define LOADING_WINDOW_INDEX (g_fb1024[d2_LoadingScreenFormId].image)
#endif

/* ADDRESS: GOLDDETL 0x00525fd0 */
/* ADDRESS: GOLD 0x00537be0 */
/* ADDRESS: GOLDDE 0x00537980 */
void d2_ShowLoadingScreen(void)
{
	d2_SuppressOverlay = 1;
	d2_ClearScreen();
	d2_UpdateViewportCenter(0x24087);
	d2_SetBackdropResource(gm_RandomMod(2) == 1 ? 0x78e : 0x791);
	d2_DirtyMaxX = -1;
	d2_DirtyMinX = -1;
	d2_DirtyMaxY = -1;
	d2_DirtyMinY = -1;
	d3_SetViewport(
		(float) d2_ViewportWidth,
		(float) d2_ScreenHeight,
		0.0f,
		0.0f,
		(*(int*) &d3_ViewportZNear),
		(*(int*) &d3_ViewportZFar),
		(*(int*) &d3_ProjectionDist),
		d2_ViewportWidth,
		d2_ScreenHeight
	);
	if (gm_ClientModeFlags & 4) {
		d2_LoadingScreenFormId = d2_LoadForm(0, 0, str_Misc_Loading_net);
	}
	else {
		d2_LoadingScreenFormId = d2_LoadForm(0, 0, str_Misc_Loading_game);
	}
#if defined(REBREW_GOLD)
	d2_MoveElement(
		0,
		(d2_ScreenHeight - *(short*) (g_f8f12a + LOADING_WINDOW_INDEX * 0x3c4) - 0x30),
		*(int*) (g_f8f38c + LOADING_WINDOW_INDEX * 0x3c4)
	);
	d2_CenterWindowAxes(LOADING_WINDOW_INDEX, 1);
#else
	d2_PositionControl(
		0,
		d2_ScreenHeight - g_1015f50[((struct dlgslot*) d2_FormPageWindows)[d2_LoadingScreenFormId].ctl].y - 0x30,
		g_1015f50[((struct dlgslot*) d2_FormPageWindows)[d2_LoadingScreenFormId].ctl].h
	);
	d2_PositionWindow(((struct dlgslot*) d2_FormPageWindows)[d2_LoadingScreenFormId].ctl, 1);
#endif
	d2_SetForm(d2_LoadingScreenFormId, 1);
	d2_AddWindowValueGauge(0, 0, 0x246, 0, 0x246, 0x83, 0x42, d2_CurrentWindowId);
	d2_RenderAndPresentFrame();
	tb_OpenFunction(d2_LoadingScreenTimerCallback, 7);
}
