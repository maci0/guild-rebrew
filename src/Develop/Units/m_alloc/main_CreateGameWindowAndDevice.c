#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/Error/error.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern void __cdecl io_LoadIniSettings(void);
extern void __cdecl main_PumpWindowMessages(void);
extern char __cdecl d3_CreateGraphicsDevice(HWND, void*, unsigned char, unsigned char);
extern void __cdecl ReportClientMessage(char*);
extern void __cdecl m_ShutdownAllocator(void);
extern char __cdecl d3_Init(void*, HWND, int);
extern void __cdecl io_InitDirectInputMouse(HWND, int, int);
extern void __cdecl io_SetMouseSensitivity(int);
extern int __cdecl main_IsScreensaverActive(void);
extern void __cdecl main_SetScreensaverActive(int);
extern void __cdecl gm_ApplyGameSettings(void);
#include "Develop/Units/d3/client_scene_loader.h"
extern int __cdecl d2_Open(HWND, int, int, char*, char*);
extern void __cdecl d2_InitOverlayState(void);
extern int __cdecl sprintf(char*, const char*, ...);
extern int d2_MainHwnd;
extern int d2_ScreenHeight;
extern int d2_ViewportWidth;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char d2_FormsPath[256];
extern char str_D3D8_1_failed[15];
extern char str_forms[7];
extern char str_gilde_add_on_s_gfx[20];
extern char str_objects[9];
extern char str_textures[10];
extern int main_ScreenWidth;
extern int main_ScreenHeight;
extern HWND main_GameWindow;
extern char d3_AnimationBaseDir[];
extern char d3_GroupsPath[];
extern char evt_ScriptPath[];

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
#define ADDR_6A3550 0x64d920
#else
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
	d3_ViewportLeft_2 = 0;
	d3_ViewportTop_2 = 0;
	d3_ViewportRight_2 = main_ScreenWidth - 0x6a;
	d3_ViewportBottom_2 = main_ScreenHeight;
	SystemParametersInfoA(0x30, 0, &work, 0);
	w = work.right - work.left;
	h = work.bottom - work.top;
	rc.left = 0;
	rc.top = 0;
	rc.right = main_ScreenWidth;
	rc.bottom = main_ScreenHeight;
	exstyle = GetWindowLongA((HWND) main_GameWindow, -0x14);
	style = GetWindowLongA((HWND) main_GameWindow, -0x10);
	if (AdjustWindowRectEx(&rc, style, 0, exstyle)) {
		dx = rc.right - rc.left;
		dy = rc.bottom - rc.top;
	}
	if (topmost != 0) {
		SetWindowPos((HWND) main_GameWindow, HWND_TOP,
			abs(w - dx) / 2, abs(h - dy) / 2, dx, dy, 0);
	} else {
		SetWindowPos((HWND) main_GameWindow, HWND_TOPMOST,
			abs(w - dx) / 2, abs(h - dy) / 2, dx, dy, 0);
	}
	main_PumpWindowMessages();
	g.x = main_ScreenWidth;
	g.y = main_ScreenHeight;
	g.w2 = main_ScreenWidth;
	g.ms = (topmost == 1);
	g.h2 = main_ScreenHeight;
	g.a5c = main_IniTextureDivider;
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
	g.f7c = (512.0 / (640.0 / (double) (unsigned int) main_ScreenWidth));
	d3_EnumerateDisplayAdapters(main_ScreenWidth, main_ScreenHeight, topmost == 1);
	if (!d3_CreateGraphicsDevice((HWND) main_GameWindow, (void*) d3_SelectDisplayMode, topmost == 1, 1)) {
		ReportClientMessage(str_D3D8_1_failed);
		d3_ClearDisplayAdapterList();
		m_ShutdownAllocator();
		ShutdownClientLogAndErrorHandler();
		return 0;
	}
	d3_ClearDisplayAdapterList();
	if (!d3_Init(&g, (HWND) main_GameWindow, main_Instance))
		return 0;
	d3_CreateSceneCameras();
	while (ShowCursor(0) > 0)
		;
	if (topmost == 0) {
		if (main_IsWindowsNT == 0) {
			main_ScreensaverWasActive = main_IsScreensaverActive();
			if (main_ScreensaverWasActive != 0)
				main_SetScreensaverActive(0);
		}
		io_InitDirectInputMouse((HWND) main_GameWindow, main_Instance, 1);
		io_SetMouseSensitivity(0x50);
	} else {
		io_InitDirectInputMouse((HWND) main_GameWindow, main_Instance, 6);
	}
	gm_ApplyGameSettings();
	d3_SetTextureRootPath(str_textures);
	strcpy(d3_AnimationBaseDir, "animations/");
	d3_SetObjectBasePath(str_objects);
	strcpy(d3_GroupsPath, "groups/");
	strcpy(evt_ScriptPath, "scripts/");
	sprintf(d2_FormsPath, str_forms);
	d3_ApplyGraphicsOptions();
	sprintf(text, str_gilde_add_on_s_gfx, main_IniLanguage);
	if (!d2_Open((HWND) main_GameWindow, main_ScreenWidth, main_ScreenHeight,
			(char*) ADDR_6A3550, text))
		return 0;
	d2_MainHwnd = (int) main_GameWindow;
	d2_MouseRightBoundary = d2_ViewportWidth - 8;
	d2_MouseBottomBoundary = d2_ScreenHeight;
	d2_InitOverlayState();
	main_PumpWindowMessages();
	return 1;
}
