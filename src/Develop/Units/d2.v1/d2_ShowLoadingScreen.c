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
extern float d3_ViewportZFar;
extern char str_Misc_Loading_net[];
extern char str_Misc_Loading_game[];
extern int d2_LoadingScreenFormId;
#include "Develop/client_types.h"
extern Page_1038144 d2_FormPageWindows[];
extern struct ctlinfo d2_WindowVerticalMetricsView[];

void d2_ClearScreen(void);
void d2_UpdateViewportCenter(int);
unsigned short gm_RandomMod(int);
void d2_SetBackdropResource(int);
void d3_SetViewport(float, float, float, float, int, int, int, int, int);
int d2_LoadForm(int, int, char*);
void d2_PositionControl(int, int, int);
void d2_PositionWindow(int, int);
void d2_SetForm(int, int);
int d2_AddWindowValueGauge(int, int, int, int, int, int, int, int);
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
int d2_AddWindowSlider(int,int,int,int,int,int,int,int);
#define d2_AddWindowValueGauge d2_AddWindowSlider
void d2_UpdateUiAndPresent(void);
#define d2_RenderAndPresentFrame d2_UpdateUiAndPresent
#define d2_LoadingScreenTimerCallback ((TIMER_CALLBACK)0x541cb0)
#define d2_DirtyMaxX (*(int*)0xfb9060)
#define d2_DirtyMinX (*(int*)0xfb9068)
#define d2_DirtyMaxY (*(int*)0xfb9064)
#define d2_DirtyMinY (*(int*)0xfb906c)
#define str_Misc_Loading_net ((char*)0x625288)
#define str_Misc_Loading_game ((char*)0x625274)
#define d2_LoadingScreenFormId (*(int*)0x75df00)
#define LOADING_WINDOW_INDEX (*(int*)(0xfb1024 + d2_LoadingScreenFormId * 0x2ac))
#endif

/* ADDRESS: GOLDDE 0x00525fd0 */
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
	d3_SetViewport((float) d2_ViewportWidth, (float) d2_ScreenHeight, 0.0f, 0.0f, (*(int*)&d3_ViewportZNear), (*(int*)&d3_ViewportZFar), (*(int*)&d3_ProjectionDist), d2_ViewportWidth, d2_ScreenHeight);
	if (gm_ClientModeFlags & 4) {
		d2_LoadingScreenFormId = d2_LoadForm(0, 0, str_Misc_Loading_net);
	} else {
		d2_LoadingScreenFormId = d2_LoadForm(0, 0, str_Misc_Loading_game);
	}
#if defined(REBREW_GOLD)
	d2_MoveElement(0, (d2_ScreenHeight - *(short*)(0xf8f12a + LOADING_WINDOW_INDEX * 0x3c4) - 0x30), *(int*)(0xf8f38c + LOADING_WINDOW_INDEX * 0x3c4));
	d2_CenterWindowAxes(LOADING_WINDOW_INDEX, 1);
#else
	d2_PositionControl(0,
		d2_ScreenHeight - d2_WindowVerticalMetricsView[((struct dlgslot*)d2_FormPageWindows)[d2_LoadingScreenFormId].ctl].y - 0x30,
		d2_WindowVerticalMetricsView[((struct dlgslot*)d2_FormPageWindows)[d2_LoadingScreenFormId].ctl].h);
	d2_PositionWindow(((struct dlgslot*)d2_FormPageWindows)[d2_LoadingScreenFormId].ctl, 1);
#endif
	d2_SetForm(d2_LoadingScreenFormId, 1);
	d2_AddWindowValueGauge(0, 0, 0x246, 0, 0x246, 0x83, 0x42, d2_CurrentWindowId);
	d2_RenderAndPresentFrame();
	tb_OpenFunction(d2_LoadingScreenTimerCallback, 7);
}
