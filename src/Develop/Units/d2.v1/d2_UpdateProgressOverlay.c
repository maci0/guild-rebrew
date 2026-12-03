

#include "Develop/Units/d8_vesa/d3d_device_view.h"
typedef void (__stdcall* ClearFn)(D3D_DEVICE_VIEW*, int, int, int, int, float, int);












extern int g_6a2bdc;
extern int d2_SuppressOverlay;

extern int g_774710;
extern int d2_ScreenHeight;
extern int g_1040494;
extern char g_67d67c[];
extern int g_6a25ac;
extern int g_774670;

void __cdecl d2_UpdateHudVisibility(int show);
void __cdecl d2_MarkDialogFormControls(int v);
int __cdecl d2_CreateValueGauge(int x, int y, int w, int a, int b, int c, int d);
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
typedef struct D2_PROGRESS_SURF {
	int pad0;
	int width;
	int height;
} D2_PROGRESS_SURF;

extern int d2_ScreenSurface;
void __cdecl d2_DestroyGuiElement(int h);
void __cdecl d2_BlitSurfaceToSurface(int x, int y, int w, int h, void* src, int sx, int sy, void* dst);
int __cdecl d2_ClearSurface(char* surface);
int __cdecl d2_DrawResource(int x, int y, int idx, int surface);
int __cdecl d2_LockSurface(char* s);
void __cdecl d3_UnlockSurfaceHandle(void* s);
void __cdecl d2_DrawValueGauge(int slotIndex, int surface);
void __cdecl d2_UpdateMouseCursorOffset(void);
void __cdecl dd_PresentDrawingBuffer(void);
#else
void __cdecl d2_DestroyElement(int h);
void __cdecl d2_StartScreenFade(int a, int b, int w, int h, char* s, int c, int d);
void __cdecl d2_RenderAllElements(int v);
void __cdecl d3_PresentFrame(void);
#endif

/* ADDRESS: GOLDDE 0x0050fea0 */
void __cdecl d2_UpdateProgressOverlay(int phase, int cur, int max)
{
#ifdef REBREW_GOLD
	D2_PROGRESS_SURF* back;
	float x;

	if (g_6a2bdc == -1) {
		x = *(float*) 0xfe73c8 * 0.5f + *(float*) 0xfe73a8 - 205.0f;
		d2_SuppressOverlay = 1;
		g_774710 = 0;
		g_6a2bdc = d2_CreateValueGauge((int) x, g_00fb9070 - 0x40, 0x190, 0, 0x190, 0x83, 0x42);
		d2_SetElementValue(g_6a2bdc, 0, 0x190, 0);
		back = *(D2_PROGRESS_SURF**) 0x6ed92c;
		d2_BlitSurfaceToSurface(0, 0, back->width, back->height, (void*) d2_ScreenSurface, 0, 0, back);
		if (g_6a2bdc == -1) {
			g_774710++;
			return;
		}
	}
	if (phase == 0 || g_774710 % 10 == 0) {
		back = *(D2_PROGRESS_SURF**) 0x6ed92c;
		d2_BlitSurfaceToSurface(0, 0, back->width, back->height, back, 0, 0, (void*) d2_ScreenSurface);
	}
	if (phase == 0) {
		d2_SetElementValue(g_6a2bdc, 0, 0x190, cur * 200 / max);
	} else if (phase == 1) {
		d2_SetElementValue(g_6a2bdc, 0, 0x190, cur * 200 / max + 200);
		if (cur >= max - 1) {
			d2_DestroyGuiElement(g_6a2bdc);
			g_6a2bdc = -1;
			d2_SuppressOverlay = 0;
			if (g_6a25ac != -1) {
				d2_ClearSurface((char*) d2_ScreenSurface);
				d2_DrawResource(0, 0, g_6a25ac, d2_ScreenSurface);
				d2_LockSurface((char*) d2_ScreenSurface);
				d2_RefreshTownView(1, 0);
				d3_UnlockSurfaceHandle((void*) d2_ScreenSurface);
				back = *(D2_PROGRESS_SURF**) 0x6ed92c;
				d2_BlitSurfaceToSurface(0, 0, back->width, back->height, (void*) d2_ScreenSurface, 0, 0, back);
			}
			g_774670 = 1;
		}
	}
	if (g_774710 % 10 == 0 && g_6a2bdc != -1) {
		if (d2_LockSurface((char*) d2_ScreenSurface)) {
			d2_DrawValueGauge(g_6a2bdc, d2_ScreenSurface);
			d2_UpdateMouseCursorOffset();
			d3_UnlockSurfaceHandle((void*) d2_ScreenSurface);
			dd_PresentDrawingBuffer();
		}
	}
	g_774710++;
#else
	if (g_6a2bdc == -1) {
		d2_SuppressOverlay = 1;
		d2_UpdateHudVisibility(0);
		d2_MarkDialogFormControls(1);
		((ClearFn) ((D3D_DEVICE_VIEW*)g_6b5de0)->vtbl->unk_00[36])(((D3D_DEVICE_VIEW*)g_6b5de0), 0, 0, 1, 0, 1.0f, 0);
		g_774710 = 0;
		g_6a2bdc = d2_CreateValueGauge(g_1040494 / 2 - 0xcd, d2_ScreenHeight - 0x40, 0x190, 0, 0x190, 0x83, 0x42);
		d2_SetElementValue(g_6a2bdc, 0, 0x190, 0);
		if (g_6a2bdc == -1) {
			g_774710++;
			return;
		}
	}
	if (phase == 0) {
		d2_SetElementValue(g_6a2bdc, 0, 0x190, cur * 200 / max);
	} else if (phase == 1) {
		d2_SetElementValue(g_6a2bdc, 0, 0x190, cur * 200 / max + 200);
		if (cur >= max - 1) {
			d2_DestroyElement(g_6a2bdc);
			g_6a2bdc = -1;
			d2_SuppressOverlay = 0;
			d2_StartScreenFade(0, 0, g_1040494, d2_ScreenHeight, g_67d67c, 0x5a, 2);
			d2_UpdateHudVisibility(1);
			d2_MarkDialogFormControls(0);
			if (g_6a25ac != -1) {
				d2_RefreshTownView(1, 0);
			}
			g_774670 = 1;
		}
	}
	if (g_774710 % 10 == 0 && g_6a2bdc != -1) {
		d2_RenderAllElements(1);
		d3_PresentFrame();
	}
	g_774710++;
#endif
}
