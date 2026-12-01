#include <windows.h>
#include <stdlib.h>
#include "Develop/Units/d3/d3_object.h"
extern void __cdecl io_LoadIniSettings(void);
extern void __cdecl main_PumpWindowMessages(void);
extern int __cdecl d3_EnumerateDisplayAdapters(unsigned int, unsigned int, unsigned char);
extern char __cdecl d3_CreateGraphicsDevice(HWND, void*, unsigned char, unsigned char);
extern void __cdecl ReportClientMessage(char*);
extern void __cdecl d3_ClearDisplayAdapterList(void);
extern void __cdecl m_ShutdownAllocator(void);
extern void __cdecl ShutdownClientLogAndErrorHandler(void);
extern char __cdecl d3_Init(void*, HWND, int);
extern void __cdecl d3_CreateSceneCameras(void);
extern void __cdecl io_InitDirectInputMouse(HWND, int, int);
extern void __cdecl io_SetMouseSensitivity(int);
extern int __cdecl main_IsScreensaverActive(void);
extern void __cdecl main_SetScreensaverActive(int);
extern void __cdecl gm_ApplyGameSettings(void);
extern void __cdecl d3_ApplyGraphicsOptions(void);
#include "Develop/Units/d3/client_scene_loader.h"
extern int __cdecl d2_Open(HWND, int, int, char*, char*);
extern void __cdecl d2_InitOverlayState(void);
extern int __cdecl sprintf(char*, const char*, ...);
extern int g_1015ce0;
extern int d2_ScreenHeight;
extern int g_1040494;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_6acf80;
extern int g_6acf84;
extern HWND g_774940;

typedef struct D3_WINDOW_GFX_CONFIG {
	int w2;
	int h2;
	int fmt;
	int count;
	int ms;
	int swap;
	int depth;
	int flags;
	int refresh;
	int dxt;
	int a50;
	int a54;
	int a58;
	int a5c;
	int a60;
	float x;
	float y;
	float a6c;
	float a70;
	float f74;
	float f78;
	float f7c;
} D3_WINDOW_GFX_CONFIG;

