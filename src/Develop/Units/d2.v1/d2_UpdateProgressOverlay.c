#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
typedef void(__stdcall* ClearFn)(D3D_DEVICE_VIEW*, int, int, int, int, float, int);

extern int d2_ProgressOverlayGaugeId;

extern int d2_ProgressOverlayStepCounter;
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif

void d2_UpdateHudVisibility(int show);
void d2_MarkDialogFormControls(int v);
int d2_CreateValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags);
#include "Develop/Units/d2.v1/d2_gui.h"
extern char* d2_GoldUiDrawingSurface;
extern float d3_ViewportWidthF;
extern float d3_ViewportX;
#ifdef REBREW_GOLD
typedef struct D2_PROGRESS_SURF {
	int pad0;
	int width;
	int height;
} D2_PROGRESS_SURF;

void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, int dst);
int d2_ClearSurface(char* surface);
int d2_LockSurface(char* s);
void d2_UnlockSurface(void* s);
void dd_PresentDrawingBuffer(void);
#else
void d2_DestroyElement(int h);
void d2_StartScreenFade(
	int left,
	int top,
	int width,
	int height,
	char* textureName,
	int duration_ticks,
	int fade_flags
);
void d3_PresentFrame(void);
#endif

/* ADDRESS: GOLDDETL 0x0050fea0 */
/* ADDRESS: GOLDDE 0x00521c10 */
void d2_UpdateProgressOverlay(int phase, int cur, int max)
{
#ifdef REBREW_GOLD
	D2_PROGRESS_SURF* back;
	float x;

	if (d2_ProgressOverlayGaugeId == -1) {
		x = d3_ViewportWidthF * 0.5f + d3_ViewportX - 205.0f;
		d2_SuppressOverlay = 1;
		d2_ProgressOverlayStepCounter = 0;
		d2_ProgressOverlayGaugeId = d2_CreateValueGauge(x, d2_ScreenHeight - 0x40, 0x190, 0, 0x190, 0x83, 0x42);
		d2_SetElementValue(d2_ProgressOverlayGaugeId, 0, 0x190, 0);
		back = *(D2_PROGRESS_SURF**) &d2_GoldUiDrawingSurface;
		d2_BlitSurfaceToSurface(0, 0, back->width, back->height, (int) d2_ScreenSurface, 0, 0, (int) back);
		if (d2_ProgressOverlayGaugeId == -1) {
			d2_ProgressOverlayStepCounter++;
			return;
		}
	}
	if (phase == 0 || d2_ProgressOverlayStepCounter % 10 == 0) {
		back = *(D2_PROGRESS_SURF**) &d2_GoldUiDrawingSurface;
		d2_BlitSurfaceToSurface(0, 0, back->width, back->height, (int) back, 0, 0, (int) d2_ScreenSurface);
	}
	if (phase == 0) {
		d2_SetElementValue(d2_ProgressOverlayGaugeId, 0, 0x190, cur * 200 / max);
	}
	else if (phase == 1) {
		d2_SetElementValue(d2_ProgressOverlayGaugeId, 0, 0x190, cur * 200 / max + 200);
		if (cur >= max - 1) {
			d2_DestroyElement(d2_ProgressOverlayGaugeId);
			d2_ProgressOverlayGaugeId = -1;
			d2_SuppressOverlay = 0;
			if (d2_HudThemeResourceId != -1) {
				d2_ClearSurface((char*) d2_ScreenSurface);
				d2_DrawResource(0, 0, d2_HudThemeResourceId, d2_ScreenSurface);
				d2_LockSurface((char*) d2_ScreenSurface);
				d2_RefreshTownView(1, 0);
				d2_UnlockSurface((void*) d2_ScreenSurface);
				back = *(D2_PROGRESS_SURF**) &d2_GoldUiDrawingSurface;
				d2_BlitSurfaceToSurface(0, 0, back->width, back->height, (int) d2_ScreenSurface, 0, 0, (int) back);
			}
			d2_SceneOverlayModalCount = 1;
		}
	}
	if (d2_ProgressOverlayStepCounter % 10 == 0 && d2_ProgressOverlayGaugeId != -1) {
		if (d2_LockSurface((char*) d2_ScreenSurface)) {
			d2_DrawValueGauge(d2_ProgressOverlayGaugeId, d2_ScreenSurface);
			d2_UpdateMouseCursorOffset();
			d2_UnlockSurface((void*) d2_ScreenSurface);
			dd_PresentDrawingBuffer();
		}
	}
	d2_ProgressOverlayStepCounter++;
#else
	if (d2_ProgressOverlayGaugeId == -1) {
		d2_SuppressOverlay = 1;
		d2_UpdateHudVisibility(0);
		d2_MarkDialogFormControls(1);
		((ClearFn) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			 ->vtbl->unk_00[36])((d3_Direct3DDevice8), 0, 0, 1, 0, 1.0f, 0);
		d2_ProgressOverlayStepCounter = 0;
		d2_ProgressOverlayGaugeId =
			d2_CreateValueGauge(d2_ViewportWidth / 2 - 0xcd, d2_ScreenHeight - 0x40, 0x190, 0, 0x190, 0x83, 0x42);
		d2_SetElementValue(d2_ProgressOverlayGaugeId, 0, 0x190, 0);
		if (d2_ProgressOverlayGaugeId == -1) {
			d2_ProgressOverlayStepCounter++;
			return;
		}
	}
	if (phase == 0) {
		d2_SetElementValue(d2_ProgressOverlayGaugeId, 0, 0x190, cur * 200 / max);
	}
	else if (phase == 1) {
		d2_SetElementValue(d2_ProgressOverlayGaugeId, 0, 0x190, cur * 200 / max + 200);
		if (cur >= max - 1) {
			d2_DestroyElement(d2_ProgressOverlayGaugeId);
			d2_ProgressOverlayGaugeId = -1;
			d2_SuppressOverlay = 0;
			d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x5a, 2);
			d2_UpdateHudVisibility(1);
			d2_MarkDialogFormControls(0);
			if (d2_HudThemeResourceId != -1) {
				d2_RefreshTownView(1, 0);
			}
			d2_SceneOverlayModalCount = 1;
		}
	}
	if (d2_ProgressOverlayStepCounter % 10 == 0 && d2_ProgressOverlayGaugeId != -1) {
		d2_RenderAllElements(1);
		d3_PresentFrame();
	}
	d2_ProgressOverlayStepCounter++;
#endif
}