/* Creates the game window and the D3D8.1 device: work-area sizing, window
 * style round-trip, render-state defaults and the gfx file list. */
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x520050: addresses read from its body (D18) */
#define ADDR_6A3904 0x64dca0
#define ADDR_7E246C 0x78a7ec
#define ADDR_774974 0x71da94
#define ADDR_6A38F8 0x64dc94
#define ADDR_6A38EC 0x64dc88
#define ADDR_6A38E0 0x64dc8c
#define ADDR_67AC98 0x64dc90
#define ADDR_6A38F0 0x64dc7c
#define ADDR_6A38F4 0x62570c
#define ADDR_67ACA0 0x625710
#define ADDR_6A38D8 0x64dc74
#define ADDR_6A38C4 0x64dc78
#define ADDR_7E1AE0 0x64dc68
#define ADDR_6790C8 0x64dc70
#define ADDR_67D268 0x623df4
#define ADDR_6790D0 0x623df8
#define ADDR_679888 0x624590
#define ADDR_6A38B0 0x64dc4c
#define ADDR_6A3550 0x64d920
#else
#define ADDR_6A3904 0x6a3904
#define ADDR_7E246C 0x7e246c
#define ADDR_774974 0x774974
#define ADDR_6A38F8 0x6a38f8
#define ADDR_6A38EC 0x6a38ec
#define ADDR_6A38E0 0x6a38e0
#define ADDR_67AC98 0x67ac98
#define ADDR_6A38F0 0x6a38f0
#define ADDR_6A38F4 0x6a38f4
#define ADDR_67ACA0 0x67aca0
#define ADDR_6A38D8 0x6a38d8
#define ADDR_6A38C4 0x6a38c4
#define ADDR_7E1AE0 0x7e1ae0
#define ADDR_6790C8 0x6790c8
#define ADDR_67D268 0x67d268
#define ADDR_6790D0 0x6790d0
#define ADDR_679888 0x679888
#define ADDR_6A38B0 0x6a38b0
#define ADDR_6A3550 0x6a3550
#endif
/* ADDRESS: GOLDTL 0x00538850 */
/* ADDRESS: GOLDDE 0x00520050 */
int __cdecl main_CreateGameWindowAndDevice(int topmost)
{
	D3_WINDOW_GFX_CONFIG g;
	RECT work;
	RECT rc;
	char text[MAX_PATH];
	int style;
	int exstyle;
	int dx;
	int dy;
	int w;
	int h;

	g.w2 = 0;
	g.h2 = 0;
	g.fmt = 0x10;
	g.count = 1;
	g.ms = 1;
	g.swap = 0x4000;
	g.depth = 0x1000;
	g.flags = 8;
	g.refresh = 0x18;
	g.dxt = 0;
	g.a50 = 0;
	g.a54 = 0;
	g.a58 = 0;
	g.a5c = 0;
	g.a60 = 0x20;
	g.x = 0.0f;
	g.y = 0.0f;
	g.a6c = 0.0f;
	g.a70 = 0.0f;
	g.f74 = 4.0f;
	g.f78 = 12000.0f;
	g.f7c = 640.0f;
	dx = 0;
	dy = 0;
	io_LoadIniSettings();
	g_6a3764 = 0;
	g_6a3768 = 0;
	g_6a376c = g_6acf80 - 0x6a;
	g_6a3770 = g_6acf84;
	SystemParametersInfoA(0x30, 0, &work, 0);
	w = work.right - work.left;
	h = work.bottom - work.top;
	rc.left = 0;
	rc.top = 0;
	rc.right = g_6acf80;
	rc.bottom = g_6acf84;
	exstyle = GetWindowLongA((HWND) g_774940, -0x14);
	style = GetWindowLongA((HWND) g_774940, -0x10);
	if (AdjustWindowRectEx(&rc, style, 0, exstyle)) {
		dx = rc.right - rc.left;
		dy = rc.bottom - rc.top;
	}
	if (topmost != 0) {
		SetWindowPos((HWND) g_774940, HWND_TOP,
			abs(w - dx) / 2, abs(h - dy) / 2, dx, dy, 0);
	} else {
		SetWindowPos((HWND) g_774940, HWND_TOPMOST,
			abs(w - dx) / 2, abs(h - dy) / 2, dx, dy, 0);
	}
	main_PumpWindowMessages();
	g.x = (float) g_6acf80;
	g.y = (float) g_6acf84;
	g.w2 = g_6acf80;
	g.h2 = g_6acf84;
	g.ms = (topmost == 1);
	g.a5c = *(int*) 0x7747e4;
	g.fmt = 0x10;
	g.count = 0;
	g.a6c = 0.0f;
	g.a70 = 0.0f;
	g.a50 = 1;
	g.a54 = 0;
	g.a58 = 0;
	g.a60 = 0x20;
	g.flags = 8;
	g.dxt = 0x31545844;
	g.swap = 0xfa00;
	g.depth = 0x1000;
	g.refresh = 0x20;
	g.f74 = 4.0f;
	g.f78 = 12000.0f;
	d3_LODMode = 2;
	g.f7c = (float) (512.0 / (640.0 / (double) (unsigned int) g_6acf80));
	d3_EnumerateDisplayAdapters(g_6acf80, g_6acf84, topmost == 1);
	if (!d3_CreateGraphicsDevice((HWND) g_774940, (void*) 0x5387c0, topmost == 1, 1)) {
		ReportClientMessage((char*) ADDR_6A3904);
		d3_ClearDisplayAdapterList();
		m_ShutdownAllocator();
		ShutdownClientLogAndErrorHandler();
		return 0;
	}
	d3_ClearDisplayAdapterList();
	if (!d3_Init(&g, (HWND) g_774940, main_Instance))
		return 0;
	d3_CreateSceneCameras();
	while (ShowCursor(0) > 0)
		;
	if (topmost == 0) {
		if (*(int*) ADDR_7E246C == 0) {
			*(int*) ADDR_774974 = main_IsScreensaverActive();
			if (*(int*) ADDR_774974 != 0)
				main_SetScreensaverActive(0);
		}
		io_InitDirectInputMouse((HWND) g_774940, main_Instance, 1);
		io_SetMouseSensitivity(0x50);
	} else {
		io_InitDirectInputMouse((HWND) g_774940, main_Instance, 6);
	}
	gm_ApplyGameSettings();
	d3_SetTextureRootPath((char*) ADDR_6A38F8);
	*(int*) ADDR_67AC98 = *(int*) ADDR_6A38EC;
	*(int*) 0x67ac9c = *(int*) ADDR_6A38F0;
	*(int*) ADDR_67ACA0 = *(int*) ADDR_6A38F4;
	d3_SetObjectBasePath((char*) ADDR_6A38E0);
	*(int*) ADDR_7E1AE0 = *(int*) ADDR_6A38D8;
	*(int*) 0x7e1ae4 = *(int*) 0x6a38dc;
	*(int*) ADDR_6790C8 = *(int*) 0x6a38cc;
	*(int*) 0x6790cc = *(int*) 0x6a38d0;
	*(unsigned char*) ADDR_6790D0 = *(unsigned char*) 0x6a38d4;
	sprintf((char*) ADDR_67D268, (char*) ADDR_6A38C4);
	d3_ApplyGraphicsOptions();
	sprintf(text, (char*) ADDR_6A38B0, (char*) ADDR_679888);
	if (!d2_Open((HWND) g_774940, g_6acf80, g_6acf84,
			(char*) ADDR_6A3550, text))
		return 0;
	g_1015ce0 = (int) g_774940;
	d2_MouseRightBoundary = g_1040494 - 8;
	d2_MouseBottomBoundary = d2_ScreenHeight;
	d2_InitOverlayState();
	main_PumpWindowMessages();
	return 1;
}
